package io.github.doutorraposo.moonpearl

import android.content.res.AssetManager
import java.io.ByteArrayOutputStream
import java.io.File
import java.io.InputStream
import java.nio.ByteBuffer
import java.nio.ByteOrder
import java.nio.charset.StandardCharsets

/**
 * Loader and strict validator for Moon Pearl 4x HD asset packs (`hd-pack/manifest.json` + RGBA PNGs).
 *
 * Any malformed JSON, unsupported schema/scale, missing file, invalid PNG header/dimensions,
 * duplicate ID, or exceeded atlas/memory budget resolves to [Resolution.Fallback] so the game
 * cleanly falls back to stock graphics without partial or broken assets.
 */
object HdPack {
    const val DEFAULT_ASSET_DIR = "hd-pack"
    const val MANIFEST_FILE = "manifest.json"
    const val SUPPORTED_SCHEMA_VERSION = 1
    const val REQUIRED_SCALE = 4
    const val REQUIRED_TILE_SIZE = 64
    const val REQUIRED_SUBTILE_SIZE = 32
    const val HARD_MAX_ATLAS_DIMENSION = 4096
    const val HARD_MAX_DECODED_BYTES = 64L * 1024L * 1024L
    const val MAX_ANIM_FRAMES = 8
    const val MAX_ANIM_PERIOD = 255
    const val ROOM_SHAPE_SIZE = 32
    const val MAX_ROOM_SHAPES = 4095
    val VALID_ANIM_KINDS = setOf("none", "water", "flower", "torch")
    private const val DARK_SCENE_GROUP = "overworld_darkworld"
    private const val MAX_MANIFEST_BYTES = 2 * 1024 * 1024

    fun interface AssetSource {
        /** Opens [relativePath] inside the pack root, or returns null if missing. */
        fun open(relativePath: String): InputStream?
    }

    data class PngInfo(val width: Int, val height: Int, val bitDepth: Int, val colorType: Int)

    data class HudSheet(
        val id: String,
        val file: String,
        val sceneGroup: String,
        val cellWidth: Int,
        val cellHeight: Int,
        val columns: Int,
        val rows: Int,
        val width: Int,
        val height: Int,
        val alphaCutout: Boolean,
    )

    data class TerrainTile(
        val id: String,
        val file: String,
        val sceneGroup: String,
        val map16Ids: List<Int>,
        val map8Words: List<String>,
        val width: Int,
        val height: Int,
        val repeatable: Boolean,
        val alphaCutout: Boolean,
        val animKind: String = "none",
        val animPeriod: Int = 0,
        val frames: List<String> = listOf(file),
    )

    data class SpriteSheet(
        val id: String,
        val path: String,
        val cols: Int,
        val rows: Int,
        val cellWidth: Int,
        val cellHeight: Int,
        val width: Int,
        val height: Int,
        val alphaCutout: Boolean,
    )

    /** Shape library of the rooms: palette indices, see hd_tile_layer.c. It stays loaded next to either tile group. */
    data class RoomShapes(
        val file: String,
        val keys: String,
        val count: Int,
        val width: Int,
        val height: Int,
    )

    data class Pack(
        val packId: String,
        val name: String,
        val scale: Int,
        val tileSize: Int,
        val subtileSize: Int,
        val maxAtlasDimension: Int,
        val maxTotalDecodedBytes: Long,
        /** HUD, sprites and the largest tile group: the game loads one group at a time. Without [roomShapes]. */
        val totalDecodedBytes: Long,
        val hudSheets: List<HudSheet>,
        val terrainTiles: List<TerrainTile>,
        val sprites: List<SpriteSheet> = emptyList(),
        val roomShapes: RoomShapes? = null,
    ) {
        fun hudSheetById(id: String): HudSheet? = hudSheets.firstOrNull { it.id == id }
        fun terrainById(id: String): TerrainTile? = terrainTiles.firstOrNull { it.id == id }
        fun terrainByMap16Id(map16Id: Int): List<TerrainTile> = terrainTiles.filter { map16Id in it.map16Ids }
        fun spriteById(id: String): SpriteSheet? = sprites.firstOrNull { it.id == id }
    }

