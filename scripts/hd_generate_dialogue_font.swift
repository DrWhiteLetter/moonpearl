#!/usr/bin/env swift
// Deterministic 8x HD Dialogue Font Atlas generator for Moon Pearl.
// Outputs a 1024x1024 RGBA PNG (16x8 grid, 64x128 px per glyph cell) with pure-white
// anti-aliased foreground coverage so the OpenGL ES shader can colorize and shadow
// every glyph crisply at native output resolution.
//
// Cell layout:
//   0..111  = kTextAlphabet_DE (ASCII, numbers, punctuation, German umlauts Ä Ö Ü ä ö ü ß,
//             EU accents è é ê à ù ç, dialogue cursor >, hearts, buttons, arrows)
//   112..116 = US-only overrides (Up, Down, Left, Right, <)

import CoreGraphics
import CoreText
import Foundation
import ImageIO
import UniformTypeIdentifiers

let cols = 16
let rows = 8
let cellW = 64
let cellH = 128
let atlasW = cols * cellW
let atlasH = rows * cellH

var outPath = "moonpearl/app/src/main/assets/hd-hud/dialogue_font_hd.png"
if let idx = CommandLine.arguments.firstIndex(of: "--out"), idx + 1 < CommandLine.arguments.count {
    outPath = CommandLine.arguments[idx + 1]
}

// Exact kTextAlphabet_DE mapping (0..111) + US overrides (112..116)
let glyphs: [Int: String] = [
    // 0..25: A-Z
    0: "A", 1: "B", 2: "C", 3: "D", 4: "E", 5: "F", 6: "G", 7: "H",
    8: "I", 9: "J", 10: "K", 11: "L", 12: "M", 13: "N", 14: "O", 15: "P",
    16: "Q", 17: "R", 18: "S", 19: "T", 20: "U", 21: "V", 22: "W", 23: "X",
    24: "Y", 25: "Z",
    // 26..51: a-z
    26: "a", 27: "b", 28: "c", 29: "d", 30: "e", 31: "f", 32: "g", 33: "h",
    34: "i", 35: "j", 36: "k", 37: "l", 38: "m", 39: "n", 40: "o", 41: "p",
    42: "q", 43: "r", 44: "s", 45: "t", 46: "u", 47: "v", 48: "w", 49: "x",
    50: "y", 51: "z",
    // 52..61: 0-9
    52: "0", 53: "1", 54: "2", 55: "3", 56: "4", 57: "5", 58: "6", 59: "7",
    60: "8", 61: "9",
    // 62..70: punctuation & cursor
    62: "!", 63: "?", 64: "-", 65: ".", 66: ",", 67: "…", 68: "__CURSOR__", 69: "(", 70: ")",
    // 71..75: Hylian symbols & Link icon
    71: "__ANKH__", 72: "__WAVES__", 73: "__SNAKE__", 74: "__LINK_L__", 75: "__LINK_R__",
    // 76..81: quotes, DE arrows, apostrophe
    76: "\"", 77: "__UP_L__", 78: "__UP_R__", 79: "__LEFT_L__", 80: "__LEFT_R__", 81: "'",
    // 82..88: heart pieces
    82: "__HEART1_L__", 83: "__HEART1_R__", 84: "__HEART2_L__",
    85: "__HEART3_L__", 86: "__HEART3_R__", 87: "__HEART4_L__", 88: "__HEART4_R__",
    // 89..95: space, ö, buttons A B X Y, ü
    89: " ", 90: "ö",
    91: "__BTN_A__", 92: "__BTN_B__", 93: "__BTN_X__", 94: "__BTN_Y__",
    95: "ü",
    // 96..111: ß, :, DE arrows, EU accents, Ä Ö Ü ä
    96: "ß", 97: ":",
    98: "__DOWN_L__", 99: "__DOWN_R__", 100: "__RIGHT_L__", 101: "__RIGHT_R__",
    102: "è", 103: "é", 104: "ê", 105: "à", 106: "ù", 107: "ç",
    108: "Ä", 109: "Ö", 110: "Ü", 111: "ä",
    // 112..116: US overrides
    112: "__US_UP__", 113: "__US_DOWN__", 114: "__US_LEFT__", 115: "__US_RIGHT__", 116: "<",
]

