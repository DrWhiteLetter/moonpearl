#!/usr/bin/env python3
"""Run the Android HD checklist with the local Codex CLI."""

import argparse
from contextlib import ExitStack
from dataclasses import dataclass
import fcntl
import hashlib
import json
import os
from pathlib import Path
import platform
import re
import shutil
import socket
import subprocess
import time

ROOT = Path(__file__).resolve().parents[1]
PLAN = ROOT / "docs/diorama/HD-Grafik.md"
OUTPUT = ROOT / "build/hd-workflow"
APK = ROOT / "app/build/outputs/apk/debug/app-debug.apk"
PACKAGE = "io.github.doutorraposo.moonpearl.hdpreview"
ACTIVITY = f"{PACKAGE}/io.github.doutorraposo.moonpearl.LauncherActivity"
MAC_ANDROID_SDK = Path.home() / "Library/Android/sdk"
MODELS = {
    "Luna": "gpt-6-luna",
    "Terra": "gpt-6.1-terra",
    "Sol": "gpt-6.2-sol",
    "Astra": "gpt-6.3-astra",
}
EFFORTS = {"niedrig": "low", "mittel": "medium", "hoch": "high"}
CHECKBOX = re.compile(
    r"^- \[([ xX])\] (.+) \((selbst am Gerät|(?:Luna|Terra|Sol|Astra), "
    r"(?:niedrig|mittel|hoch))\) <!-- hd:([a-z0-9-]+) (build|emulator|game|preview|manual) -->$"
)
RESULT_SCHEMA = {
    "type": "object",
    "properties": {
        "status": {"type": "string", "enum": ["done", "ready_for_checks", "blocked"]},
        "summary": {"type": "string"},
    },
    "required": ["status", "summary"],
    "additionalProperties": False,
}


@dataclass(frozen=True)
class Task:
    index: int
    line: int
    checked: bool
    section: str
    text: str
    recommendation: str
    identifier: str
    gate: str

    def model(self):
        name, effort = self.recommendation.split(", ")
        return MODELS[name], EFFORTS[effort]


def read_tasks(plan):
    tasks = []
    identifiers = set()
    section = ""
    for line_number, line in enumerate(plan.splitlines()):
        if line.startswith("## "):
            section = line[3:]
        if not line.startswith(("- [ ] ", "- [x] ", "- [X] ")):
            continue
        match = CHECKBOX.fullmatch(line)
        if not match:
            raise RuntimeError(f"Ungültiger Workflow-Eintrag in Zeile {line_number + 1}")
        checked, text, recommendation, identifier, gate = match.groups()
        if identifier in identifiers or (gate == "manual") != (recommendation == "selbst am Gerät"):
            raise RuntimeError(f"Doppelte ID oder widersprüchlicher Modus bei {identifier}")
        identifiers.add(identifier)
        tasks.append(Task(len(tasks) + 1, line_number, checked != " ", section, text,
                          recommendation, identifier, gate))
    if not tasks:
        raise RuntimeError("Die HD-Checkliste enthält keine Aufgaben")
    return tasks


def gradle_args(task):
    return ["./gradlew", "testDebugUnitTest", "assembleDebug", "--console=plain",
            "-PhdPreview=true", f"-PversionName=0.3.0-hd.{task.identifier}",
            f"-PversionCode={300 + task.index}"]


def build(task, log):
    with log.open("w") as output:
        result = subprocess.run(gradle_args(task), cwd=ROOT, stdout=output, stderr=subprocess.STDOUT)
    if result.returncode or not APK.is_file():
        raise RuntimeError(f"Android-Build oder Unit-Tests fehlgeschlagen. Siehe {log}")


def configure_android_sdk():
    if os.environ.get("ANDROID_HOME") or os.environ.get("ANDROID_SDK_ROOT"):
        return
    local_properties = ROOT / "local.properties"
    if local_properties.is_file() and re.search(
        r"^\s*sdk\.dir\s*[:=]", local_properties.read_text(), re.MULTILINE
    ):
        return
    if (MAC_ANDROID_SDK / "platform-tools/adb").is_file():
        os.environ["ANDROID_HOME"] = str(MAC_ANDROID_SDK)