    sealed interface Resolution {
        data class Ready(val pack: Pack) : Resolution
        data class Fallback(val reason: String) : Resolution
    }

    fun loadFromAssets(assets: AssetManager, rootDir: String = DEFAULT_ASSET_DIR): Resolution {
        val prefix = rootDir.trim('/')
        return load { rel ->
            val path = if (prefix.isEmpty()) rel else "$prefix/$rel"
            runCatching { assets.open(path) }.getOrNull()
        }
    }

    fun loadFromDirectory(dir: File): Resolution {
        if (!dir.isDirectory) return Resolution.Fallback("HD pack directory missing: ${dir.path}")
        val canonicalRoot = runCatching { dir.canonicalFile }.getOrElse {
            return Resolution.Fallback("Unable to resolve HD pack directory: ${it.message}")
        }
        return load { rel ->
            val target = File(canonicalRoot, rel)
            val canonicalTarget = runCatching { target.canonicalFile }.getOrNull() ?: return@load null
            val rootPrefix = canonicalRoot.path.trimEnd(File.separatorChar) + File.separatorChar
            if (!canonicalTarget.path.startsWith(rootPrefix) || !canonicalTarget.isFile) {
                null
            } else {
                runCatching { canonicalTarget.inputStream() }.getOrNull()
            }
        }
    }

    fun load(source: AssetSource): Resolution = runCatching { loadStrict(source) }.getOrElse {
        Resolution.Fallback("Unexpected HD pack load error: ${it.message ?: it::class.java.simpleName}")
    }

