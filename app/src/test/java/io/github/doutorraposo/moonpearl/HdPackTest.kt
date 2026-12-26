package io.github.doutorraposo.moonpearl

import org.junit.Assert.assertEquals
import org.junit.Assert.assertNotNull
import org.junit.Assert.assertTrue
import org.junit.Test
import java.io.ByteArrayInputStream
import java.io.File
import java.nio.ByteBuffer
import java.nio.ByteOrder
import java.nio.charset.StandardCharsets

class HdPackTest {

    private fun pngHeader(
        width: Int,
        height: Int,
        bitDepth: Int = 8,
        colorType: Int = 6,
    ): ByteArray {
        val buf = ByteBuffer.allocate(33).order(ByteOrder.BIG_ENDIAN)
        buf.put(byteArrayOf(0x89.toByte(), 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A))
        buf.putInt(13) // IHDR length
        buf.put("IHDR".toByteArray(StandardCharsets.US_ASCII))
        buf.putInt(width)
        buf.putInt(height)
        buf.put(bitDepth.toByte())
        buf.put(colorType.toByte())
        buf.put(0) // compression
        buf.put(0) // filter
        buf.put(0) // interlace
        buf.putInt(0) // CRC placeholder (header check only reads signature + IHDR fields)
        return buf.array()
    }

    private fun memorySource(files: Map<String, ByteArray>): HdPack.AssetSource =
        HdPack.AssetSource { rel -> files[rel]?.let(::ByteArrayInputStream) }

    private fun validManifestJson(
        schemaVersion: Int = 1,
        scale: Int = 4,
        maxAtlasDimension: Int = 2048,
        maxTotalDecodedBytes: Long = 1048576L,
        hudFile: String = "hud/hud_items.png",
        tileFile: String = "tiles/ow_grass.png",
        extraTerrain: String = "",
        extraRoot: String = "",
    ): String = """
        {
          "schema_version": $schemaVersion,
          "pack_id": "unit-test-pack",
          "name": "Unit Test Pack",
          "scale": $scale,
          "tile_size": 64,
          "subtile_size": 32,
          "max_atlas_dimension": $maxAtlasDimension,
          "max_total_decoded_bytes": $maxTotalDecodedBytes,
          "hud_sheets": [
            {
              "id": "hud_items",
              "file": "$hudFile",
              "scene_group": "hud",
              "cell_width": 64,
              "cell_height": 64,
              "columns": 2,
              "rows": 2,
              "alpha_cutout": true
            }
          ],
          "terrain_tiles": [
            {
              "id": "ow_grass",
              "file": "$tileFile",
              "scene_group": "overworld_lightworld",
              "map16_ids": [52],
              "map8_words": ["0x08aa", "0x08aa", "0x08aa", "0x08aa"],
              "repeatable": true,
              "alpha_cutout": false
            }$extraTerrain
          ]$extraRoot
        }
    """.trimIndent()