class Emulator:
    def __init__(self, serial, avd, resources):
        sdk = Path(os.environ.get("ANDROID_HOME") or os.environ.get("ANDROID_SDK_ROOT")
                   or MAC_ANDROID_SDK)
        candidate = sdk / "platform-tools/adb"
        self.adb = str(candidate) if candidate.is_file() else shutil.which("adb")
        if not self.adb:
            raise RuntimeError("adb wurde im Android SDK und im PATH nicht gefunden")
        if avd:
            self.serial = self.start(sdk, avd, resources)
            return
        devices = subprocess.check_output([self.adb, "devices"], text=True).splitlines()
        online = [line.split()[0] for line in devices if re.fullmatch(r"emulator-\d+\s+device", line)]
        if serial is None and len(online) == 1:
            serial = online[0]
        if serial not in online:
            raise RuntimeError("Einen Android-Emulator im Device Manager starten oder mit --emulator auswählen")
        self.serial = serial
        if self.command("shell", "getprop", "sys.boot_completed").stdout.strip() != "1":
            raise RuntimeError(f"Der Emulator {serial} ist noch nicht fertig gestartet")

    def start(self, sdk, avd, resources):
        executable = sdk / "emulator/emulator"
        names = subprocess.check_output([str(executable), "-list-avds"], text=True).splitlines()
        if avd not in names:
            raise RuntimeError(f"AVD {avd} fehlt. Verfügbar: {', '.join(names) or 'keine'}")
        port = next((p for p in range(5554, 5586, 2) if ports_available(p, p + 1)), None)
        if port is None:
            raise RuntimeError("Kein freier Port für einen Android-Emulator")
        self.serial = f"emulator-{port}"
        log_path = OUTPUT / "emulator.log"
        print(f"Starte AVD {avd} auf {self.serial}. Protokoll: {log_path}", flush=True)
        log = resources.enter_context(log_path.open("w"))
        process = subprocess.Popen(
            [str(executable), "-avd", avd, "-port", str(port),
             "-no-window", "-no-audio", "-no-snapshot-load"],
            stdout=log, stderr=subprocess.STDOUT,
        )
        resources.callback(stop_emulator, process)
        for _ in range(120):
            if process.poll() is not None:
                break
            boot = self.command("shell", "getprop", "sys.boot_completed", check=False)
            if boot.returncode == 0 and boot.stdout.strip() == "1":
                self.command("shell", "input", "keyevent", "82")
                return self.serial
            time.sleep(2)
        raise RuntimeError(f"AVD {avd} konnte nicht starten. Siehe {log_path}")

    def command(self, *args, data=None, check=True):
        return subprocess.run([self.adb, "-s", self.serial, *args], input=data, text=data is None,
                              capture_output=True, check=check, timeout=60)

    def prepare(self, assets, game):
        self.command("install", "-r", "-d", str(APK))
        if game and self.command("shell", "run-as", PACKAGE, "test", "-s",
                                 "files/zelda3_assets.dat", check=False).returncode:
            if not assets:
                raise RuntimeError("Spieldaten fehlen in der HD-Preview. Lokale .dat mit --assets angeben "
                                   "oder im Emulator über Moon Pearl HD Preview importieren")
            self.command("shell", "run-as", PACKAGE, "mkdir", "-p", "files")
            self.command("shell", "-T", f"run-as {PACKAGE} sh -c 'cat > files/zelda3_assets.dat'",
                         data=assets.read_bytes())
        launch = self.command("shell", "am", "start", "-W", "-n", ACTIVITY).stdout
        if "Status: ok" not in launch:
            raise RuntimeError(f"Moon Pearl HD Preview konnte nicht gestartet werden\n{launch}")


def ports_available(*ports):
    try:
        with ExitStack() as sockets:
            for port in ports:
                listener = sockets.enter_context(socket.socket())
                listener.bind(("127.0.0.1", port))
        return True
    except OSError:
        return False


def stop_emulator(process):
    if process.poll() is None:
        process.terminate()
        try:
            process.wait(timeout=20)
        except subprocess.TimeoutExpired:
            process.kill()
            process.wait()