    private fun loadStrict(source: AssetSource): Resolution {
        val manifestBytes = source.open(MANIFEST_FILE)?.use { readBounded(it, MAX_MANIFEST_BYTES) }
            ?: return Resolution.Fallback("Missing $MANIFEST_FILE")
        if (manifestBytes.size > MAX_MANIFEST_BYTES) {
            return Resolution.Fallback("$MANIFEST_FILE exceeds size limit")
        }

        val root = try {
            val parsed = JsonParser(String(manifestBytes, StandardCharsets.UTF_8)).parse()
            parsed as? Map<*, *> ?: return Resolution.Fallback("Manifest root must be a JSON object")
        } catch (e: IllegalArgumentException) {
            return Resolution.Fallback("Malformed $MANIFEST_FILE: ${e.message}")
        }

        val schemaVersion = root.intField("schema_version")
            ?: return Resolution.Fallback("Missing or invalid schema_version")
        if (schemaVersion != SUPPORTED_SCHEMA_VERSION) {
            return Resolution.Fallback("Unsupported schema_version $schemaVersion (expected $SUPPORTED_SCHEMA_VERSION)")
        }

        val packId = root.nonBlankString("pack_id")
            ?: return Resolution.Fallback("Missing or blank pack_id")
        val name = (root["name"] as? String)?.takeIf { it.isNotBlank() } ?: packId

        val scale = root.intField("scale")
            ?: return Resolution.Fallback("Missing or invalid scale")
        if (scale != REQUIRED_SCALE) {
            return Resolution.Fallback("Unsupported scale $scale (expected $REQUIRED_SCALE)")
        }

        val tileSize = root.intField("tile_size")
            ?: return Resolution.Fallback("Missing or invalid tile_size")
        if (tileSize != REQUIRED_TILE_SIZE) {
            return Resolution.Fallback("Unsupported tile_size $tileSize (expected $REQUIRED_TILE_SIZE)")
        }

        val subtileSize = root.intField("subtile_size")
            ?: return Resolution.Fallback("Missing or invalid subtile_size")
        if (subtileSize != REQUIRED_SUBTILE_SIZE) {
            return Resolution.Fallback("Unsupported subtile_size $subtileSize (expected $REQUIRED_SUBTILE_SIZE)")
        }

        val maxAtlasDim = root.intField("max_atlas_dimension")
            ?: return Resolution.Fallback("Missing or invalid max_atlas_dimension")
        if (maxAtlasDim !in REQUIRED_TILE_SIZE..HARD_MAX_ATLAS_DIMENSION) {
            return Resolution.Fallback("max_atlas_dimension $maxAtlasDim out of range")
        }

        val maxDecodedBytes = root.longField("max_total_decoded_bytes")
            ?: return Resolution.Fallback("Missing or invalid max_total_decoded_bytes")
        if (maxDecodedBytes !in 1L..HARD_MAX_DECODED_BYTES) {
            return Resolution.Fallback("max_total_decoded_bytes $maxDecodedBytes out of range")
        }

        val rawHudSheets = when (val v = root["hud_sheets"]) {
            null -> emptyList<Any?>()
            is List<*> -> v
            else -> return Resolution.Fallback("hud_sheets must be a JSON array")
        }
        val rawTerrainTiles = when (val v = root["terrain_tiles"]) {
            null -> emptyList<Any?>()
            is List<*> -> v
            else -> return Resolution.Fallback("terrain_tiles must be a JSON array")
        }
        val rawSprites = when (val v = root["sprites"]) {
            null -> emptyList<Any?>()
            is List<*> -> v
            else -> return Resolution.Fallback("sprites must be a JSON array")
        }
        if (rawHudSheets.isEmpty() && rawTerrainTiles.isEmpty() && rawSprites.isEmpty()) {
            return Resolution.Fallback("HD pack declares no HUD sheets, terrain tiles, or sprites")
        }

        val seenIds = HashSet<String>()
        val hudSheets = ArrayList<HudSheet>(rawHudSheets.size)
        val terrainTiles = ArrayList<TerrainTile>(rawTerrainTiles.size)
        val sprites = ArrayList<SpriteSheet>(rawSprites.size)
        var sharedBytes = 0L
        // Same groups as HdTile_GroupOfScene in hd_tile_layer.c: the dark world and all other tiles.
        var lightBytes = 0L
        var darkBytes = 0L
        fun decodedBytes() = sharedBytes + maxOf(lightBytes, darkBytes)

        for ((idx, item) in rawHudSheets.withIndex()) {
            val obj = item as? Map<*, *>
                ?: return Resolution.Fallback("hud_sheets[$idx] must be a JSON object")
            val id = obj.nonBlankString("id")
                ?: return Resolution.Fallback("hud_sheets[$idx] missing id")
            if (!seenIds.add(id)) {
                return Resolution.Fallback("Duplicate asset id '$id'")
            }
            val file = obj.nonBlankString("file")
                ?: return Resolution.Fallback("hud_sheets[$idx] ($id) missing file")
            if (!isSafeRelativePath(file)) {
                return Resolution.Fallback("Unsafe relative path '$file' for '$id'")
            }
            val sceneGroup = obj.nonBlankString("scene_group")
                ?: return Resolution.Fallback("hud_sheets[$idx] ($id) missing scene_group")
            val cellW = obj.intField("cell_width")
                ?: return Resolution.Fallback("hud_sheets[$idx] ($id) missing cell_width")
            val cellH = obj.intField("cell_height")
                ?: return Resolution.Fallback("hud_sheets[$idx] ($id) missing cell_height")
            val cols = obj.intField("columns")
                ?: return Resolution.Fallback("hud_sheets[$idx] ($id) missing columns")
            val rows = obj.intField("rows")
                ?: return Resolution.Fallback("hud_sheets[$idx] ($id) missing rows")
            val alphaCutout = obj["alpha_cutout"] as? Boolean
                ?: return Resolution.Fallback("hud_sheets[$idx] ($id) missing alpha_cutout")

            if (cellW <= 0 || cellH <= 0 || cellW % subtileSize != 0 || cellH % subtileSize != 0) {
                return Resolution.Fallback("Invalid cell size ${cellW}x$cellH for '$id'")
            }
            if (cols <= 0 || rows <= 0) {
                return Resolution.Fallback("Invalid grid ${cols}x$rows for '$id'")
            }

            val png = readPngInfo(source, file)
                ?: return Resolution.Fallback("Missing or invalid RGBA PNG '$file' for '$id'")
            val expectedW = cols * cellW
            val expectedH = rows * cellH
            if (png.width != expectedW || png.height != expectedH) {
                return Resolution.Fallback(
                    "HUD sheet '$id' dimensions ${png.width}x${png.height} != expected ${expectedW}x$expectedH",
                )
            }
            if (png.width > maxAtlasDim || png.height > maxAtlasDim) {
                return Resolution.Fallback(
                    "HUD sheet '$id' dimensions ${png.width}x${png.height} exceed max_atlas_dimension $maxAtlasDim",
                )
            }

            sharedBytes += png.width.toLong() * png.height.toLong() * 4L
            if (decodedBytes() > maxDecodedBytes) {
                return Resolution.Fallback(
                    "Decoded pack bytes ${decodedBytes()} exceed max_total_decoded_bytes $maxDecodedBytes",
                )
            }

            hudSheets += HudSheet(
                id = id,
                file = file,
                sceneGroup = sceneGroup,
                cellWidth = cellW,
                cellHeight = cellH,
                columns = cols,
                rows = rows,
                width = png.width,
                height = png.height,
                alphaCutout = alphaCutout,
            )
        }

        for ((idx, item) in rawTerrainTiles.withIndex()) {
            val obj = item as? Map<*, *>
                ?: return Resolution.Fallback("terrain_tiles[$idx] must be a JSON object")
            val id = obj.nonBlankString("id")
                ?: return Resolution.Fallback("terrain_tiles[$idx] missing id")
            if (!seenIds.add(id)) {
                return Resolution.Fallback("Duplicate asset id '$id'")
            }
            val file = obj.nonBlankString("file")
                ?: return Resolution.Fallback("terrain_tiles[$idx] ($id) missing file")
            if (!isSafeRelativePath(file)) {
                return Resolution.Fallback("Unsafe relative path '$file' for '$id'")
            }
            val sceneGroup = obj.nonBlankString("scene_group")
                ?: return Resolution.Fallback("terrain_tiles[$idx] ($id) missing scene_group")
            val rawMap16 = obj["map16_ids"] as? List<*>
                ?: return Resolution.Fallback("terrain_tiles[$idx] ($id) missing map16_ids")
            val map16Ids = ArrayList<Int>(rawMap16.size)
            for (v in rawMap16) {
                val n = (v as? Number)?.takeIf { it is Long }?.toInt()
                    ?: return Resolution.Fallback("terrain_tiles[$idx] ($id) invalid map16_ids entry")
                if (n < 0) return Resolution.Fallback("terrain_tiles[$idx] ($id) negative map16_id")
                map16Ids += n
            }
            val rawMap8 = obj["map8_words"] as? List<*>
                ?: return Resolution.Fallback("terrain_tiles[$idx] ($id) missing map8_words")
            if (rawMap8.size != 4) {
                return Resolution.Fallback("terrain_tiles[$idx] ($id) map8_words must have 4 entries")
            }
            val map8Words = rawMap8.map {
                (it as? String)?.takeIf { s -> s.isNotBlank() }
                    ?: return Resolution.Fallback("terrain_tiles[$idx] ($id) invalid map8_words entry")
            }
            val repeatable = obj["repeatable"] as? Boolean
                ?: return Resolution.Fallback("terrain_tiles[$idx] ($id) missing repeatable")
            val alphaCutout = obj["alpha_cutout"] as? Boolean
                ?: return Resolution.Fallback("terrain_tiles[$idx] ($id) missing alpha_cutout")

            val animKind = when (val v = obj["anim_kind"]) {
                null -> "none"
                is String -> {
                    if (v !in VALID_ANIM_KINDS) {
                        return Resolution.Fallback("terrain_tiles[$idx] ($id) invalid anim_kind '$v'")
                    }
                    v
                }
                else -> return Resolution.Fallback("terrain_tiles[$idx] ($id) anim_kind must be a string")
            }
            val animPeriod = when (val v = obj["anim_period"]) {
                null -> 0
                is Long -> {
                    if (v !in 1L..MAX_ANIM_PERIOD.toLong()) {
                        return Resolution.Fallback("terrain_tiles[$idx] ($id) anim_period $v out of range")
                    }
                    v.toInt()
                }
                else -> return Resolution.Fallback("terrain_tiles[$idx] ($id) anim_period must be an integer")
            }
            val frameFiles: List<String> = when (val v = obj["frames"]) {
                null -> listOf(file)
                is List<*> -> {
                    if (v.isEmpty() || v.size > MAX_ANIM_FRAMES) {
                        return Resolution.Fallback(
                            "terrain_tiles[$idx] ($id) frames must contain 1..$MAX_ANIM_FRAMES entries",
                        )
                    }
                    v.mapIndexed { fIdx, entry ->
                        val rel = (entry as? String)?.takeIf { it.isNotBlank() }
                            ?: return Resolution.Fallback("terrain_tiles[$idx] ($id) invalid frames[$fIdx]")
                        if (!isSafeRelativePath(rel)) {
                            return Resolution.Fallback("Unsafe relative path '$rel' in frames[$fIdx] for '$id'")
                        }
                        rel
                    }
                }
                else -> return Resolution.Fallback("terrain_tiles[$idx] ($id) frames must be a JSON array")
            }

            var firstPng: PngInfo? = null
            for (frameFile in frameFiles) {
                val png = readPngInfo(source, frameFile)
                    ?: return Resolution.Fallback("Missing or invalid RGBA PNG '$frameFile' for '$id'")
                if (png.width != tileSize || png.height != tileSize) {
                    return Resolution.Fallback(
                        "Terrain tile '$id' dimensions ${png.width}x${png.height} != expected ${tileSize}x$tileSize ($frameFile)",
                    )
                }
                if (png.width > maxAtlasDim || png.height > maxAtlasDim) {
                    return Resolution.Fallback(
                        "Terrain tile '$id' dimensions ${png.width}x${png.height} exceed max_atlas_dimension $maxAtlasDim ($frameFile)",
                    )
                }
                if (firstPng == null) firstPng = png
                val bytes = png.width.toLong() * png.height.toLong() * 4L
                if (sceneGroup == DARK_SCENE_GROUP) darkBytes += bytes else lightBytes += bytes
                if (decodedBytes() > maxDecodedBytes) {
                    return Resolution.Fallback(
                        "Decoded pack bytes ${decodedBytes()} exceed max_total_decoded_bytes $maxDecodedBytes",
                    )
                }
            }
            val primaryPng = firstPng!!

            terrainTiles += TerrainTile(
                id = id,
                file = file,
                sceneGroup = sceneGroup,
                map16Ids = map16Ids,
                map8Words = map8Words,
                width = primaryPng.width,
                height = primaryPng.height,
                repeatable = repeatable,
                alphaCutout = alphaCutout,
                animKind = animKind,
                animPeriod = animPeriod,
                frames = frameFiles,
            )
        }

        for ((idx, item) in rawSprites.withIndex()) {
            val obj = item as? Map<*, *>
                ?: return Resolution.Fallback("sprites[$idx] must be a JSON object")
            val id = obj.nonBlankString("id")
                ?: return Resolution.Fallback("sprites[$idx] missing id")
            if (!seenIds.add(id)) {
                return Resolution.Fallback("Duplicate asset id '$id'")
            }
            val path = obj.nonBlankString("path")
                ?: return Resolution.Fallback("sprites[$idx] ($id) missing path")
            if (!isSafeRelativePath(path)) {
                return Resolution.Fallback("Unsafe relative path '$path' for '$id'")
            }
            val cols = obj.intField("cols")
                ?: return Resolution.Fallback("sprites[$idx] ($id) missing cols")
            val rows = obj.intField("rows")
                ?: return Resolution.Fallback("sprites[$idx] ($id) missing rows")
            val rawCellSize = obj["cell_size"] as? List<*>
                ?: return Resolution.Fallback("sprites[$idx] ($id) missing cell_size")
            if (rawCellSize.size != 2) {
                return Resolution.Fallback("sprites[$idx] ($id) cell_size must have 2 elements")
            }
            val cellW = (rawCellSize[0] as? Long)?.toInt()
                ?: return Resolution.Fallback("sprites[$idx] ($id) invalid cell_size width")
            val cellH = (rawCellSize[1] as? Long)?.toInt()
                ?: return Resolution.Fallback("sprites[$idx] ($id) invalid cell_size height")
            val alphaCutout = obj["alpha_cutout"] as? Boolean
                ?: return Resolution.Fallback("sprites[$idx] ($id) missing alpha_cutout")

            if (cols <= 0 || rows <= 0) {
                return Resolution.Fallback("Invalid grid ${cols}x$rows for '$id'")
            }
            if (cellW <= 0 || cellH <= 0 || cellW % subtileSize != 0 || cellH % subtileSize != 0) {
                return Resolution.Fallback("Invalid cell size ${cellW}x$cellH for '$id'")
            }
            val png = readPngInfo(source, path)
                ?: return Resolution.Fallback("Missing or invalid RGBA PNG '$path' for '$id'")
            val expectedW = cols * cellW
            val expectedH = rows * cellH
            if (png.width != expectedW || png.height != expectedH) {
                return Resolution.Fallback(
                    "Sprite sheet '$id' dimensions ${png.width}x${png.height} != expected ${expectedW}x$expectedH",
                )
            }
            if (png.width > maxAtlasDim || png.height > maxAtlasDim) {
                return Resolution.Fallback(
                    "Sprite sheet '$id' dimensions ${png.width}x${png.height} exceed max_atlas_dimension $maxAtlasDim",
                )
            }
            sharedBytes += png.width.toLong() * png.height.toLong() * 4L
            if (decodedBytes() > maxDecodedBytes) {
                return Resolution.Fallback(
                    "Decoded pack bytes ${decodedBytes()} exceed max_total_decoded_bytes $maxDecodedBytes",
                )
            }
            sprites += SpriteSheet(
                id = id,
                path = path,
                cols = cols,
                rows = rows,
                cellWidth = cellW,
                cellHeight = cellH,
                width = png.width,
                height = png.height,
                alphaCutout = alphaCutout,
            )
        }

        val roomShapes = when (val v = root["room_shapes"]) {
            null -> null
            is Map<*, *> -> {
                val file = v.nonBlankString("file")
                    ?: return Resolution.Fallback("room_shapes missing file")
                val keysFile = v.nonBlankString("keys")
                    ?: return Resolution.Fallback("room_shapes missing keys")
                if (!isSafeRelativePath(file) || !isSafeRelativePath(keysFile)) {
                    return Resolution.Fallback("Unsafe relative path in room_shapes")
                }
                val keys = source.open(keysFile)?.use { readBounded(it, 16 + MAX_ROOM_SHAPES * 8) }
                    ?: return Resolution.Fallback("Missing room_shapes keys '$keysFile'")
                val (count, columns) = parseRoomShapeKeys(keys)
                    ?: return Resolution.Fallback("Invalid room_shapes keys '$keysFile'")
                val png = readPngInfo(source, file)
                    ?: return Resolution.Fallback("Missing or invalid RGBA PNG '$file' for room_shapes")
                val expectedW = columns * ROOM_SHAPE_SIZE
                val expectedH = (count + columns - 1) / columns * ROOM_SHAPE_SIZE
                if (png.width != expectedW || png.height != expectedH) {
                    return Resolution.Fallback(
                        "room_shapes dimensions ${png.width}x${png.height} != expected ${expectedW}x$expectedH",
                    )
                }
                if (png.width > maxAtlasDim || png.height > maxAtlasDim) {
                    return Resolution.Fallback("room_shapes exceed max_atlas_dimension $maxAtlasDim")
                }
                val bytes = maxOf(lightBytes, darkBytes) + png.width.toLong() * png.height.toLong() * 4L
                if (bytes > maxDecodedBytes) {
                    return Resolution.Fallback(
                        "Tile group with room_shapes takes $bytes bytes, more than max_total_decoded_bytes $maxDecodedBytes",
                    )
                }
                RoomShapes(file, keysFile, count, png.width, png.height)
            }
            else -> return Resolution.Fallback("room_shapes must be a JSON object")
        }

        return Resolution.Ready(
            Pack(
                packId = packId,
                name = name,
                scale = scale,
                tileSize = tileSize,
                subtileSize = subtileSize,
                maxAtlasDimension = maxAtlasDim,
                maxTotalDecodedBytes = maxDecodedBytes,
                totalDecodedBytes = decodedBytes(),
                hudSheets = hudSheets,
                terrainTiles = terrainTiles,
                sprites = sprites,
                roomShapes = roomShapes,
            ),
        )
    }