    @Test
    fun bundledPilotPackLoadsReady() {
        val candidates = listOf(
            File("src/main/assets/hd-pack"),
            File("app/src/main/assets/hd-pack"),
        )
        val packDir = candidates.firstOrNull { it.isDirectory }
        assertNotNull("Expected bundled hd-pack directory under app/src/main/assets/hd-pack", packDir)

        val resolution = HdPack.loadFromDirectory(packDir!!)
        assertTrue("Expected Ready, got $resolution", resolution is HdPack.Resolution.Ready)
        val pack = (resolution as HdPack.Resolution.Ready).pack
        assertEquals("moonpearl-pilot-4x", pack.packId)
        assertEquals(4, pack.scale)
        assertEquals(64, pack.tileSize)
        assertEquals(32, pack.subtileSize)
        assertEquals(1, pack.hudSheets.size)
        assertTrue("Expected at least 339 terrain tiles, got ${pack.terrainTiles.size}", pack.terrainTiles.size >= 339)
        assertEquals(13, pack.sprites.size)
        assertNotNull(pack.hudSheetById("hud_items"))
        val linkCore = pack.spriteById("link_core")
        assertNotNull(linkCore)
        assertEquals("sprites/link/link_core.png", linkCore!!.path)
        assertEquals(4, linkCore.cols)
        assertEquals(3, linkCore.rows)
        assertEquals(128, linkCore.cellWidth)
        assertEquals(128, linkCore.cellHeight)
        assertEquals(512, linkCore.width)
        assertEquals(384, linkCore.height)
        assertTrue(linkCore.alphaCutout)
        val soldierBodies = pack.spriteById("spr_073_soldier_bodies")
        assertNotNull(soldierBodies)
        assertEquals(512, soldierBodies!!.width)
        assertEquals(128, soldierBodies.height)
        assertNotNull(pack.spriteById("spr_006_drops_bushes_a"))
        assertNotNull(pack.spriteById("spr_074_villagers_kakariko"))
        assertNotNull(pack.spriteById("spr_081_uncle_house"))
        assertNotNull(pack.terrainById("ow_grass"))
        assertNotNull(pack.terrainById("ow_bush_cut"))
        assertNotNull(pack.terrainById("ow_m16_0377"))
        assertNotNull(pack.terrainById("in_104_r00_c00"))
        assertNotNull(pack.terrainById("in_104_r05_c06"))
        assertNotNull(pack.terrainById("in_104_r10_c13"))
        assertNotNull(pack.terrainById("in_pot"))
        assertNotNull(pack.terrainById("in_pot_pedestal"))
        assertNotNull(pack.terrainById("in_chest_closed"))
        assertNotNull(pack.terrainById("in_chest_open"))
        assertTrue(pack.roomShapes!!.count > 2000)
        val water = pack.terrainById("ow_water")
        assertNotNull(water)
        // No per-block glint: it would outline the animated blocks.
        assertEquals("none", water!!.animKind)
        assertEquals(16, water.animPeriod)
        assertEquals(4, water.frames.size)
        val torch = pack.terrainById("in_torch_lit")
        assertNotNull(torch)
        assertEquals("torch", torch!!.animKind)
        assertEquals(3, torch.frames.size)
        assertEquals(listOf("ow_grass", "dw_m16_0052"), pack.terrainByMap16Id(52).map { it.id })
        assertTrue(pack.totalDecodedBytes in 1..pack.maxTotalDecodedBytes)
    }

    @Test
    fun validInMemoryPackLoadsReady() {
        val source = memorySource(
            mapOf(
                "manifest.json" to validManifestJson().toByteArray(StandardCharsets.UTF_8),
                "hud/hud_items.png" to pngHeader(128, 128),
                "tiles/ow_grass.png" to pngHeader(64, 64),
            ),
        )
        val resolution = HdPack.load(source)
        assertTrue("Expected Ready, got $resolution", resolution is HdPack.Resolution.Ready)
        val pack = (resolution as HdPack.Resolution.Ready).pack
        assertEquals(128L * 128L * 4L + 64L * 64L * 4L, pack.totalDecodedBytes)
    }

    @Test
    fun missingManifestFallsBack() {
        val res = HdPack.load(memorySource(emptyMap()))
        assertTrue(res is HdPack.Resolution.Fallback)
        assertTrue((res as HdPack.Resolution.Fallback).reason.contains("manifest.json"))
    }

    @Test
    fun malformedJsonFallsBack() {
        val res = HdPack.load(memorySource(mapOf("manifest.json" to "{not valid json".toByteArray())))
        assertTrue(res is HdPack.Resolution.Fallback)
        assertTrue((res as HdPack.Resolution.Fallback).reason.contains("Malformed"))
    }

    @Test
    fun wrongSchemaVersionFallsBack() {
        val source = memorySource(
            mapOf(
                "manifest.json" to validManifestJson(schemaVersion = 2).toByteArray(),
                "hud/hud_items.png" to pngHeader(128, 128),
                "tiles/ow_grass.png" to pngHeader(64, 64),
            ),
        )
        val res = HdPack.load(source)
        assertTrue(res is HdPack.Resolution.Fallback)
        assertTrue((res as HdPack.Resolution.Fallback).reason.contains("schema_version"))
    }

    @Test
    fun wrongScaleFallsBack() {
        val source = memorySource(
            mapOf(
                "manifest.json" to validManifestJson(scale = 2).toByteArray(),
                "hud/hud_items.png" to pngHeader(128, 128),
                "tiles/ow_grass.png" to pngHeader(64, 64),
            ),
        )
        val res = HdPack.load(source)
        assertTrue(res is HdPack.Resolution.Fallback)
        assertTrue((res as HdPack.Resolution.Fallback).reason.contains("scale"))
    }

    @Test
    fun missingPngFileFallsBack() {
        val source = memorySource(
            mapOf(
                "manifest.json" to validManifestJson().toByteArray(),
                "hud/hud_items.png" to pngHeader(128, 128),
            ),
        )
        val res = HdPack.load(source)
        assertTrue(res is HdPack.Resolution.Fallback)
        assertTrue((res as HdPack.Resolution.Fallback).reason.contains("ow_grass"))
    }