let colorSpace = CGColorSpaceCreateDeviceRGB()
guard let ctx = CGContext(
    data: nil,
    width: atlasW,
    height: atlasH,
    bitsPerComponent: 8,
    bytesPerRow: atlasW * 4,
    space: colorSpace,
    bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue
) else {
    fputs("Failed to create CGContext\n", stderr)
    exit(1)
}

ctx.clear(CGRect(x: 0, y: 0, width: atlasW, height: atlasH))
ctx.setAllowsAntialiasing(true)
ctx.setShouldAntialias(true)
ctx.setAllowsFontSmoothing(false)
ctx.setShouldSmoothFonts(false)
ctx.setAllowsFontSubpixelPositioning(true)

// Load a crisp, legible, slightly condensed bold sans-serif font ideal for ALTTP dialogue.
func makeFont(size: CGFloat) -> CTFont {
    let candidates = [
        "AvenirNextCondensed-DemiBold",
        "TrebuchetMS-Bold",
        "AvenirNext-DemiBold",
        "HelveticaNeue-Bold",
    ]
    for name in candidates {
        let f = CTFontCreateWithName(name as CFString, size, nil)
        let actual = CTFontCopyPostScriptName(f) as String
        if actual == name {
            return f
        }
    }
    return CTFontCreateWithName("Helvetica-Bold" as CFString, size, nil)
}

let mainFont = makeFont(size: 74.0)
let buttonFont = makeFont(size: 46.0)
let whiteColor = CGColor(colorSpace: colorSpace, components: [1.0, 1.0, 1.0, 1.0])!

// Helper: cell origin in CoreGraphics coordinates (origin at bottom-left, while atlas row 0 is top).
func cellRect(index: Int) -> CGRect {
    let c = index % cols
    let r = index / cols
    let x = CGFloat(c * cellW)
    let y = CGFloat(atlasH - (r + 1) * cellH)
    return CGRect(x: x, y: y, width: CGFloat(cellW), height: CGFloat(cellH))
}

func drawTextGlyph(_ str: String, in rect: CGRect, font: CTFont, baselineOffset: CGFloat = 34.0) {
    if str == " " { return }
    let attrs: [NSAttributedString.Key: Any] = [
        NSAttributedString.Key(kCTFontAttributeName as String): font,
        NSAttributedString.Key(kCTForegroundColorAttributeName as String): whiteColor,
    ]
    let attrStr = CFAttributedStringCreate(nil, str as CFString, attrs as CFDictionary)!
    let line = CTLineCreateWithAttributedString(attrStr)
    let bounds = CTLineGetBoundsWithOptions(line, [.useGlyphPathBounds])

    // Keep glyph safely inside [4..60] horizontally and [8..120] vertically.
    let maxW = rect.width - 6.0
    var scaleX: CGFloat = 1.0
    if bounds.width > maxW && bounds.width > 0.1 {
        scaleX = maxW / bounds.width
    }

    let drawW = bounds.width * scaleX
    let x = rect.minX + (rect.width - drawW) * 0.5 - bounds.origin.x * scaleX
    let y = rect.minY + baselineOffset

    ctx.saveGState()
    ctx.clip(to: rect.insetBy(dx: 1.0, dy: 1.0))
    ctx.translateBy(x: x, y: y)
    if scaleX != 1.0 {
        ctx.scaleBy(x: scaleX, y: 1.0)
    }
    ctx.textPosition = .zero
    CTLineDraw(line, ctx)
    ctx.restoreGState()
}

