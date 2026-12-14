package io.github.doutorraposo.moonpearl

import java.io.File
import org.junit.Assert.assertEquals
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
    fun invalidAndMissingValuesUseTheirOwnDefaults() {
        File(dir.root, "diorama.properties").writeText("COLOR=101\nBLOOM=bad\nMINIATURE=13\nSHADOW=-1")
        assertEquals(listOf(80, 65, 35, 40, 13), levels())
    }
}