    @Test
    fun pathTraversalFallsBack() {
        val source = memorySource(
            mapOf(
                "manifest.json" to validManifestJson(tileFile = "../escape.png").toByteArray(),
                "hud/hud_items.png" to pngHeader(128, 128),
            ),
        )
        val res = HdPack.load(source)
        assertTrue(res is HdPack.Resolution.Fallback)
        assertTrue((res as HdPack.Resolution.Fallback).reason.contains("Unsafe"))
    }

    @Test
    fun corruptPngHeaderFallsBack() {
        val source = memorySource(
            mapOf(
                "manifest.json" to validManifestJson().toByteArray(),
                "hud/hud_items.png" to pngHeader(128, 128),
                "tiles/ow_grass.png" to "not a png".toByteArray(),
            ),
        )
        val res = HdPack.load(source)
        assertTrue(res is HdPack.Resolution.Fallback)
        assertTrue((res as HdPack.Resolution.Fallback).reason.contains("invalid RGBA PNG"))
    }

    @Test
    fun nonRgbaPngFallsBack() {
        val source = memorySource(
            mapOf(
                "manifest.json" to validManifestJson().toByteArray(),
                "hud/hud_items.png" to pngHeader(128, 128),
                "tiles/ow_grass.png" to pngHeader(64, 64, colorType = 2),
            ),
        )
        val res = HdPack.load(source)
        assertTrue(res is HdPack.Resolution.Fallback)
        assertTrue((res as HdPack.Resolution.Fallback).reason.contains("invalid RGBA PNG"))
    }

    @Test
    fun wrongTileDimensionsFallsBack() {
        val source = memorySource(
            mapOf(
                "manifest.json" to validManifestJson().toByteArray(),
                "hud/hud_items.png" to pngHeader(128, 128),
                "tiles/ow_grass.png" to pngHeader(48, 48),
            ),
        )
        val res = HdPack.load(source)
        assertTrue(res is HdPack.Resolution.Fallback)
        assertTrue((res as HdPack.Resolution.Fallback).reason.contains("48x48"))
    }

    @Test
    fun mismatchedHudSheetDimensionsFallsBack() {
        val source = memorySource(
            mapOf(
                "manifest.json" to validManifestJson().toByteArray(),
                "hud/hud_items.png" to pngHeader(64, 64), // manifest expects 2x2 * 64 = 128x128
                "tiles/ow_grass.png" to pngHeader(64, 64),
            ),
        )
        val res = HdPack.load(source)
        assertTrue(res is HdPack.Resolution.Fallback)
        assertTrue((res as HdPack.Resolution.Fallback).reason.contains("128x128"))
    }

    @Test
    fun duplicateIdFallsBack() {
        val dup = """,
            {
              "id": "ow_grass",
              "file": "tiles/ow_grass.png",
              "scene_group": "overworld_lightworld",
              "map16_ids": [52],
              "map8_words": ["0x08aa", "0x08aa", "0x08aa", "0x08aa"],
              "repeatable": true,
              "alpha_cutout": false
            }
        """.trimIndent()
        val source = memorySource(
            mapOf(
                "manifest.json" to validManifestJson(extraTerrain = dup).toByteArray(),
                "hud/hud_items.png" to pngHeader(128, 128),
                "tiles/ow_grass.png" to pngHeader(64, 64),
            ),
        )
        val res = HdPack.load(source)
        assertTrue(res is HdPack.Resolution.Fallback)
        assertTrue((res as HdPack.Resolution.Fallback).reason.contains("Duplicate"))
    }

    @Test
    fun exceededAtlasDimensionFallsBack() {
        val source = memorySource(
            mapOf(
                "manifest.json" to validManifestJson(maxAtlasDimension = 64).toByteArray(),
                "hud/hud_items.png" to pngHeader(128, 128),
                "tiles/ow_grass.png" to pngHeader(64, 64),
            ),
        )
        val res = HdPack.load(source)
        assertTrue(res is HdPack.Resolution.Fallback)
        assertTrue((res as HdPack.Resolution.Fallback).reason.contains("max_atlas_dimension"))
    }