    internal fun isSafeRelativePath(path: String): Boolean {
        if (path.isEmpty() || path.trim() != path) return false
        if (path.startsWith("/") || '\\' in path) return false
        return path.split('/').none { it.isEmpty() || it == "." || it == ".." }
    }

    internal fun parsePngHeader(header: ByteArray): PngInfo? {
        if (header.size < 29) return null
        val sig = byteArrayOf(0x89.toByte(), 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A)
        for (i in sig.indices) if (header[i] != sig[i]) return null
        val ihdrLen = beInt(header, 8)
        if (ihdrLen != 13) return null
        if (header[12] != 'I'.code.toByte() ||
            header[13] != 'H'.code.toByte() ||
            header[14] != 'D'.code.toByte() ||
            header[15] != 'R'.code.toByte()
        ) {
            return null
        }
        val width = beInt(header, 16)
        val height = beInt(header, 20)
        val bitDepth = header[24].toInt() and 0xFF
        val colorType = header[25].toInt() and 0xFF
        val compression = header[26].toInt() and 0xFF
        val filter = header[27].toInt() and 0xFF
        val interlace = header[28].toInt() and 0xFF
        if (width <= 0 || height <= 0) return null
        if (bitDepth != 8 || colorType != 6 || compression != 0 || filter != 0 || interlace != 0) return null
        return PngInfo(width, height, bitDepth, colorType)
    }