def resolve_codex(override):
    executable = shutil.which(os.path.expanduser(override or "codex"))
    if executable:
        return str(Path(executable).resolve())
    if override:
        raise RuntimeError(f"Codex-Datei ist nicht ausführbar: {override}")
    if platform.system() == "Darwin":
        architecture = {"arm64": "aarch64", "x86_64": "x86_64"}.get(platform.machine())
        extensions = Path.home() / ".vscode/extensions"
        candidates = [
            path for path in extensions.glob(f"openai.chatgpt-*/bin/macos-{architecture}/codex")
            if path.is_file() and os.access(path, os.X_OK)
        ]
        if candidates:
            newest = max(candidates, key=lambda path: tuple(
                map(int, re.findall(r"\d+", path.parents[2].name.split("-")[1]))
            ))
            return str(newest.resolve())
    raise RuntimeError("Codex-CLI wurde nicht gefunden. Pfad zum Programm mit --codex angeben.")


def run_agent(task, attempt, emulator, codex):
    model, effort = task.model()
    schema = attempt / "schema.json"
    schema.write_text(json.dumps(RESULT_SCHEMA))
    result_file = attempt / "result.json"
    command = [
        codex, "exec", "--sandbox", "workspace-write", "--model", model,
        "-c", f'model_reasoning_effort="{effort}"', "-c", 'approval_policy="never"',
        "--json", "--output-schema", str(schema), "-o", str(result_file), "-",
    ]
    env = os.environ.copy()
    env.pop("ANDROID_SERIAL", None)
    prompt = [
        f"Erledige genau die Android-HD-Aufgabe {task.identifier} im vorhandenen Repository.",
        f"Etappe: {task.section}\nAufgabe: {task.text}",
        "Android-Emulator zuerst. Das Pixel 10a ist für spätere manuelle Abnahme vorgesehen.",
        "Nutze vorhandene Änderungen. Bearbeite nur die Aufgabe, ändere weder Checkliste noch "
        "Workflow-Skript und verwende keine Git-Commits, Pushes oder Veröffentlichungen.",
        "Verwende eigene Testgrafiken und lokale Spieldaten. Spieldaten und Schlüssel verbleiben lokal.",
        "Beschreibe Änderungen und Prüfevidenz im Feld summary. Gib blocked nur zurück, "
        "wenn die Implementierung oder eine dir zugewiesene fachliche Prüfung noch offen ist.",
        f"Lege relevante Protokolle und Artefakte hier ab: {attempt}",
        f"Android-Diagnose und Messwerte liegen gegebenenfalls in {OUTPUT / 'baseline-diagnostic'}.",
        f"Referenzaufnahmen liegen in {OUTPUT / 'baseline-scenes'} und {OUTPUT / 'baseline-render'}. "
        f"Ergebnisse vorheriger Aufgaben sind bei Bedarf unter {OUTPUT}/<Aufgabe>/<Lauf>/result.json zu finden.",
    ]
    if emulator:
        command[2:2] = ["-c", "sandbox_workspace_write.network_access=true"]
        env["ANDROID_SERIAL"] = emulator.serial
        prompt.extend([
            f"Nutze ausschließlich den vorbereiteten Emulator über {emulator.adb} -s {emulator.serial}. "
            f"Die App {PACKAGE} ist installiert und gestartet.",
            "Halte den Modellkontext klein. Speichere XML, Logcat und Messreihen in Dateien. "
            "Lies daraus gezielt Beschriftungen, Koordinaten und Messwerte. Für den Bildvergleich "
            "genügen verkleinerte Kopien, die Originalaufnahmen bleiben als Evidenz erhalten.",
            "Der Runner führt den abschließenden Build und die Unit-Tests aus. "
            "Gib done zurück, sobald du die Szenen- oder UI-Prüfung abgeschlossen hast.",
            "Erfülle den beschriebenen Szenen- oder UI-Test und speichere mindestens eine "
            "tatsächliche Emulator-Aufnahme als PNG im angegebenen Ordner. "
            "Ein Startbild allein genügt nur, wenn der Startbildschirm Teil der Aufgabe ist.",
            f"Wenn du die App für diesen Prüfschritt änderst, baue sie zum Prüfen mit "
            f"{' '.join(gradle_args(task))} und installiere die aktualisierte Debug-APK.",
        ])
        gradle_home = Path(env.get("GRADLE_USER_HOME") or Path.home() / ".gradle")
        if gradle_home.is_dir():
            command[2:2] = ["--add-dir", str(gradle_home)]
    else:
        prompt.extend([
            "Der Runner führt Android-Build und Unit-Tests nach deiner Antwort außerhalb der "
            "Codex-Sandbox aus. Bei einer Vorabversion übernimmt er außerdem Installation und Start im Emulator.",
            "Führe in dieser Aufgabe weder Gradle noch ADB aus. Gib ready_for_checks zurück, wenn "
            "deine Arbeit fertig ist und nur diese Prüfungen des Runners noch ausstehen.",
        ])
    with (attempt / "codex.jsonl").open("w") as events, (attempt / "codex.stderr").open("w") as errors:
        process = subprocess.run(command, cwd=ROOT, env=env, input="\n\n".join(prompt),
                                 text=True, stdout=events, stderr=errors)
    tokens = 0
    cached_tokens = 0
    turn_completed = False
    for line in (attempt / "codex.jsonl").read_text().splitlines():
        try:
            event = json.loads(line)
        except json.JSONDecodeError:
            continue
        if event.get("type") == "turn.completed":
            turn_completed = True
            usage = event.get("usage", {})
            input_tokens = usage.get("input_tokens", 0)
            cached_input = min(input_tokens, usage.get("cached_input_tokens", 0))
            cached_tokens += cached_input
            tokens += input_tokens - cached_input + usage.get("output_tokens", 0)
    if process.returncode or not turn_completed or not result_file.is_file():
        raise RuntimeError(f"Codex-Aufruf fehlgeschlagen. Siehe {attempt}")
    result = json.loads(result_file.read_text())
    accepted_statuses = {"done"} if emulator else {"done", "ready_for_checks"}
    if result["status"] not in accepted_statuses or not result["summary"].strip():
        raise RuntimeError(f"{task.identifier} ist offen. {result['summary']} Siehe {attempt}")
    if emulator and not has_screenshot(attempt):
        raise RuntimeError(f"Die Emulator-Aufnahme zur Abnahme fehlt. Siehe {attempt}")
    return result["summary"], tokens, cached_tokens