    @Test
    fun exceededDecodedBytesBudgetFallsBack() {
        val source = memorySource(
            mapOf(
                "manifest.json" to validManifestJson(maxTotalDecodedBytes = 1024L).toByteArray(),
                "hud/hud_items.png" to pngHeader(128, 128),
                "tiles/ow_grass.png" to pngHeader(64, 64),
            ),
        )
        val res = HdPack.load(source)
        assertTrue(res is HdPack.Resolution.Fallback)
        assertTrue((res as HdPack.Resolution.Fallback).reason.contains("max_total_decoded_bytes"))
    }

    @Test
    fun decodedBytesBudgetAppliesPerTileGroup() {
        val darkTile = """,
            {
              "id": "dw_grass",
              "file": "tiles/dw_grass.png",
              "scene_group": "overworld_darkworld",
              "map16_ids": [52],
              "map8_words": ["0x08aa", "0x08aa", "0x08aa", "0x08aa"],
              "repeatable": true,
              "alpha_cutout": false
            }"""
        // HUD sheet plus one tile: each world has one, and only one is loaded at a time.
        val budget = 128L * 128L * 4L + 64L * 64L * 4L
        fun load(max: Long) = HdPack.load(
            memorySource(
                mapOf(
                    "manifest.json" to
                        validManifestJson(maxTotalDecodedBytes = max, extraTerrain = darkTile).toByteArray(),
                    "hud/hud_items.png" to pngHeader(128, 128),
                    "tiles/ow_grass.png" to pngHeader(64, 64),
                    "tiles/dw_grass.png" to pngHeader(64, 64),
                ),
            ),
        )
        val res = load(budget)
        assertTrue("Expected Ready, got $res", res is HdPack.Resolution.Ready)
        assertEquals(budget, (res as HdPack.Resolution.Ready).pack.totalDecodedBytes)
        assertTrue(load(budget - 1) is HdPack.Resolution.Fallback)
    }

    private fun roomKeys(vararg keys: Long, version: Int = 1, columns: Int = 2): ByteArray {
        val buf = ByteBuffer.allocate(16 + keys.size * 8).order(ByteOrder.LITTLE_ENDIAN)
        buf.put("MPRS".toByteArray(StandardCharsets.US_ASCII)).putInt(version).putInt(keys.size).putInt(columns)
        keys.forEach(buf::putLong)
        return buf.array()
    }

    @Test
    fun roomShapesAreCheckedAndCountNextToATileGroup() {
        val entry = """, "room_shapes": {"file": "rooms/s.png", "keys": "rooms/s.keys"}"""
        fun load(
            keys: ByteArray? = roomKeys(3, 7, Long.MIN_VALUE), // unsigned: the last key is the largest
            png: ByteArray? = pngHeader(64, 64),
            max: Long = 1048576L,
            root: String = entry,
        ) = HdPack.load(
            memorySource(
                buildMap {
                    put("manifest.json", validManifestJson(maxTotalDecodedBytes = max, extraRoot = root).toByteArray())
                    put("hud/hud_items.png", pngHeader(128, 128))
                    put("tiles/ow_grass.png", pngHeader(64, 64))
                    keys?.let { put("rooms/s.keys", it) }
                    png?.let { put("rooms/s.png", it) }
                },
            ),
        )

        val res = load()
        assertTrue("Expected Ready, got $res", res is HdPack.Resolution.Ready)
        assertEquals(
            HdPack.RoomShapes("rooms/s.png", "rooms/s.keys", 3, 64, 64),
            (res as HdPack.Resolution.Ready).pack.roomShapes,
        )
        assertEquals(null, (load(root = "") as HdPack.Resolution.Ready).pack.roomShapes)

        val bad = listOf(
            load(keys = null),
            load(png = null),
            load(keys = roomKeys(7, 3)),
            load(keys = roomKeys(3, 3)),
            load(keys = roomKeys(3, 7, 9, version = 2)),
            load(keys = roomKeys(3, 7, 9, columns = 0)),
            load(keys = roomKeys(3, 7, 9).copyOf(39)),
            load(keys = ByteArray(0)),
            load(png = pngHeader(64, 32)),
            load(root = """, "room_shapes": 1"""),
            load(root = """, "room_shapes": {"file": "rooms/s.png"}"""),
            load(root = """, "room_shapes": {"file": "rooms/s.png", "keys": "../s.keys"}"""),
        )
        bad.forEach { assertTrue("Expected Fallback, got $it", it is HdPack.Resolution.Fallback) }
    }

