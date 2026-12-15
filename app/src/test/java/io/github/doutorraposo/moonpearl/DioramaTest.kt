package io.github.doutorraposo.moonpearl

import java.io.File
import org.junit.Assert.assertEquals
import org.junit.Assert.assertFalse
import org.junit.Assert.assertTrue
import org.junit.Rule
import org.junit.Test
import org.junit.rules.TemporaryFolder

class DioramaTest {
    @get:Rule val dir = TemporaryFolder()

    private fun read() = Diorama.load(dir.root)
    private fun levels() = DioramaEffect.entries.map(read()::get)

    @Test
    fun firstLaunchAndResetUseTheAlphaPreset() {
        val defaults = listOf(80, 65, 35, 40, 25)
        assertEquals(defaults, levels())
        read().withValue(DioramaEffect.BLOOM, 90).save(dir.root)
        Diorama().save(dir.root)
        assertEquals(defaults, levels())
    }

    @Test
    fun eachControlRoundTripsIndependently() {
        for (effect in DioramaEffect.entries) {
            for (value in listOf(0, 100, effect.initial)) {
                read().withValue(effect, value).save(dir.root)
                val restored = read()
                for (other in DioramaEffect.entries) {
                    assertEquals(if (effect == other) value else other.initial, restored[other])
                }
            }
        }
    }

    @Test
    fun switchingBetweenHdAndAnImportedShaderPreservesAllFiveLevels() {
        val expected = listOf(0, 17, 100, 54, 91)
        var values = Diorama()
        for ((effect, level) in DioramaEffect.entries.zip(expected)) {
            values = values.withValue(effect, level)
        }
        values.save(dir.root)

        val hd = Shaders.Choice.Shader(Shaders.Builtin.DIORAMA_HD.path)
        val custom = Shaders.Choice.Shader("shaders/custom/diorama-hd.glsl")
        val ownShader = File(dir.root, custom.path).apply {
            parentFile.mkdirs()
            writeText("""#pragma parameter DIORAMA_SMOOTH "Test" 0.21 0.0 1.0 0.01""")
        }
        val shaderContents = ownShader.readText()
        var ini = Ini("")
        assertEquals(Shaders.Choice.Sharp, Shaders.current(ini))
        for (choice in listOf(custom, hd, Shaders.Choice.Sharp, hd, custom)) {
            Shaders.apply(ini, choice)
            ini = Ini(ini.text)
            if (choice == custom) Shaders.validate(ini, dir.root)
            assertEquals(choice, Shaders.current(ini))
            assertEquals(choice == hd, Diorama.appliesTo(Shaders.current(ini)))
            assertEquals(expected, levels())
            assertEquals(listOf(custom.path), Shaders.imported(dir.root))
            assertEquals(shaderContents, ownShader.readText())
        }
        Shaders.apply(ini, hd, openGl = false)
        assertFalse(Diorama.appliesTo(Shaders.current(ini)))
        assertTrue(Shaders.Builtin.DIORAMA_HD in Shaders.availableBuiltins)
    }

    @Test
    fun invalidAndMissingValuesUseTheirOwnDefaults() {
        File(dir.root, "diorama.properties").writeText("COLOR=101\nBLOOM=bad\nMINIATURE=13\nSHADOW=-1")
        assertEquals(listOf(80, 65, 35, 40, 13), levels())
    }
}