    /** Count and columns of a `.keys` file ("MPRS", version, count, columns, ascending 64-bit keys), or null. */
    internal fun parseRoomShapeKeys(data: ByteArray): Pair<Int, Int>? {
        if (data.size < 16 || String(data, 0, 4, StandardCharsets.ISO_8859_1) != "MPRS") return null
        val buf = ByteBuffer.wrap(data).order(ByteOrder.LITTLE_ENDIAN)
        val count = buf.getInt(8)
        val columns = buf.getInt(12)
        if (buf.getInt(4) != 1 || count !in 1..MAX_ROOM_SHAPES ||
            columns !in 1..HARD_MAX_ATLAS_DIMENSION / ROOM_SHAPE_SIZE || data.size != 16 + count * 8
        ) {
            return null
        }
        for (i in 1 until count) {
            if (buf.getLong(16 + i * 8).toULong() <= buf.getLong(8 + i * 8).toULong()) return null
        }
        return count to columns
    }

    private fun readPngInfo(source: AssetSource, relativePath: String): PngInfo? {
        val stream = source.open(relativePath) ?: return null
        val header = ByteArray(29)
        stream.use { input ->
            var offset = 0
            while (offset < header.size) {
                val n = input.read(header, offset, header.size - offset)
                if (n < 0) return null
                offset += n
            }
        }
        return parsePngHeader(header)
    }