func drawButtonBadge(_ label: String, in rect: CGRect) {
    ctx.saveGState()
    let cx = rect.midX
    let cy = rect.minY + 60.0
    let r: CGFloat = 25.0
    ctx.setStrokeColor(whiteColor)
    ctx.setLineWidth(5.0)
    ctx.addEllipse(in: CGRect(x: cx - r, y: cy - r, width: r * 2, height: r * 2))
    ctx.strokePath()
    ctx.restoreGState()
    drawTextGlyph(label, in: rect, font: buttonFont, baselineOffset: 44.0)
}

func drawTriangleCursor(in rect: CGRect) {
    ctx.saveGState()
    ctx.setFillColor(whiteColor)
    let cx = rect.midX
    let cy = rect.minY + 58.0
    ctx.beginPath()
    ctx.move(to: CGPoint(x: cx - 16, y: cy + 20))
    ctx.addLine(to: CGPoint(x: cx + 18, y: cy))
    ctx.addLine(to: CGPoint(x: cx - 16, y: cy - 20))
    ctx.closePath()
    ctx.fillPath()
    ctx.restoreGState()
}

func drawArrow(dir: String, in rect: CGRect) {
    ctx.saveGState()
    ctx.setFillColor(whiteColor)
    ctx.setStrokeColor(whiteColor)
    ctx.setLineWidth(7.0)
    ctx.setLineCap(.round)
    ctx.setLineJoin(.round)
    let cx = rect.midX
    let cy = rect.minY + 58.0
    switch dir {
    case "up":
        ctx.move(to: CGPoint(x: cx, y: cy - 20))
        ctx.addLine(to: CGPoint(x: cx, y: cy + 18))
        ctx.strokePath()
        ctx.beginPath()
        ctx.move(to: CGPoint(x: cx, y: cy + 24))
        ctx.addLine(to: CGPoint(x: cx - 15, y: cy + 6))
        ctx.addLine(to: CGPoint(x: cx + 15, y: cy + 6))
        ctx.closePath()
        ctx.fillPath()
    case "down":
        ctx.move(to: CGPoint(x: cx, y: cy + 20))
        ctx.addLine(to: CGPoint(x: cx, y: cy - 18))
        ctx.strokePath()
        ctx.beginPath()
        ctx.move(to: CGPoint(x: cx, y: cy - 24))
        ctx.addLine(to: CGPoint(x: cx - 15, y: cy - 6))
        ctx.addLine(to: CGPoint(x: cx + 15, y: cy - 6))
        ctx.closePath()
        ctx.fillPath()
    case "left":
        ctx.move(to: CGPoint(x: cx + 18, y: cy))
        ctx.addLine(to: CGPoint(x: cx - 12, y: cy))
        ctx.strokePath()
        ctx.beginPath()
        ctx.move(to: CGPoint(x: cx - 20, y: cy))
        ctx.addLine(to: CGPoint(x: cx - 2, y: cy + 15))
        ctx.addLine(to: CGPoint(x: cx - 2, y: cy - 15))
        ctx.closePath()
        ctx.fillPath()
    case "right":
        ctx.move(to: CGPoint(x: cx - 18, y: cy))
        ctx.addLine(to: CGPoint(x: cx + 12, y: cy))
        ctx.strokePath()
        ctx.beginPath()
        ctx.move(to: CGPoint(x: cx + 20, y: cy))
        ctx.addLine(to: CGPoint(x: cx + 2, y: cy + 15))
        ctx.addLine(to: CGPoint(x: cx + 2, y: cy - 15))
        ctx.closePath()
        ctx.fillPath()
    default:
        break
    }
    ctx.restoreGState()
}

