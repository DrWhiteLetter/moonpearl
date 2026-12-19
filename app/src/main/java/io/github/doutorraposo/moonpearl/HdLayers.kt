package io.github.doutorraposo.moonpearl

import java.io.File
import java.util.Properties

/**
 * Persisted toggles for the independent 4x HD rendering layers.
 *
 * Stored in `hd_layers.properties` inside the game directory so the main UI process
 * ([SettingsActivity]) and the `:game` process ([GameActivity] / [GameMenuActivity]) always read
 * the same current state without cross-process SharedPreferences cache drift.
 */
data class HdLayers(
    val worldTilesEnabled: Boolean = true,
    val spritesEnabled: Boolean = true,
) {
    fun withWorldTiles(enabled: Boolean) = copy(worldTilesEnabled = enabled)
    fun withSprites(enabled: Boolean) = copy(spritesEnabled = enabled)

    fun syncNative() {
        GameActivity.nativeSetHdLayersEnabled(worldTilesEnabled, spritesEnabled)
    }

    fun save(dir: File) {
        dir.mkdirs()
        val temp = File(dir, "$FILE.tmp")
        temp.writeText("$KEY_WORLD_TILES=$worldTilesEnabled\n$KEY_SPRITES=$spritesEnabled\n")
        val target = File(dir, FILE)
        if (!temp.renameTo(target)) {
            temp.copyTo(target, overwrite = true)
            temp.delete()
        }
    }

    companion object {
        private const val FILE = "hd_layers.properties"
        private const val KEY_WORLD_TILES = "hd_world_tiles_enabled"
        private const val KEY_SPRITES = "hd_sprites_enabled"

        fun load(dir: File): HdLayers {
            val file = File(dir, FILE)
            if (!file.isFile) return HdLayers()
            val props = Properties()
            runCatching { file.inputStream().use { props.load(it) } }
            return HdLayers(
                worldTilesEnabled = parseBoolean(props.getProperty(KEY_WORLD_TILES), default = true),
                spritesEnabled = parseBoolean(props.getProperty(KEY_SPRITES), default = true),
            )
        }

        private fun parseBoolean(raw: String?, default: Boolean): Boolean = when (raw?.trim()?.lowercase()) {
            "true", "1", "yes", "on" -> true
            "false", "0", "no", "off" -> false
            else -> default
        }
    }
}