    private fun readBounded(input: InputStream, maxBytes: Int): ByteArray {
        val out = ByteArrayOutputStream()
        val buf = ByteArray(8192)
        var total = 0
        while (true) {
            val n = input.read(buf)
            if (n < 0) break
            total += n
            if (total > maxBytes) return ByteArray(maxBytes + 1)
            out.write(buf, 0, n)
        }
        return out.toByteArray()
    }

    private fun beInt(b: ByteArray, offset: Int): Int =
        ((b[offset].toInt() and 0xFF) shl 24) or
            ((b[offset + 1].toInt() and 0xFF) shl 16) or
            ((b[offset + 2].toInt() and 0xFF) shl 8) or
            (b[offset + 3].toInt() and 0xFF)

    private fun Map<*, *>.nonBlankString(key: String): String? =
        (this[key] as? String)?.takeIf { it.isNotBlank() }

    private fun Map<*, *>.intField(key: String): Int? {
        val v = this[key] as? Long ?: return null
        if (v < Int.MIN_VALUE || v > Int.MAX_VALUE) return null
        return v.toInt()
    }

    private fun Map<*, *>.longField(key: String): Long? = this[key] as? Long

    /**
     * Minimal strict RFC 8259 JSON parser (no Android/org.json runtime dependency so JVM tests
     * and Android runtime behave identically).
     */
    private class JsonParser(private val src: String) {
        private var pos = 0