def has_screenshot(attempt):
    for path in attempt.glob("*.png"):
        if path.is_file() and path.stat().st_size > 8:
            with path.open("rb") as image:
                if image.read(8) == b"\x89PNG\r\n\x1a\n":
                    return True
    return False


def save_preview(task, attempt, summary):
    apk = attempt / f"Moon-Pearl-HD-{task.identifier}.apk"
    shutil.copyfile(APK, apk)
    digest = hashlib.sha256(apk.read_bytes()).hexdigest()
    apk.with_suffix(".apk.sha256").write_text(f"{digest}  {apk.name}\n")
    (attempt / "Preview.md").write_text(
        f"# Moon Pearl HD – {task.identifier}\n\n{summary}\n\n"
        "Getrennte Preview-App für Android. Leistung und Darstellung auf dem Pixel 10a "
        "sind Teil der späteren Geräteabnahme.\n"
    )
    print(f"Vorabversion: {apk}", flush=True)


def complete_task(task, snapshot):
    if PLAN.read_text() != snapshot:
        raise RuntimeError("Die Checkliste wurde während der Aufgabe geändert. "
                           "Ergebnis prüfen und aktuellen Plan erneut laden")
    lines = snapshot.splitlines(keepends=True)
    lines[task.line] = lines[task.line].replace("- [ ] ", "- [x] ", 1)
    temporary = PLAN.with_suffix(".md.tmp")
    temporary.write_text("".join(lines))
    temporary.replace(PLAN)