    @Test
    fun roomShapesShareTheBudgetWithATileGroup() {
        val shapes = (1L..64L).toList().toLongArray() // 8 x 8 shapes: 256 x 256
        val group = 64L * 64L * 4L
        val rooms = 256L * 256L * 4L
        fun load(max: Long) = HdPack.load(
            memorySource(
                mapOf(
                    "manifest.json" to validManifestJson(
                        maxTotalDecodedBytes = max,
                        extraRoot = """, "room_shapes": {"file": "s.png", "keys": "s.keys"}""",
                    ).toByteArray(),
                    "hud/hud_items.png" to pngHeader(128, 128),
                    "tiles/ow_grass.png" to pngHeader(64, 64),
                    "s.keys" to roomKeys(*shapes, columns = 8),
                    "s.png" to pngHeader(256, 256),
                ),
            ),
        )
        assertTrue(load(group + rooms) is HdPack.Resolution.Ready)
        assertTrue((load(group + rooms - 1) as HdPack.Resolution.Fallback).reason.contains("room_shapes"))
    }

    @Test
    fun animatedTileMetadataAndFramesLoadReady() {
        val animTile = """,
            {
              "id": "ow_water",
              "file": "tiles/ow_water.png",
              "scene_group": "overworld_lightworld",
              "map16_ids": [717],
              "map8_words": ["0x1dfe", "0x1dfe", "0x1dfe", "0x1dfe"],
              "repeatable": true,
              "alpha_cutout": false,
              "anim_kind": "water",
              "anim_period": 16,
              "frames": ["tiles/ow_water.png", "tiles/ow_water_f1.png"]
            }
        """.trimIndent()
        val source = memorySource(
            mapOf(
                "manifest.json" to validManifestJson(extraTerrain = animTile).toByteArray(),
                "hud/hud_items.png" to pngHeader(128, 128),
                "tiles/ow_grass.png" to pngHeader(64, 64),
                "tiles/ow_water.png" to pngHeader(64, 64),
                "tiles/ow_water_f1.png" to pngHeader(64, 64),
            ),
        )
        val res = HdPack.load(source)
        assertTrue("Expected Ready, got $res", res is HdPack.Resolution.Ready)
        val pack = (res as HdPack.Resolution.Ready).pack
        val water = pack.terrainById("ow_water")!!
        assertEquals("water", water.animKind)
        assertEquals(16, water.animPeriod)
        assertEquals(2, water.frames.size)
        assertEquals(128L * 128L * 4L + 64L * 64L * 4L * 3L, pack.totalDecodedBytes)
    }

    @Test
    fun invalidAnimKindFallsBack() {
        val badAnim = """,
            {
              "id": "ow_water",
              "file": "tiles/ow_water.png",
              "scene_group": "overworld_lightworld",
              "map16_ids": [717],
              "map8_words": ["0x1dfe", "0x1dfe", "0x1dfe", "0x1dfe"],
              "repeatable": true,
              "alpha_cutout": false,
              "anim_kind": "unknown_kind"
            }
        """.trimIndent()
        val source = memorySource(
            mapOf(
                "manifest.json" to validManifestJson(extraTerrain = badAnim).toByteArray(),
                "hud/hud_items.png" to pngHeader(128, 128),
                "tiles/ow_grass.png" to pngHeader(64, 64),
                "tiles/ow_water.png" to pngHeader(64, 64),
            ),
        )
        val res = HdPack.load(source)
        assertTrue(res is HdPack.Resolution.Fallback)
        assertTrue((res as HdPack.Resolution.Fallback).reason.contains("anim_kind"))
    }

    @Test
    fun missingAnimFrameFallsBack() {
        val badFrames = """,
            {
              "id": "ow_water",
              "file": "tiles/ow_water.png",
              "scene_group": "overworld_lightworld",
              "map16_ids": [717],
              "map8_words": ["0x1dfe", "0x1dfe", "0x1dfe", "0x1dfe"],
              "repeatable": true,
              "alpha_cutout": false,
              "anim_kind": "water",
              "frames": ["tiles/ow_water.png", "tiles/missing_f1.png"]
            }
        """.trimIndent()
        val source = memorySource(
            mapOf(
                "manifest.json" to validManifestJson(extraTerrain = badFrames).toByteArray(),
                "hud/hud_items.png" to pngHeader(128, 128),
                "tiles/ow_grass.png" to pngHeader(64, 64),
                "tiles/ow_water.png" to pngHeader(64, 64),
            ),
        )
        val res = HdPack.load(source)
        assertTrue(res is HdPack.Resolution.Fallback)
        assertTrue((res as HdPack.Resolution.Fallback).reason.contains("missing_f1.png"))
    }
}
