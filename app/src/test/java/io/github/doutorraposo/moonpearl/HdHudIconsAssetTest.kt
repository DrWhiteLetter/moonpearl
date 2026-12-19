package io.github.doutorraposo.moonpearl

import org.junit.Assert.assertEquals
import org.junit.Assert.assertNotNull
import org.junit.Assert.assertTrue
import org.junit.Test
import java.io.File
import java.nio.ByteBuffer
import java.nio.ByteOrder

class HdHudIconsAssetTest {

    private fun assertValidRgbaPng(relativePath: String, expectedWidth: Int, expectedHeight: Int) {
        val candidates = listOf(
            File("src/main/assets/$relativePath"),
            File("app/src/main/assets/$relativePath"),
        )
        val file = candidates.firstOrNull { it.isFile }
        assertNotNull("Expected bundled $relativePath under app/src/main/assets/", file)

        val header = file!!.inputStream().use { input ->
            val buf = ByteArray(33)
            assertEquals(33, input.read(buf))
            buf
        }

        val sig = byteArrayOf(0x89.toByte(), 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A)
        assertTrue("PNG signature mismatch for $relativePath", header.copyOfRange(0, 8).contentEquals(sig))

        val bb = ByteBuffer.wrap(header).order(ByteOrder.BIG_ENDIAN)
        assertEquals(13, bb.getInt(8))
        assertEquals("IHDR", String(header, 12, 4, Charsets.US_ASCII))
        assertEquals(expectedWidth, bb.getInt(16))
        assertEquals(expectedHeight, bb.getInt(20))
        assertEquals(8, header[24].toInt() and 0xFF)
        assertEquals(6, header[25].toInt() and 0xFF) // RGBA
    }

    @Test
    fun bundledHudStatusAtlasIsValid512RgbaPng() {
        assertValidRgbaPng("hd-hud/hud_status_hd.png", 512, 512)
    }

    @Test
    fun bundledHudItemsAtlasIsValid384RgbaPng() {
        assertValidRgbaPng("hd-pack/hud/hud_items.png", 384, 384)
    }
}