def run(args, resources, codex):
    emulator = None
    used_tokens = 0
    cached_tokens = 0
    for _ in range(args.max_tasks):
        snapshot = PLAN.read_text()
        task = next((task for task in read_tasks(snapshot) if not task.checked
                     and task.gate != "manual"), None)
        if task is None:
            print("Alle automatisierten Aufgaben abgeschlossen. Offene Geräteabnahmen stehen im Plan.")
            return
        attempt = OUTPUT / task.identifier / str(time.time_ns())
        attempt.mkdir(parents=True)
        print(f"{task.identifier} · {task.recommendation} · {attempt}", flush=True)
        checks_emulator = task.gate in {"emulator", "game"}
        if checks_emulator:
            emulator = emulator or Emulator(args.emulator, args.avd, resources)
            build(task, attempt / "build-before.log")
            emulator.prepare(args.assets, task.gate == "game")
        summary, tokens, cached = run_agent(task, attempt, emulator if checks_emulator else None, codex)
        build(task, attempt / "build.log")
        if task.gate == "preview":
            emulator = emulator or Emulator(args.emulator, args.avd, resources)
            emulator.prepare(args.assets, game=False)
            save_preview(task, attempt, summary)
        complete_task(task, snapshot)
        used_tokens += tokens
        cached_tokens += cached
        print(f"Erledigt. {summary}\nUngecachte Input-Tokens plus Output-Tokens: {used_tokens:,}. "
              f"Separat erfasste Cached Input-Tokens: {cached_tokens:,}.", flush=True)
        if used_tokens >= args.token_budget:
            print("Token-Schwelle erreicht. Ein neuer Aufruf setzt beim nächsten offenen Punkt fort.")
            return
    print(f"Aufgabenlimit ({args.max_tasks}) erreicht. Erneut aufrufen, um fortzufahren.")


def positive_int(value):
    number = int(value)
    if number < 1:
        raise argparse.ArgumentTypeError("Eine positive Zahl angeben")
    return number


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--plan", action="store_true", help="Aufgaben und Modelle anzeigen, ohne sie auszuführen")
    parser.add_argument("--codex", help="Pfad zur ausführbaren Codex-CLI")
    emulators = parser.add_mutually_exclusive_group()
    emulators.add_argument("--emulator", help="ADB-Seriennummer eines gestarteten Android-Emulators")
    emulators.add_argument("--avd", help="Vorhandenes AVD bei Bedarf starten und danach schließen")
    parser.add_argument("--assets", type=Path, help="Lokale zelda3_assets.dat für Spielszenen im Emulator")
    parser.add_argument("--max-tasks", type=positive_int, default=100, help="Aufgabenlimit pro Aufruf")
    parser.add_argument("--token-budget", type=positive_int, default=200_000,
                        help="Weiche Schwelle für ungecachte Input- plus Output-Tokens pro Aufruf")
    args = parser.parse_args()
    try:
        if args.plan:
            for task in read_tasks(PLAN.read_text()):
                status = "erledigt" if task.checked else "offen"
                route = "manuell" if task.gate == "manual" else " / ".join(task.model())
                print(f"{status:8} {task.identifier:24} {route:23} {task.gate}")
            return 0
        if args.assets:
            args.assets = args.assets.resolve(strict=True)
            if not args.assets.is_file():
                raise RuntimeError("--assets muss auf eine lokale .dat-Datei zeigen")
        branch = subprocess.check_output(["git", "branch", "--show-current"], cwd=ROOT, text=True).strip()
        if not branch or branch == "main":
            raise RuntimeError("Workflow auf diorama-hd oder einem Entwicklungsbranch ausführen")
        codex = resolve_codex(args.codex)
        configure_android_sdk()
        OUTPUT.mkdir(parents=True, exist_ok=True)
        with (OUTPUT / "workflow.lock").open("a") as lock, ExitStack() as resources:
            fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
            run(args, resources, codex)
        return 0
    except BlockingIOError:
        parser.exit(1, "Ein HD-Workflow läuft bereits in diesem Checkout.\n")
    except KeyboardInterrupt:
        parser.exit(130, "Workflow unterbrochen. Der aktuelle Arbeitsschritt bleibt offen.\n")
    except (OSError, RuntimeError, subprocess.SubprocessError, ValueError, KeyError) as error:
        parser.exit(1, f"Workflow angehalten. {error}\n")


if __name__ == "__main__":
    raise SystemExit(main())
