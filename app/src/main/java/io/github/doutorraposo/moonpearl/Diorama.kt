package io.github.doutorraposo.moonpearl

import androidx.annotation.StringRes
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.padding
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.OutlinedButton
import androidx.compose.material3.Slider
import androidx.compose.material3.Text
import androidx.compose.runtime.Composable
import androidx.compose.runtime.DisposableEffect
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.remember
import androidx.compose.runtime.setValue
import androidx.compose.ui.Modifier
import androidx.compose.ui.res.stringResource
import androidx.compose.ui.semantics.contentDescription
import androidx.compose.ui.semantics.semantics
import androidx.compose.ui.unit.dp
import java.io.File
import java.util.Properties
import kotlin.math.roundToInt

enum class DioramaEffect(@StringRes val label: Int, val initial: Int) {
    SMOOTH(R.string.diorama_smooth, 80),
    COLOR(R.string.diorama_color, 65),
    BLOOM(R.string.diorama_bloom, 35),
    SHADOW(R.string.diorama_shadow, 40),
    MINIATURE(R.string.diorama_miniature, 25),
}

data class Diorama(private val percentages: Map<DioramaEffect, Int> = emptyMap()) {
    operator fun get(effect: DioramaEffect) = percentages[effect] ?: effect.initial

    fun withValue(effect: DioramaEffect, value: Int) =
        Diorama(percentages + (effect to value.coerceIn(0, 100)))

    fun preview() {
        fun amount(effect: DioramaEffect) = get(effect) / 100f
        GameActivity.nativeSetDiorama(
            amount(DioramaEffect.SMOOTH), amount(DioramaEffect.COLOR), amount(DioramaEffect.BLOOM),
            amount(DioramaEffect.SHADOW), amount(DioramaEffect.MINIATURE),
        )
    }

    // The launcher and :game have separate preference caches. Replace the file as a unit.
    fun save(dir: File) {
        val temp = File(dir, "$FILE.tmp")
        temp.writeText(DioramaEffect.entries.joinToString("\n") { "${it.name}=${get(it)}" })
        check(temp.renameTo(File(dir, FILE)))
    }

    companion object {
        private const val FILE = "diorama.properties"
        fun appliesTo(choice: Shaders.Choice): Boolean {
            val shader = choice as? Shaders.Choice.Shader ?: return false
            return when (Shaders.builtin(shader.path)) {
                Shaders.Builtin.DIORAMA_HD, Shaders.Builtin.DIORAMA,
                Shaders.Builtin.DIORAMA_2X, Shaders.Builtin.DIORAMA_4X -> true
                else -> false
            }
        }

        fun load(dir: File): Diorama {
            val props = Properties()
            val file = File(dir, FILE)
            if (file.isFile) file.inputStream().use { props.load(it) }
            return Diorama(DioramaEffect.entries.associateWith {
                props.getProperty(it.name)?.toIntOrNull()?.takeIf { n -> n in 0..100 } ?: it.initial
            })
        }
    }
}

@Composable
fun DioramaControls(
    dir: File,
    modifier: Modifier = Modifier,
    onPreview: (Diorama) -> Unit = {},
) {
    var values by remember(dir) { mutableStateOf(Diorama.load(dir)) }
    var saved by remember(dir) { mutableStateOf(values) }
    fun persist() {
        if (values != saved) {
            values.save(dir)
            saved = values
        }
    }
    fun update(next: Diorama) {
        values = next
        onPreview(next)
    }
    DisposableEffect(dir) { onDispose { persist() } }

    Column(modifier.fillMaxWidth().padding(12.dp)) {
        for (effect in DioramaEffect.entries) {
            val label = stringResource(effect.label)
            val value = values[effect]
            Text("$label $value\u00A0%", style = MaterialTheme.typography.bodyMedium)
            Slider(
                value = value.toFloat(),
                onValueChange = { update(values.withValue(effect, it.roundToInt())) },
                onValueChangeFinished = { persist() },
                valueRange = 0f..100f,
                modifier = Modifier.fillMaxWidth().semantics { contentDescription = label },
            )
        }
        OutlinedButton(onClick = { update(Diorama()); persist() }, modifier = Modifier.fillMaxWidth()) {
            Text(stringResource(R.string.diorama_reset))
        }
    }
}
