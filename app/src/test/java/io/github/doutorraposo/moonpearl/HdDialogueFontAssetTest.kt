package io.github.doutorraposo.moonpearl

import org.junit.Assert.assertEquals
import org.junit.Assert.assertNotNull
import org.junit.Assert.assertTrue
import org.junit.Test
import java.io.File
import java.nio.ByteBuffer
import java.nio.ByteOrder

class HdDialogueFontAssetTest {

    @Test
    fun bundledDialogueFontAtlasIsValid1024RgbaPng() {
        val candidates = listOf(
            File("src/main/assets/hd-hud/dialogue_font_hd.png"),
            File("app/src/main/assets/hd-hud/dialogue_font_hd.png"),
        )
        val file = candidates.firstOrNull { it.isFile }
        assertNotNull("Expected bundled dialogue_font_hd.png under app/src/main/assets/hd-hud/", file)

        val header = file!!.inputStream().use { input ->
            val buf = ByteArray(33)
            assertEquals(33, input.read(buf))
            buf
        }

        val sig = byteArrayOf(0x89.toByte(), 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A)
        assertTrue("PNG signature mismatch", header.copyOfRange(0, 8).contentEquals(sig))

        val bb = ByteBuffer.wrap(header).order(ByteOrder.BIG_ENDIAN)
        val ihdrLen = bb.getInt(8)
        val ihdrTag = String(header, 12, 4, Charsets.US_ASCII)
        val width = bb.getInt(16)
        val height = bb.getInt(20)
        val bitDepth = header[24].toInt() and 0xFF
        val colorType = header[25].toInt() and 0xFF

        assertEquals(13, ihdrLen)
        assertEquals("IHDR", ihdrTag)
        assertEquals(1024, width)
        assertEquals(1024, height)
        assertEquals(8, bitDepth)
        assertEquals(6, colorType) // RGBA
    }
}