        fun parse(): Any? {
            skipWs()
            val value = parseValue()
            skipWs()
            if (pos != src.length) fail("unexpected trailing character at $pos")
            return value
        }

        private fun parseValue(): Any? {
            skipWs()
            if (pos >= src.length) fail("unexpected end of JSON")
            return when (src[pos]) {
                '{' -> parseObject()
                '[' -> parseArray()
                '"' -> parseString()
                't' -> expectLiteral("true", true)
                'f' -> expectLiteral("false", false)
                'n' -> expectLiteral("null", null)
                '-', in '0'..'9' -> parseNumber()
                else -> fail("unexpected character '${src[pos]}' at $pos")
            }
        }

        private fun parseObject(): Map<String, Any?> {
            pos++ // '{'
            skipWs()
            val map = LinkedHashMap<String, Any?>()
            if (peek('}')) {
                pos++
                return map
            }
            while (true) {
                skipWs()
                if (!peek('"')) fail("expected object key string at $pos")
                val key = parseString()
                skipWs()
                if (!peek(':')) fail("expected ':' at $pos")
                pos++
                map[key] = parseValue()
                skipWs()
                when {
                    peek(',') -> pos++
                    peek('}') -> {
                        pos++
                        return map
                    }
                    else -> fail("expected ',' or '}' at $pos")
                }
            }
        }