func drawHeart(filled: Bool, leftHalf: Bool, in rect: CGRect) {
    ctx.saveGState()
    let cy = rect.minY + 58.0
    let joinX = leftHalf ? rect.maxX - 4.0 : rect.minX + 4.0
    ctx.clip(to: rect.insetBy(dx: 2.0, dy: 8.0))
    let path = CGMutablePath()
    path.move(to: CGPoint(x: joinX, y: cy - 22))
    path.addCurve(to: CGPoint(x: joinX - 28, y: cy + 8),
                  control1: CGPoint(x: joinX - 18, y: cy - 12),
                  control2: CGPoint(x: joinX - 28, y: cy - 4))
    path.addArc(center: CGPoint(x: joinX - 14, y: cy + 10), radius: 14,
                startAngle: .pi, endAngle: 0, clockwise: true)
    path.addArc(center: CGPoint(x: joinX + 14, y: cy + 10), radius: 14,
                startAngle: .pi, endAngle: 0, clockwise: true)
    path.addCurve(to: CGPoint(x: joinX, y: cy - 22),
                  control1: CGPoint(x: joinX + 28, y: cy - 4),
                  control2: CGPoint(x: joinX + 18, y: cy - 12))
    path.closeSubpath()
    ctx.addPath(path)
    if filled {
        ctx.setFillColor(whiteColor)
        ctx.fillPath()
    } else {
        ctx.setStrokeColor(whiteColor)
        ctx.setLineWidth(5.0)
        ctx.strokePath()
    }
    ctx.restoreGState()
}

func drawSpecialGlyph(_ token: String, in rect: CGRect) {
    switch token {
    case "__CURSOR__": drawTriangleCursor(in: rect)
    case "__BTN_A__": drawButtonBadge("A", in: rect)
    case "__BTN_B__": drawButtonBadge("B", in: rect)
    case "__BTN_X__": drawButtonBadge("X", in: rect)
    case "__BTN_Y__": drawButtonBadge("Y", in: rect)
    case "__US_UP__", "__UP_L__": drawArrow(dir: "up", in: rect)
    case "__US_DOWN__", "__DOWN_L__": drawArrow(dir: "down", in: rect)
    case "__US_LEFT__", "__LEFT_L__": drawArrow(dir: "left", in: rect)
    case "__US_RIGHT__", "__RIGHT_L__": drawArrow(dir: "right", in: rect)
    case "__UP_R__", "__DOWN_R__", "__LEFT_R__", "__RIGHT_R__":
        // Second cell of 2-tile EU directional arrows stays subtle/empty so single crisp arrow shows.
        break
    case "__HEART1_L__": drawHeart(filled: false, leftHalf: true, in: rect)
    case "__HEART1_R__": drawHeart(filled: false, leftHalf: false, in: rect)
    case "__HEART2_L__", "__HEART3_L__", "__HEART4_L__": drawHeart(filled: true, leftHalf: true, in: rect)
    case "__HEART3_R__", "__HEART4_R__": drawHeart(filled: true, leftHalf: false, in: rect)
    case "__ANKH__": drawTextGlyph("☥", in: rect, font: mainFont)
    case "__WAVES__": drawTextGlyph("≈", in: rect, font: mainFont)
    case "__SNAKE__": drawTextGlyph("§", in: rect, font: mainFont)
    case "__LINK_L__": drawTextGlyph("♦", in: rect, font: mainFont)
    case "__LINK_R__": break
    default:
        drawTextGlyph(token, in: rect, font: mainFont)
    }
}

for (idx, token) in glyphs {
    let rect = cellRect(index: idx)
    if token.hasPrefix("__") {
        drawSpecialGlyph(token, in: rect)
    } else {
        drawTextGlyph(token, in: rect, font: mainFont)
    }
}

guard let image = ctx.makeImage() else {
    fputs("Failed to make CGImage\n", stderr)
    exit(1)
}

let outURL = URL(fileURLWithPath: outPath)
try FileManager.default.createDirectory(at: outURL.deletingLastPathComponent(), withIntermediateDirectories: true)
guard let dest = CGImageDestinationCreateWithURL(outURL as CFURL, UTType.png.identifier as CFString, 1, nil) else {
    fputs("Failed to create PNG destination at \(outPath)\n", stderr)
    exit(1)
}
CGImageDestinationAddImage(dest, image, nil)
if !CGImageDestinationFinalize(dest) {
    fputs("Failed to finalize PNG at \(outPath)\n", stderr)
    exit(1)
}
print("Generated HD dialogue font atlas: \(outPath) (\(atlasW)x\(atlasH))")
