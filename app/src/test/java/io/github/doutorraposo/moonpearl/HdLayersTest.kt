package io.github.doutorraposo.moonpearl

import java.io.File
import org.junit.Assert.assertEquals
import org.junit.Assert.assertFalse
import org.junit.Assert.assertTrue
import org.junit.Rule
import org.junit.Test
import org.junit.rules.TemporaryFolder

class HdLayersTest {
    @get:Rule
    val dir = TemporaryFolder()

    @Test
    fun defaultsAreBothEnabled() {
        val loaded = HdLayers.load(dir.root)
        assertTrue(loaded.worldTilesEnabled)
        assertTrue(loaded.spritesEnabled)
    }

    @Test
    fun worldTilesAndSpritesToggleAndPersistIndependently() {
        HdLayers().withWorldTiles(false).save(dir.root)
        var restored = HdLayers.load(dir.root)
        assertFalse(restored.worldTilesEnabled)
        assertTrue(restored.spritesEnabled)

        restored.withWorldTiles(true).withSprites(false).save(dir.root)
        restored = HdLayers.load(dir.root)
        assertTrue(restored.worldTilesEnabled)
        assertFalse(restored.spritesEnabled)

        restored.withWorldTiles(false).save(dir.root)
        restored = HdLayers.load(dir.root)
        assertFalse(restored.worldTilesEnabled)
        assertFalse(restored.spritesEnabled)
    }

    @Test
    fun crossProcessStyleReloadReflectsLatestSave() {
        // Simulate Settings process saving initial state, then :game Pause menu toggling.
        HdLayers(worldTilesEnabled = true, spritesEnabled = true).save(dir.root)
        val settingsBefore = HdLayers.load(dir.root)
        assertEquals(HdLayers(worldTilesEnabled = true, spritesEnabled = true), settingsBefore)

        val pauseMenuEdited = HdLayers.load(dir.root).withWorldTiles(false).withSprites(false)
        pauseMenuEdited.save(dir.root)

        val settingsAfter = HdLayers.load(dir.root)
        assertEquals(pauseMenuEdited, settingsAfter)
    }

    @Test
    fun invalidOrPartialPropertiesFallBackToEnabled() {
        File(dir.root, "hd_layers.properties").writeText(
            "hd_world_tiles_enabled=not_a_bool\nhd_sprites_enabled=false\n",
        )
        val restored = HdLayers.load(dir.root)
        assertTrue(restored.worldTilesEnabled)
        assertFalse(restored.spritesEnabled)
    }

    @Test
    fun sdlAndZsprFallbacksKeepHdLayerPreferencesIntact() {
        val ini = Ini("[Graphics]\nOutputMethod = OpenGL ES\nShader = shaders/builtin/diorama-hd/diorama-hd.glslp\n")
        HdLayers(worldTilesEnabled = false, spritesEnabled = true).save(dir.root)

        // Switching to SDL output or selecting a custom ZSPR leaves persisted HD layer toggles untouched.
        Shaders.useOpenGl(ini, false)
        assertEquals("SDL", ini["Graphics", "OutputMethod"])
        ini["Graphics", "LinkGraphics"] = "sprites/custom.zspr"

        val restored = HdLayers.load(dir.root)
        assertFalse(restored.worldTilesEnabled)
        assertTrue(restored.spritesEnabled)
    }
}