        private fun parseArray(): List<Any?> {
            pos++ // '['
            skipWs()
            val list = ArrayList<Any?>()
            if (peek(']')) {
                pos++
                return list
            }
            while (true) {
                list += parseValue()
                skipWs()
                when {
                    peek(',') -> pos++
                    peek(']') -> {
                        pos++
                        return list
                    }
                    else -> fail("expected ',' or ']' at $pos")
                }
            }
        }

        private fun parseString(): String {
            pos++ // '"'
            val sb = StringBuilder()
            while (pos < src.length) {
                val c = src[pos++]
                when {
                    c == '"' -> return sb.toString()
                    c == '\\' -> {
                        if (pos >= src.length) fail("unterminated escape sequence")
                        when (val e = src[pos++]) {
                            '"', '\\', '/' -> sb.append(e)
                            'b' -> sb.append('\b')
                            'f' -> sb.append('\u000C')
                            'n' -> sb.append('\n')
                            'r' -> sb.append('\r')
                            't' -> sb.append('\t')
                            'u' -> {
                                if (pos + 4 > src.length) fail("incomplete unicode escape")
                                val hex = src.substring(pos, pos + 4)
                                val code = hex.toIntOrNull(16) ?: fail("invalid unicode escape \\u$hex")
                                sb.append(code.toChar())
                                pos += 4
                            }
                            else -> fail("invalid escape \\$e")
                        }
                    }
                    c.code < 0x20 -> fail("unescaped control character in string")
                    else -> sb.append(c)
                }
            }
            fail("unterminated string")
        }

        private fun parseNumber(): Number {
            val start = pos
            if (peek('-')) pos++
            if (pos >= src.length) fail("incomplete number")
            if (src[pos] == '0') {
                pos++
            } else if (src[pos] in '1'..'9') {
                while (pos < src.length && src[pos] in '0'..'9') pos++
            } else {
                fail("invalid number at $start")
            }
            var isFloat = false
            if (peek('.')) {
                isFloat = true
                pos++
                if (pos >= src.length || src[pos] !in '0'..'9') fail("invalid fraction at $pos")
                while (pos < src.length && src[pos] in '0'..'9') pos++
            }
            if (peek('e') || peek('E')) {
                isFloat = true
                pos++
                if (peek('+') || peek('-')) pos++
                if (pos >= src.length || src[pos] !in '0'..'9') fail("invalid exponent at $pos")
                while (pos < src.length && src[pos] in '0'..'9') pos++
            }
            val token = src.substring(start, pos)
            return if (isFloat) {
                token.toDoubleOrNull() ?: fail("invalid float '$token'")
            } else {
                token.toLongOrNull() ?: fail("invalid integer '$token'")
            }
        }

        private fun <T> expectLiteral(literal: String, value: T): T {
            if (!src.startsWith(literal, pos)) fail("expected '$literal' at $pos")
            pos += literal.length
            return value
        }

        private fun peek(ch: Char): Boolean = pos < src.length && src[pos] == ch

        private fun skipWs() {
            while (pos < src.length && src[pos] in " \t\r\n") pos++
        }

        private fun fail(msg: String): Nothing = throw IllegalArgumentException(msg)
    }
}
