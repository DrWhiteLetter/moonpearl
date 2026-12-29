#!/usr/bin/env swift
// Deterministic 4x/8x HD HUD Status Icons Atlas generator for Moon Pearl.
// Outputs a 512x512 RGBA PNG (8x8 grid of 64x64 cells) used by hd_hud_icons.c.
//
// Atlas layout (cell = row * 8 + col, each cell 64x64 px):
//   Row 0 (0..7):  0=FullHeart, 1=HalfHeart, 2=EmptyHeart, 3=Rupee, 4=Bomb, 5=Arrow, 6=SilverArrow, 7=SmallKey
//   Row 1 (8..15): Crisp outlined HUD digits '0'..'7'
//   Row 2 (16..23): 16='8', 17='9', 18=MagicCap, 19=MagicBody, 20=MagicBot, 21=MagicFill, 22=MagicHalfCap, 23=Unused
//   Row 3 (24..31): 24..27 (256x64)=LIFE banner, 28=MapLink, 29=MapBossSkull, 30=MapBeacon, 31=MapTarget
//   Row 4..5:
//     (0..1, 4..5) = 128x128 Gold-beveled Equipped Item Box Frame
//     34=GreenTunic, 35=BlueTunic, 36=RedTunic, 37=FighterSword, 38=TemperedSword, 39=GoldenSword
//     42=FighterShield, 43=RedShield, 44=Shovel, 45=FairyBottle, 46=BeeBottle, 47=Crystal
//   Row 6: 48=DungeonMap, 49=Compass, 50=BigKey, 51=OpenedBigChest (item menu)

import CoreGraphics
import CoreText
import Foundation
import ImageIO
import UniformTypeIdentifiers

let cols = 8
let rows = 8
let cellSize = 64
let atlasW = cols * cellSize
let atlasH = rows * cellSize

var outPath = "moonpearl/app/src/main/assets/hd-hud/hud_status_hd.png"
if let idx = CommandLine.arguments.firstIndex(of: "--out"), idx + 1 < CommandLine.arguments.count {
    outPath = CommandLine.arguments[idx + 1]
}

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

ctx.setAllowsAntialiasing(true)
ctx.setShouldAntialias(true)
ctx.interpolationQuality = .high
ctx.clear(CGRect(x: 0, y: 0, width: atlasW, height: atlasH))

// Helper: flip into top-down coordinates for a cell (col, row) of size (wCells, hCells)
func inCell(col: Int, row: Int, wCells: Int = 1, hCells: Int = 1, _ draw: (CGContext, CGFloat, CGFloat) -> Void) {
    let w = CGFloat(wCells * cellSize)
    let h = CGFloat(hCells * cellSize)
    let x = CGFloat(col * cellSize)
    // CoreGraphics origin is bottom-left; convert top-down row to CG y
    let yTop = CGFloat(atlasH - row * cellSize)
    ctx.saveGState()
    ctx.translateBy(x: x, y: yTop)
    ctx.scaleBy(x: 1.0, y: -1.0)
    ctx.clip(to: CGRect(x: 0, y: 0, width: w, height: h))
    draw(ctx, w, h)
    ctx.restoreGState()
}

func rgba(_ r: CGFloat, _ g: CGFloat, _ b: CGFloat, _ a: CGFloat = 1.0) -> CGColor {
    CGColor(colorSpace: colorSpace, components: [r, g, b, a])!
}

func drawLinearGradient(_ c: CGContext, path: CGPath, colors: [CGColor], start: CGPoint, end: CGPoint) {
    c.saveGState()
    c.addPath(path)
    c.clip()
    if let grad = CGGradient(colorsSpace: colorSpace, colors: colors as CFArray, locations: nil) {
        c.drawLinearGradient(grad, start: start, end: end, options: [.drawsBeforeStartLocation, .drawsAfterEndLocation])
    }
    c.restoreGState()
}

func heartPath(cx: CGFloat, cy: CGFloat, scale: CGFloat) -> CGPath {
    let p = CGMutablePath()
    let s = scale
    p.move(to: CGPoint(x: cx, y: cy + 20 * s))
    p.addCurve(
        to: CGPoint(x: cx - 23 * s, y: cy - 6 * s),
        control1: CGPoint(x: cx - 14 * s, y: cy + 12 * s),
        control2: CGPoint(x: cx - 23 * s, y: cy + 5 * s)
    )
    p.addCurve(
        to: CGPoint(x: cx - 11 * s, y: cy - 20 * s),
        control1: CGPoint(x: cx - 23 * s, y: cy - 16 * s),
        control2: CGPoint(x: cx - 17 * s, y: cy - 20 * s)
    )
    p.addCurve(
        to: CGPoint(x: cx, y: cy - 11 * s),
        control1: CGPoint(x: cx - 5 * s, y: cy - 20 * s),
        control2: CGPoint(x: cx - 1 * s, y: cy - 15 * s)
    )
    p.addCurve(
        to: CGPoint(x: cx + 11 * s, y: cy - 20 * s),
        control1: CGPoint(x: cx + 1 * s, y: cy - 15 * s),
        control2: CGPoint(x: cx + 5 * s, y: cy - 20 * s)
    )
    p.addCurve(
        to: CGPoint(x: cx + 23 * s, y: cy - 6 * s),
        control1: CGPoint(x: cx + 17 * s, y: cy - 20 * s),
        control2: CGPoint(x: cx + 23 * s, y: cy - 16 * s)
    )
    p.addCurve(
        to: CGPoint(x: cx, y: cy + 20 * s),
        control1: CGPoint(x: cx + 23 * s, y: cy + 5 * s),
        control2: CGPoint(x: cx + 14 * s, y: cy + 12 * s)
    )
    p.closeSubpath()
    return p
}

// --- 0, 1, 2: Full / Half / Empty Hearts ---
for mode in 0..<3 {
    inCell(col: mode, row: 0) { c, w, h in
        let hp = heartPath(cx: w * 0.5, cy: h * 0.52, scale: 1.05)

        // Outer dark outline
        c.saveGState()
        c.addPath(hp)
        c.setLineWidth(7.5)
        c.setLineJoin(.round)
        c.setStrokeColor(rgba(0.10, 0.03, 0.05, 0.96))
        c.strokePath()
        c.restoreGState()

        // Base empty container interior
        drawLinearGradient(
            c, path: hp,
            colors: [rgba(0.24, 0.14, 0.19, 0.92), rgba(0.12, 0.07, 0.11, 0.95)],
            start: CGPoint(x: 0, y: 10), end: CGPoint(x: 0, y: 56)
        )

        if mode == 0 || mode == 1 {
            c.saveGState()
            c.addPath(hp)
            c.clip()
            if mode == 1 {
                c.clip(to: CGRect(x: 0, y: 0, width: w * 0.5, height: h))
            }
            if let grad = CGGradient(
                colorsSpace: colorSpace,
                colors: [rgba(1.0, 0.36, 0.36), rgba(0.92, 0.09, 0.18), rgba(0.60, 0.02, 0.10)] as CFArray,
                locations: [0.0, 0.52, 1.0]
            ) {
                c.drawLinearGradient(grad, start: CGPoint(x: w * 0.35, y: 8), end: CGPoint(x: w * 0.65, y: 56), options: [.drawsBeforeStartLocation, .drawsAfterEndLocation])
            }
            // Glossy specular highlight on upper-left lobe
            c.setFillColor(rgba(1.0, 0.88, 0.88, 0.72))
            c.fillEllipse(in: CGRect(x: 15, y: 17, width: 11, height: 8))
            c.setFillColor(rgba(1.0, 1.0, 1.0, 0.85))
            c.fillEllipse(in: CGRect(x: 17, y: 18, width: 5, height: 4))
            c.restoreGState()
        }

        // Crisp warm gold/ivory inner rim
        c.saveGState()
        c.addPath(hp)
        c.setLineWidth(2.6)
        c.setLineJoin(.round)
        c.setStrokeColor(mode == 2 ? rgba(0.86, 0.76, 0.56, 0.92) : rgba(1.0, 0.90, 0.64, 0.95))
        c.strokePath()
        c.restoreGState()
    }
}

// --- 3: Green Rupee ---
inCell(col: 3, row: 0) { c, w, h in
    let outer = CGMutablePath()
    outer.move(to: CGPoint(x: 32, y: 6))
    outer.addLine(to: CGPoint(x: 49, y: 19))
    outer.addLine(to: CGPoint(x: 49, y: 45))
    outer.addLine(to: CGPoint(x: 32, y: 58))
    outer.addLine(to: CGPoint(x: 15, y: 45))
    outer.addLine(to: CGPoint(x: 15, y: 19))
    outer.closeSubpath()

    c.addPath(outer)
    c.setLineWidth(7.0)
    c.setLineJoin(.round)
    c.setStrokeColor(rgba(0.05, 0.14, 0.07, 0.96))
    c.strokePath()

    drawLinearGradient(
        c, path: outer,
        colors: [rgba(0.50, 0.98, 0.52), rgba(0.14, 0.76, 0.28), rgba(0.05, 0.44, 0.16)],
        start: CGPoint(x: 15, y: 8), end: CGPoint(x: 49, y: 56)
    )

    // Inner bright facet
    let inner = CGMutablePath()
    inner.move(to: CGPoint(x: 32, y: 14))
    inner.addLine(to: CGPoint(x: 41, y: 22))
    inner.addLine(to: CGPoint(x: 41, y: 42))
    inner.addLine(to: CGPoint(x: 32, y: 50))
    inner.addLine(to: CGPoint(x: 23, y: 42))
    inner.addLine(to: CGPoint(x: 23, y: 22))
    inner.closeSubpath()
    drawLinearGradient(
        c, path: inner,
        colors: [rgba(0.84, 1.0, 0.82, 0.92), rgba(0.24, 0.86, 0.36, 0.88)],
        start: CGPoint(x: 23, y: 14), end: CGPoint(x: 41, y: 50)
    )

    // Top-left facet shine
    let shine = CGMutablePath()
    shine.move(to: CGPoint(x: 32, y: 6))
    shine.addLine(to: CGPoint(x: 15, y: 19))
    shine.addLine(to: CGPoint(x: 23, y: 22))
    shine.addLine(to: CGPoint(x: 32, y: 14))
    shine.closeSubpath()
    c.addPath(shine)
    c.setFillColor(rgba(0.92, 1.0, 0.92, 0.55))
    c.fillPath()

    c.addPath(outer)
    c.setLineWidth(2.0)
    c.setStrokeColor(rgba(0.82, 1.0, 0.84, 0.85))
    c.strokePath()
}

// --- 4: Blue Bomb ---
inCell(col: 4, row: 0) { c, w, h in
    // Fuse curve
    let fuse = CGMutablePath()
    fuse.move(to: CGPoint(x: 33, y: 16))
    fuse.addQuadCurve(to: CGPoint(x: 46, y: 9), control: CGPoint(x: 38, y: 8))
    c.addPath(fuse)
    c.setLineWidth(6.5)
    c.setLineCap(.round)
    c.setStrokeColor(rgba(0.08, 0.08, 0.14, 0.95))
    c.strokePath()
    c.addPath(fuse)
    c.setLineWidth(3.0)
    c.setStrokeColor(rgba(0.92, 0.84, 0.64))
    c.strokePath()

    // Spark
    c.setFillColor(rgba(1.0, 0.72, 0.16))
    c.fillEllipse(in: CGRect(x: 42, y: 4, width: 10, height: 10))
    c.setFillColor(rgba(1.0, 0.98, 0.80))
    c.fillEllipse(in: CGRect(x: 44.5, y: 6.5, width: 5, height: 5))

    // Collar
    let collar = CGPath(roundedRect: CGRect(x: 24, y: 14, width: 16, height: 9), cornerWidth: 3, cornerHeight: 3, transform: nil)
    c.addPath(collar)
    c.setLineWidth(5.5)
    c.setStrokeColor(rgba(0.06, 0.08, 0.18, 0.96))
    c.strokePath()
    drawLinearGradient(c, path: collar, colors: [rgba(0.84, 0.88, 0.96), rgba(0.46, 0.52, 0.68)], start: CGPoint(x: 24, y: 14), end: CGPoint(x: 40, y: 23))

    // Bomb sphere
    let body = CGPath(ellipseIn: CGRect(x: 11, y: 19, width: 42, height: 40), transform: nil)
    c.addPath(body)
    c.setLineWidth(6.5)
    c.setStrokeColor(rgba(0.05, 0.08, 0.20, 0.96))
    c.strokePath()
    drawLinearGradient(
        c, path: body,
        colors: [rgba(0.42, 0.64, 1.0), rgba(0.18, 0.34, 0.78), rgba(0.08, 0.14, 0.42)],
        start: CGPoint(x: 16, y: 20), end: CGPoint(x: 46, y: 58)
    )
    // Specular highlight
    c.setFillColor(rgba(0.84, 0.94, 1.0, 0.72))
    c.fillEllipse(in: CGRect(x: 18, y: 25, width: 11, height: 8))
    c.setFillColor(rgba(1.0, 1.0, 1.0, 0.9))
    c.fillEllipse(in: CGRect(x: 20, y: 26, width: 5, height: 4))
}

// --- 5 & 6: Arrow & Silver Arrow ---
for silver in 0..<2 {
    inCell(col: 5 + silver, row: 0) { c, w, h in
        let shaft = CGMutablePath()
        shaft.move(to: CGPoint(x: 14, y: 50))
        shaft.addLine(to: CGPoint(x: 46, y: 18))

        // Dark outline for shaft + fletching + head
        c.saveGState()
        c.addPath(shaft)
        c.setLineWidth(10.0)
        c.setLineCap(.round)
        c.setStrokeColor(rgba(0.08, 0.06, 0.05, 0.96))
        c.strokePath()
        c.restoreGState()

        // Fletching
        let fletch = CGMutablePath()
        fletch.move(to: CGPoint(x: 11, y: 53))
        fletch.addLine(to: CGPoint(x: 13, y: 40))
        fletch.addLine(to: CGPoint(x: 22, y: 42))
        fletch.addLine(to: CGPoint(x: 24, y: 51))
        fletch.closeSubpath()
        c.addPath(fletch)
        c.setLineWidth(5.5)
        c.setLineJoin(.round)
        c.setStrokeColor(rgba(0.08, 0.06, 0.05, 0.96))
        c.strokePath()
        c.addPath(fletch)
        c.setFillColor(silver == 1 ? rgba(0.98, 0.34, 0.34) : rgba(0.96, 0.94, 0.88))
        c.fillPath()

        // Shaft
        c.addPath(shaft)
        c.setLineWidth(4.5)
        c.setLineCap(.round)
        c.setStrokeColor(rgba(0.76, 0.50, 0.24))
        c.strokePath()

        // Arrowhead
        let head = CGMutablePath()
        head.move(to: CGPoint(x: 54, y: 10))
        head.addLine(to: CGPoint(x: 45, y: 31))
        head.addLine(to: CGPoint(x: 41, y: 23))
        head.addLine(to: CGPoint(x: 33, y: 19))
        head.closeSubpath()
        c.addPath(head)
        c.setLineWidth(5.5)
        c.setLineJoin(.round)
        c.setStrokeColor(rgba(0.08, 0.06, 0.05, 0.96))
        c.strokePath()
        drawLinearGradient(
            c, path: head,
            colors: silver == 1
                ? [rgba(0.96, 0.99, 1.0), rgba(0.58, 0.80, 0.98)]
                : [rgba(1.0, 0.92, 0.52), rgba(0.84, 0.58, 0.16)],
            start: CGPoint(x: 34, y: 10), end: CGPoint(x: 54, y: 31)
        )
    }
}

// --- 7: Small Key ---
inCell(col: 7, row: 0) { c, w, h in
    let keyPath = CGMutablePath()
    // Bow ring
    keyPath.addEllipse(in: CGRect(x: 18, y: 8, width: 28, height: 24))
    // Shaft
    keyPath.addRoundedRect(in: CGRect(x: 28, y: 28, width: 8, height: 29), cornerWidth: 3, cornerHeight: 3)
    // Teeth
    keyPath.addRoundedRect(in: CGRect(x: 34, y: 42, width: 12, height: 6), cornerWidth: 2, cornerHeight: 2)
    keyPath.addRoundedRect(in: CGRect(x: 34, y: 50, width: 10, height: 6), cornerWidth: 2, cornerHeight: 2)

    c.addPath(keyPath)
    c.setLineWidth(7.0)
    c.setLineJoin(.round)
    c.setStrokeColor(rgba(0.14, 0.08, 0.02, 0.96))
    c.strokePath()

    drawLinearGradient(
        c, path: keyPath,
        colors: [rgba(1.0, 0.96, 0.62), rgba(0.96, 0.74, 0.22), rgba(0.74, 0.48, 0.08)],
        start: CGPoint(x: 18, y: 8), end: CGPoint(x: 46, y: 58)
    )

    // Keyhole cutout
    let hole = CGPath(ellipseIn: CGRect(x: 26, y: 15, width: 12, height: 10), transform: nil)
    c.addPath(hole)
    c.setFillColor(rgba(0.14, 0.08, 0.02, 0.92))
    c.fillPath()
    c.addPath(hole)
    c.setLineWidth(1.5)
    c.setStrokeColor(rgba(1.0, 0.95, 0.72, 0.8))
    c.strokePath()
}

// --- 8..17: Crisp Outlined HUD Counter Digits '0'..'9' ---
let kFontKey = NSAttributedString.Key(kCTFontAttributeName as String)
let kFgColorKey = NSAttributedString.Key(kCTForegroundColorAttributeName as String)
let kStrokeColorKey = NSAttributedString.Key(kCTStrokeColorAttributeName as String)
let kStrokeWidthKey = NSAttributedString.Key(kCTStrokeWidthAttributeName as String)

let digitFont = CTFontCreateWithName("AvenirNext-Heavy" as CFString, 50.0, nil)
for d in 0...9 {
    let idx = 8 + d
    inCell(col: idx % 8, row: idx / 8) { c, w, h in
        let str = "\(d)"
        let attrStroke: [NSAttributedString.Key: Any] = [
            kFontKey: digitFont,
            kFgColorKey: rgba(0.04, 0.05, 0.10, 1.0),
            kStrokeColorKey: rgba(0.04, 0.05, 0.10, 1.0),
            kStrokeWidthKey: NSNumber(value: 16.0),
        ]
        let attrFill: [NSAttributedString.Key: Any] = [
            kFontKey: digitFont,
            kFgColorKey: rgba(1.0, 1.0, 1.0, 1.0),
        ]
        let lineStroke = CTLineCreateWithAttributedString(NSAttributedString(string: str, attributes: attrStroke))
        let lineFill = CTLineCreateWithAttributedString(NSAttributedString(string: str, attributes: attrFill))
        let bounds = CTLineGetBoundsWithOptions(lineFill, .useGlyphPathBounds)
        let tx = (w - bounds.width) * 0.5 - bounds.origin.x
        let ty = (h - bounds.height) * 0.5 - bounds.origin.y

        // CoreText draws upright in standard CG coords; undo top-down flip locally
        c.saveGState()
        c.translateBy(x: 0, y: h)
        c.scaleBy(x: 1, y: -1)
        // Drop shadow
        c.textPosition = CGPoint(x: tx + 2.0, y: ty - 2.5)
        CTLineDraw(lineStroke, c)
        // Crisp outline
        c.textPosition = CGPoint(x: tx, y: ty)
        CTLineDraw(lineStroke, c)
        // Pure white fill (shader can tint gold when at max capacity!)
        c.textPosition = CGPoint(x: tx, y: ty)
        CTLineDraw(lineFill, c)
        c.restoreGState()
    }
}

// --- 18, 19, 20, 21, 22: Magic Meter Parts ---
// 18: Top cap
inCell(col: 2, row: 2) { c, w, h in
    let cap = CGPath(roundedRect: CGRect(x: 12, y: 18, width: 40, height: 42), cornerWidth: 12, cornerHeight: 12, transform: nil)
    c.addPath(cap)
    c.setLineWidth(6.0)
    c.setStrokeColor(rgba(0.08, 0.10, 0.16, 0.96))
    c.strokePath()
    drawLinearGradient(c, path: cap, colors: [rgba(0.98, 0.95, 0.84), rgba(0.76, 0.72, 0.60)], start: CGPoint(x: 12, y: 18), end: CGPoint(x: 52, y: 60))
    // Inner dark glass
    let inner = CGPath(roundedRect: CGRect(x: 20, y: 34, width: 24, height: 30), cornerWidth: 6, cornerHeight: 6, transform: nil)
    c.addPath(inner)
    c.setFillColor(rgba(0.06, 0.09, 0.14, 0.95))
    c.fillPath()
}

// 19: Middle body walls
inCell(col: 3, row: 2) { c, w, h in
    let body = CGRect(x: 12, y: 0, width: 40, height: 64)
    c.setFillColor(rgba(0.08, 0.10, 0.16, 0.95))
    c.fill(CGRect(x: 9, y: 0, width: 46, height: 64))
    // Metallic vertical walls
    c.setFillColor(rgba(0.88, 0.84, 0.72))
    c.fill(CGRect(x: 12, y: 0, width: 7, height: 64))
    c.fill(CGRect(x: 45, y: 0, width: 7, height: 64))
    // Dark vial interior
    c.setFillColor(rgba(0.05, 0.08, 0.12, 0.95))
    c.fill(CGRect(x: 19, y: 0, width: 26, height: 64))
    // Subtle glass highlight
    c.setFillColor(rgba(1.0, 1.0, 1.0, 0.12))
    c.fill(CGRect(x: 22, y: 0, width: 4, height: 64))
    _ = body
}

// 20: Bottom cap
inCell(col: 4, row: 2) { c, w, h in
    let cap = CGPath(roundedRect: CGRect(x: 12, y: 4, width: 40, height: 42), cornerWidth: 12, cornerHeight: 12, transform: nil)
    c.addPath(cap)
    c.setLineWidth(6.0)
    c.setStrokeColor(rgba(0.08, 0.10, 0.16, 0.96))
    c.strokePath()
    drawLinearGradient(c, path: cap, colors: [rgba(0.92, 0.88, 0.76), rgba(0.68, 0.62, 0.50)], start: CGPoint(x: 12, y: 4), end: CGPoint(x: 52, y: 46))
    let inner = CGPath(roundedRect: CGRect(x: 20, y: 0, width: 24, height: 28), cornerWidth: 6, cornerHeight: 6, transform: nil)
    c.addPath(inner)
    c.setFillColor(rgba(0.06, 0.09, 0.14, 0.95))
    c.fillPath()
}

// 21: Magic Fill (luminous emerald)
inCell(col: 5, row: 2) { c, w, h in
    let fillRect = CGPath(rect: CGRect(x: 20, y: 0, width: 24, height: 64), transform: nil)
    drawLinearGradient(
        c, path: fillRect,
        colors: [rgba(0.66, 1.0, 0.62), rgba(0.18, 0.86, 0.34), rgba(0.08, 0.62, 0.22)],
        start: CGPoint(x: 20, y: 0), end: CGPoint(x: 44, y: 0)
    )
    c.setFillColor(rgba(0.90, 1.0, 0.88, 0.45))
    c.fill(CGRect(x: 23, y: 0, width: 4, height: 64))
}

// 22: 1/2 Magic Gold Cap
inCell(col: 6, row: 2) { c, w, h in
    let cap = CGPath(roundedRect: CGRect(x: 8, y: 12, width: 48, height: 48), cornerWidth: 10, cornerHeight: 10, transform: nil)
    c.addPath(cap)
    c.setLineWidth(6.0)
    c.setStrokeColor(rgba(0.14, 0.08, 0.02, 0.96))
    c.strokePath()
    drawLinearGradient(c, path: cap, colors: [rgba(1.0, 0.92, 0.48), rgba(0.86, 0.62, 0.16)], start: CGPoint(x: 8, y: 12), end: CGPoint(x: 56, y: 60))
    let smallFont = CTFontCreateWithName("AvenirNext-Heavy" as CFString, 26.0, nil)
    let line = CTLineCreateWithAttributedString(NSAttributedString(string: "½", attributes: [
        kFontKey: smallFont,
        kFgColorKey: rgba(0.18, 0.10, 0.02, 1.0),
    ]))
    let b = CTLineGetBoundsWithOptions(line, .useGlyphPathBounds)
    c.saveGState()
    c.translateBy(x: 0, y: h)
    c.scaleBy(x: 1, y: -1)
    c.textPosition = CGPoint(x: (w - b.width) * 0.5 - b.origin.x, y: (h - b.height) * 0.5 - b.origin.y)
    CTLineDraw(line, c)
    c.restoreGState()
}

// --- 24..27 (256x64): Crisp "— LIFE —" Header Banner ---
inCell(col: 0, row: 3, wCells: 4, hCells: 1) { c, w, h in
    let lifeFont = CTFontCreateWithName("AvenirNext-Heavy" as CFString, 38.0, nil)
    // Decorative side bars (matching SNES — LIFE —)
    for xBar in [CGFloat(12), CGFloat(198)] {
        let bar = CGPath(roundedRect: CGRect(x: xBar, y: 27, width: 46, height: 10), cornerWidth: 4, cornerHeight: 4, transform: nil)
        c.addPath(bar)
        c.setLineWidth(5.5)
        c.setStrokeColor(rgba(0.10, 0.03, 0.04, 0.96))
        c.strokePath()
        drawLinearGradient(c, path: bar, colors: [rgba(1.0, 0.92, 0.64), rgba(0.88, 0.68, 0.30)], start: CGPoint(x: xBar, y: 27), end: CGPoint(x: xBar, y: 37))
    }

    let str = "LIFE"
    let lineStroke = CTLineCreateWithAttributedString(NSAttributedString(string: str, attributes: [
        kFontKey: lifeFont,
        kFgColorKey: rgba(0.08, 0.02, 0.03, 1.0),
        kStrokeColorKey: rgba(0.08, 0.02, 0.03, 1.0),
        kStrokeWidthKey: NSNumber(value: 16.0),
    ]))
    let lineFill = CTLineCreateWithAttributedString(NSAttributedString(string: str, attributes: [
        kFontKey: lifeFont,
        kFgColorKey: rgba(1.0, 0.44, 0.38, 1.0),
    ]))
    let b = CTLineGetBoundsWithOptions(lineFill, .useGlyphPathBounds)
    let tx: CGFloat = (w - b.width) * 0.5 - b.origin.x
    let ty: CGFloat = (h - b.height) * 0.5 - b.origin.y
    c.saveGState()
    c.translateBy(x: 0, y: h)
    c.scaleBy(x: 1, y: -1)
    c.textPosition = CGPoint(x: tx, y: ty)
    CTLineDraw(lineStroke, c)
    c.textPosition = CGPoint(x: tx, y: ty)
    CTLineDraw(lineFill, c)
    c.restoreGState()
}

// --- 28: Map Marker — Link Badge ---
inCell(col: 4, row: 3) { c, w, h in
    let ring = CGPath(ellipseIn: CGRect(x: 8, y: 8, width: 48, height: 48), transform: nil)
    c.addPath(ring)
    c.setLineWidth(7.0)
    c.setStrokeColor(rgba(0.04, 0.10, 0.06, 0.96))
    c.strokePath()
    drawLinearGradient(c, path: ring, colors: [rgba(0.36, 0.96, 0.44), rgba(0.08, 0.62, 0.20)], start: CGPoint(x: 8, y: 8), end: CGPoint(x: 56, y: 56))
    // Gold border
    c.addPath(ring)
    c.setLineWidth(3.5)
    c.setStrokeColor(rgba(1.0, 0.92, 0.56))
    c.strokePath()
    // Stylized Hylian cap silhouette
    let cap = CGMutablePath()
    cap.move(to: CGPoint(x: 19, y: 40))
    cap.addQuadCurve(to: CGPoint(x: 44, y: 20), control: CGPoint(x: 24, y: 18))
    cap.addQuadCurve(to: CGPoint(x: 42, y: 42), control: CGPoint(x: 44, y: 34))
    cap.closeSubpath()
    c.addPath(cap)
    c.setFillColor(rgba(0.96, 1.0, 0.92, 0.95))
    c.fillPath()
}

// --- 29: Map Marker — Boss Skull ---
inCell(col: 5, row: 3) { c, w, h in
    let cranium = CGPath(ellipseIn: CGRect(x: 12, y: 8, width: 40, height: 34), transform: nil)
    let jaw = CGPath(roundedRect: CGRect(x: 20, y: 36, width: 24, height: 18), cornerWidth: 5, cornerHeight: 5, transform: nil)
    for p in [cranium, jaw] {
        c.addPath(p)
        c.setLineWidth(7.0)
        c.setStrokeColor(rgba(0.14, 0.02, 0.04, 0.96))
        c.strokePath()
    }
    drawLinearGradient(c, path: cranium, colors: [rgba(1.0, 0.97, 0.92), rgba(0.84, 0.78, 0.72)], start: CGPoint(x: 12, y: 8), end: CGPoint(x: 52, y: 42))
    drawLinearGradient(c, path: jaw, colors: [rgba(0.92, 0.88, 0.82), rgba(0.76, 0.70, 0.64)], start: CGPoint(x: 20, y: 36), end: CGPoint(x: 44, y: 54))
    // Glowing crimson eyes
    c.setFillColor(rgba(0.92, 0.12, 0.18))
    c.fillEllipse(in: CGRect(x: 19, y: 21, width: 10, height: 10))
    c.fillEllipse(in: CGRect(x: 35, y: 21, width: 10, height: 10))
    c.setFillColor(rgba(1.0, 0.85, 0.45))
    c.fillEllipse(in: CGRect(x: 22, y: 24, width: 4, height: 4))
    c.fillEllipse(in: CGRect(x: 38, y: 24, width: 4, height: 4))
    // Nose & teeth
    c.setFillColor(rgba(0.18, 0.06, 0.08))
    c.fill(CGRect(x: 30, y: 32, width: 4, height: 5))
    c.fill(CGRect(x: 26, y: 45, width: 3, height: 8))
    c.fill(CGRect(x: 35, y: 45, width: 3, height: 8))
}

// --- 30: Map Marker — Pendant / Crystal Beacon ---
inCell(col: 6, row: 3) { c, w, h in
    let diamond = CGMutablePath()
    diamond.move(to: CGPoint(x: 32, y: 6))
    diamond.addLine(to: CGPoint(x: 54, y: 32))
    diamond.addLine(to: CGPoint(x: 32, y: 58))
    diamond.addLine(to: CGPoint(x: 10, y: 32))
    diamond.closeSubpath()
    c.addPath(diamond)
    c.setLineWidth(7.0)
    c.setLineJoin(.round)
    c.setStrokeColor(rgba(0.16, 0.10, 0.02, 0.96))
    c.strokePath()
    drawLinearGradient(c, path: diamond, colors: [rgba(1.0, 0.98, 0.68), rgba(1.0, 0.78, 0.18), rgba(0.84, 0.50, 0.06)], start: CGPoint(x: 14, y: 8), end: CGPoint(x: 50, y: 56))
    c.setFillColor(rgba(1.0, 1.0, 1.0, 0.75))
    c.fillEllipse(in: CGRect(x: 25, y: 22, width: 14, height: 10))
}

// --- 31: Map Marker — Target / X Pin ---
inCell(col: 7, row: 3) { c, w, h in
    let ring = CGPath(ellipseIn: CGRect(x: 10, y: 10, width: 44, height: 44), transform: nil)
    c.addPath(ring)
    c.setLineWidth(7.0)
    c.setStrokeColor(rgba(0.14, 0.02, 0.04, 0.96))
    c.strokePath()
    drawLinearGradient(c, path: ring, colors: [rgba(1.0, 0.42, 0.30), rgba(0.86, 0.12, 0.16)], start: CGPoint(x: 10, y: 10), end: CGPoint(x: 54, y: 54))
    c.addPath(ring)
    c.setLineWidth(3.5)
    c.setStrokeColor(rgba(1.0, 0.94, 0.70))
    c.strokePath()
    c.setFillColor(rgba(1.0, 0.98, 0.88))
    c.fillEllipse(in: CGRect(x: 25, y: 25, width: 14, height: 14))
}

// --- Row 4..5, Col 0..1 (128x128): Gold-Beveled Equipped Item Box Frame ---
inCell(col: 0, row: 4, wCells: 2, hCells: 2) { c, w, h in
    let outer = CGPath(roundedRect: CGRect(x: 8, y: 8, width: 112, height: 112), cornerWidth: 16, cornerHeight: 16, transform: nil)
    let inner = CGPath(roundedRect: CGRect(x: 18, y: 18, width: 92, height: 92), cornerWidth: 10, cornerHeight: 10, transform: nil)

    // Outer dark shadow/outline
    c.addPath(outer)
    c.setLineWidth(10.0)
    c.setStrokeColor(rgba(0.05, 0.04, 0.08, 0.92))
    c.strokePath()

    // Gold beveled frame body
    drawLinearGradient(
        c, path: outer,
        colors: [rgba(1.0, 0.94, 0.64), rgba(0.92, 0.74, 0.30), rgba(0.72, 0.50, 0.14)],
        start: CGPoint(x: 8, y: 8), end: CGPoint(x: 120, y: 120)
    )

    // Dark recessed interior
    drawLinearGradient(
        c, path: inner,
        colors: [rgba(0.04, 0.06, 0.12, 0.88), rgba(0.08, 0.11, 0.20, 0.90)],
        start: CGPoint(x: 18, y: 18), end: CGPoint(x: 110, y: 110)
    )
    c.addPath(inner)
    c.setLineWidth(3.0)
    c.setStrokeColor(rgba(0.28, 0.20, 0.08, 0.90))
    c.strokePath()

    // Corner gold rivets
    for (rx, ry) in [(16, 16), (104, 16), (16, 104), (104, 104)] {
        c.setFillColor(rgba(1.0, 0.98, 0.84, 0.92))
        c.fillEllipse(in: CGRect(x: rx, y: ry, width: 8, height: 8))
    }
}

// --- Equipment Icons: Tunics (34=Green, 35=Blue, 36=Red) ---
let tunicColors: [(CGColor, CGColor)] = [
    (rgba(0.32, 0.88, 0.36), rgba(0.10, 0.54, 0.16)),
    (rgba(0.34, 0.64, 1.0), rgba(0.12, 0.32, 0.76)),
    (rgba(1.0, 0.36, 0.34), rgba(0.68, 0.10, 0.14)),
]
for i in 0..<3 {
    inCell(col: 2 + i, row: 4) { c, w, h in
        let tunic = CGMutablePath()
        tunic.move(to: CGPoint(x: 24, y: 10))
        tunic.addLine(to: CGPoint(x: 40, y: 10))
        tunic.addLine(to: CGPoint(x: 54, y: 22))
        tunic.addLine(to: CGPoint(x: 48, y: 31))
        tunic.addLine(to: CGPoint(x: 42, y: 26))
        tunic.addLine(to: CGPoint(x: 46, y: 54))
        tunic.addLine(to: CGPoint(x: 18, y: 54))
        tunic.addLine(to: CGPoint(x: 22, y: 26))
        tunic.addLine(to: CGPoint(x: 16, y: 31))
        tunic.addLine(to: CGPoint(x: 10, y: 22))
        tunic.closeSubpath()

        c.addPath(tunic)
        c.setLineWidth(6.0)
        c.setLineJoin(.round)
        c.setStrokeColor(rgba(0.06, 0.06, 0.10, 0.96))
        c.strokePath()
        drawLinearGradient(c, path: tunic, colors: [tunicColors[i].0, tunicColors[i].1], start: CGPoint(x: 16, y: 10), end: CGPoint(x: 48, y: 54))
        // Belt & buckle
        c.setFillColor(rgba(0.46, 0.28, 0.12))
        c.fill(CGRect(x: 20, y: 36, width: 24, height: 6))
        c.setFillColor(rgba(1.0, 0.86, 0.30))
        c.fill(CGRect(x: 28, y: 35, width: 8, height: 8))
    }
}

// --- Swords (37=Fighter Lv1, 38=Tempered Lv3, 39=Golden Lv4) ---
let swordPal: [(CGColor, CGColor, CGColor)] = [
    (rgba(0.88, 0.92, 0.98), rgba(0.56, 0.62, 0.72), rgba(0.82, 0.64, 0.24)), // Fighter
    (rgba(1.0, 0.68, 0.42), rgba(0.86, 0.34, 0.16), rgba(0.26, 0.64, 0.96)),  // Tempered
    (rgba(1.0, 0.96, 0.56), rgba(0.92, 0.66, 0.14), rgba(0.90, 0.22, 0.24)),  // Golden
]
for i in 0..<3 {
    inCell(col: 5 + i, row: 4) { c, w, h in
        let blade = CGMutablePath()
        blade.move(to: CGPoint(x: 54, y: 10))
        blade.addLine(to: CGPoint(x: 48, y: 24))
        blade.addLine(to: CGPoint(x: 26, y: 46))
        blade.addLine(to: CGPoint(x: 18, y: 38))
        blade.addLine(to: CGPoint(x: 40, y: 16))
        blade.closeSubpath()

        c.addPath(blade)
        c.setLineWidth(6.0)
        c.setLineJoin(.round)
        c.setStrokeColor(rgba(0.06, 0.06, 0.10, 0.96))
        c.strokePath()
        drawLinearGradient(c, path: blade, colors: [swordPal[i].0, swordPal[i].1], start: CGPoint(x: 20, y: 10), end: CGPoint(x: 52, y: 44))

        // Crossguard & hilt
        let guardPath = CGMutablePath()
        guardPath.move(to: CGPoint(x: 14, y: 32))
        guardPath.addLine(to: CGPoint(x: 32, y: 50))
        c.addPath(guardPath)
        c.setLineWidth(9.0)
        c.setLineCap(.round)
        c.setStrokeColor(rgba(0.06, 0.06, 0.10, 0.96))
        c.strokePath()
        c.addPath(guardPath)
        c.setLineWidth(5.0)
        c.setStrokeColor(swordPal[i].2)
        c.strokePath()

        let hilt = CGMutablePath()
        hilt.move(to: CGPoint(x: 21, y: 43))
        hilt.addLine(to: CGPoint(x: 11, y: 53))
        c.addPath(hilt)
        c.setLineWidth(8.0)
        c.setStrokeColor(rgba(0.06, 0.06, 0.10, 0.96))
        c.strokePath()
        c.addPath(hilt)
        c.setLineWidth(4.5)
        c.setStrokeColor(rgba(0.54, 0.32, 0.14))
        c.strokePath()
    }
}

// --- Shields (42=Fighter Lv1, 43=Red Lv2) ---
let shieldPal: [(CGColor, CGColor, CGColor)] = [
    (rgba(0.36, 0.62, 0.96), rgba(0.16, 0.34, 0.72), rgba(0.96, 0.84, 0.36)),
    (rgba(0.96, 0.32, 0.28), rgba(0.64, 0.10, 0.14), rgba(1.0, 0.88, 0.40)),
]
for i in 0..<2 {
    inCell(col: 2 + i, row: 5) { c, w, h in
        let sh = CGMutablePath()
        sh.move(to: CGPoint(x: 14, y: 10))
        sh.addLine(to: CGPoint(x: 50, y: 10))
        sh.addLine(to: CGPoint(x: 48, y: 36))
        sh.addQuadCurve(to: CGPoint(x: 32, y: 56), control: CGPoint(x: 44, y: 50))
        sh.addQuadCurve(to: CGPoint(x: 16, y: 36), control: CGPoint(x: 20, y: 50))
        sh.closeSubpath()

        c.addPath(sh)
        c.setLineWidth(6.5)
        c.setLineJoin(.round)
        c.setStrokeColor(rgba(0.06, 0.06, 0.10, 0.96))
        c.strokePath()
        drawLinearGradient(c, path: sh, colors: [shieldPal[i].0, shieldPal[i].1], start: CGPoint(x: 14, y: 10), end: CGPoint(x: 50, y: 56))
        c.addPath(sh)
        c.setLineWidth(3.5)
        c.setStrokeColor(shieldPal[i].2)
        c.strokePath()
        // Center emblem
        c.setFillColor(shieldPal[i].2)
        c.fill(CGRect(x: 29, y: 18, width: 6, height: 24))
        c.fill(CGRect(x: 22, y: 25, width: 20, height: 6))
    }
}

// --- 44: Shovel ---
inCell(col: 4, row: 5) { c, w, h in
    let handle = CGMutablePath()
    handle.move(to: CGPoint(x: 48, y: 14))
    handle.addLine(to: CGPoint(x: 26, y: 36))
    c.addPath(handle)
    c.setLineWidth(9.0)
    c.setLineCap(.round)
    c.setStrokeColor(rgba(0.06, 0.06, 0.10, 0.96))
    c.strokePath()
    c.addPath(handle)
    c.setLineWidth(4.5)
    c.setStrokeColor(rgba(0.78, 0.52, 0.24))
    c.strokePath()

    let scoop = CGMutablePath()
    scoop.move(to: CGPoint(x: 22, y: 30))
    scoop.addLine(to: CGPoint(x: 34, y: 42))
    scoop.addLine(to: CGPoint(x: 18, y: 54))
    scoop.addLine(to: CGPoint(x: 10, y: 46))
    scoop.closeSubpath()
    c.addPath(scoop)
    c.setLineWidth(5.5)
    c.setLineJoin(.round)
    c.setStrokeColor(rgba(0.06, 0.06, 0.10, 0.96))
    c.strokePath()
    drawLinearGradient(c, path: scoop, colors: [rgba(0.90, 0.94, 0.98), rgba(0.54, 0.60, 0.70)], start: CGPoint(x: 12, y: 32), end: CGPoint(x: 32, y: 54))
}

// --- 45: Fairy Bottle, 46: Bee Bottle ---
for i in 0..<2 {
    inCell(col: 5 + i, row: 5) { c, w, h in
        let bottle = CGPath(roundedRect: CGRect(x: 15, y: 20, width: 34, height: 36), cornerWidth: 10, cornerHeight: 10, transform: nil)
        let neck = CGPath(roundedRect: CGRect(x: 23, y: 10, width: 18, height: 12), cornerWidth: 4, cornerHeight: 4, transform: nil)
        for p in [bottle, neck] {
            c.addPath(p)
            c.setLineWidth(6.0)
            c.setStrokeColor(rgba(0.06, 0.08, 0.16, 0.96))
            c.strokePath()
        }
        drawLinearGradient(c, path: bottle, colors: [rgba(0.72, 0.88, 1.0, 0.85), rgba(0.42, 0.62, 0.84, 0.90)], start: CGPoint(x: 15, y: 20), end: CGPoint(x: 49, y: 56))
        drawLinearGradient(c, path: neck, colors: [rgba(0.86, 0.94, 1.0), rgba(0.56, 0.72, 0.90)], start: CGPoint(x: 23, y: 10), end: CGPoint(x: 41, y: 22))
        if i == 0 {
            // Pink glowing fairy
            c.setFillColor(rgba(1.0, 0.56, 0.80, 0.95))
            c.fillEllipse(in: CGRect(x: 24, y: 31, width: 16, height: 16))
            c.setFillColor(rgba(1.0, 0.96, 1.0, 0.95))
            c.fillEllipse(in: CGRect(x: 28, y: 35, width: 8, height: 8))
        } else {
            // Golden bee
            c.setFillColor(rgba(1.0, 0.84, 0.18))
            c.fillEllipse(in: CGRect(x: 23, y: 32, width: 18, height: 14))
            c.setFillColor(rgba(0.14, 0.10, 0.04))
            c.fill(CGRect(x: 29, y: 32, width: 4, height: 14))
        }
    }
}

// --- 47: Dark World Crystal ---
inCell(col: 7, row: 5) { c, w, h in
    let crys = CGMutablePath()
    crys.move(to: CGPoint(x: 32, y: 6))
    crys.addLine(to: CGPoint(x: 48, y: 24))
    crys.addLine(to: CGPoint(x: 42, y: 54))
    crys.addLine(to: CGPoint(x: 32, y: 58))
    crys.addLine(to: CGPoint(x: 22, y: 54))
    crys.addLine(to: CGPoint(x: 16, y: 24))
    crys.closeSubpath()
    c.addPath(crys)
    c.setLineWidth(6.5)
    c.setLineJoin(.round)
    c.setStrokeColor(rgba(0.06, 0.12, 0.24, 0.96))
    c.strokePath()
    drawLinearGradient(c, path: crys, colors: [rgba(0.76, 0.96, 1.0), rgba(0.28, 0.72, 1.0), rgba(0.14, 0.36, 0.82)], start: CGPoint(x: 18, y: 8), end: CGPoint(x: 46, y: 56))
    c.setFillColor(rgba(1.0, 1.0, 1.0, 0.7))
    c.fillEllipse(in: CGRect(x: 24, y: 16, width: 10, height: 14))
}

// --- 48..51: Dungeon map, compass, big key, opened big chest (item menu) ---
func outlined(_ c: CGContext, _ path: CGPath, _ colors: [CGColor], from: CGPoint, to: CGPoint,
              line: CGColor, width: CGFloat = 5.5) {
    c.addPath(path)
    c.setLineWidth(width)
    c.setLineJoin(.round)
    c.setStrokeColor(line)
    c.strokePath()
    drawLinearGradient(c, path: path, colors: colors, start: from, end: to)
}

func bigKey(_ c: CGContext) {
    let dark = rgba(0.20, 0.07, 0.02, 0.96)
    let gold = [rgba(1.0, 0.95, 0.62), rgba(0.97, 0.74, 0.22), rgba(0.74, 0.44, 0.08)]
    let key = CGMutablePath()
    key.addRoundedRect(in: CGRect(x: 28, y: 26, width: 9, height: 33), cornerWidth: 3, cornerHeight: 3)
    key.addRoundedRect(in: CGRect(x: 34, y: 41, width: 13, height: 6), cornerWidth: 2, cornerHeight: 2)
    key.addRoundedRect(in: CGRect(x: 34, y: 50, width: 15, height: 7), cornerWidth: 2, cornerHeight: 2)
    outlined(c, key, gold, from: CGPoint(x: 28, y: 26), to: CGPoint(x: 46, y: 58), line: dark)
    // Bow with two horns
    let bow = CGMutablePath()
    bow.move(to: CGPoint(x: 13, y: 5))
    bow.addQuadCurve(to: CGPoint(x: 32.5, y: 11), control: CGPoint(x: 20, y: 13))
    bow.addQuadCurve(to: CGPoint(x: 52, y: 5), control: CGPoint(x: 45, y: 13))
    bow.addQuadCurve(to: CGPoint(x: 47, y: 24), control: CGPoint(x: 54, y: 16))
    bow.addQuadCurve(to: CGPoint(x: 32.5, y: 36), control: CGPoint(x: 43, y: 35))
    bow.addQuadCurve(to: CGPoint(x: 18, y: 24), control: CGPoint(x: 22, y: 35))
    bow.addQuadCurve(to: CGPoint(x: 13, y: 5), control: CGPoint(x: 11, y: 16))
    bow.closeSubpath()
    outlined(c, bow, gold, from: CGPoint(x: 16, y: 6), to: CGPoint(x: 46, y: 36), line: dark)
    let gem = CGPath(ellipseIn: CGRect(x: 25.5, y: 15, width: 14, height: 14), transform: nil)
    outlined(c, gem, [rgba(1.0, 0.56, 0.44), rgba(0.80, 0.12, 0.12)], from: CGPoint(x: 27, y: 15),
             to: CGPoint(x: 38, y: 29), line: rgba(0.42, 0.14, 0.03), width: 3.0)
    c.setFillColor(rgba(1.0, 0.92, 0.86, 0.85))
    c.fillEllipse(in: CGRect(x: 28.5, y: 17.5, width: 5, height: 3.6))
}

inCell(col: 0, row: 6) { c, w, h in
    let dark = rgba(0.22, 0.13, 0.05, 0.96)
    let sheet = CGMutablePath()
    sheet.move(to: CGPoint(x: 11, y: 15))
    sheet.addQuadCurve(to: CGPoint(x: 53, y: 15), control: CGPoint(x: 32, y: 10))
    sheet.addLine(to: CGPoint(x: 53, y: 49))
    sheet.addQuadCurve(to: CGPoint(x: 11, y: 49), control: CGPoint(x: 32, y: 44))
    sheet.closeSubpath()
    outlined(c, sheet, [rgba(1.0, 0.95, 0.80), rgba(0.90, 0.76, 0.50)], from: CGPoint(x: 32, y: 10),
             to: CGPoint(x: 32, y: 50), line: dark)
    // Rooms and the way through them
    c.setFillColor(rgba(0.45, 0.62, 0.80))
    for r in [CGRect(x: 19, y: 18, width: 10, height: 8), CGRect(x: 34, y: 18, width: 11, height: 8),
              CGRect(x: 19, y: 32, width: 10, height: 9)] { c.fill(r) }
    c.setStrokeColor(rgba(0.45, 0.62, 0.80))
    c.setLineWidth(3)
    c.move(to: CGPoint(x: 28, y: 22)); c.addLine(to: CGPoint(x: 35, y: 22))
    c.move(to: CGPoint(x: 24, y: 26)); c.addLine(to: CGPoint(x: 24, y: 33))
    c.move(to: CGPoint(x: 28, y: 36.5)); c.addLine(to: CGPoint(x: 35, y: 36.5))
    c.strokePath()
    c.setStrokeColor(rgba(0.84, 0.16, 0.14))
    c.setLineWidth(3.6)
    c.setLineCap(.round)
    c.move(to: CGPoint(x: 37, y: 32)); c.addLine(to: CGPoint(x: 45, y: 40))
    c.move(to: CGPoint(x: 45, y: 32)); c.addLine(to: CGPoint(x: 37, y: 40))
    c.strokePath()
    // Rolled ends
    for x in [CGFloat(6), CGFloat(49)] {
        let roll = CGPath(roundedRect: CGRect(x: x, y: 9, width: 9, height: 45), cornerWidth: 4.5, cornerHeight: 4.5, transform: nil)
        outlined(c, roll, [rgba(1.0, 0.93, 0.74), rgba(0.88, 0.70, 0.42), rgba(0.66, 0.46, 0.22)],
                 from: CGPoint(x: x, y: 20), to: CGPoint(x: x + 9, y: 20), line: dark, width: 4.5)
    }
}

inCell(col: 1, row: 6) { c, w, h in
    let dark = rgba(0.05, 0.08, 0.18, 0.96)
    let ring = CGPath(ellipseIn: CGRect(x: 7, y: 7, width: 50, height: 50), transform: nil)
    outlined(c, ring, [rgba(1.0, 0.94, 0.66), rgba(0.90, 0.66, 0.22), rgba(0.62, 0.38, 0.08)],
             from: CGPoint(x: 12, y: 8), to: CGPoint(x: 50, y: 56), line: dark)
    let face = CGPath(ellipseIn: CGRect(x: 13, y: 13, width: 38, height: 38), transform: nil)
    outlined(c, face, [rgba(0.99, 0.98, 0.92), rgba(0.80, 0.86, 0.94)], from: CGPoint(x: 20, y: 13),
             to: CGPoint(x: 44, y: 51), line: rgba(0.36, 0.22, 0.06), width: 3.0)
    c.setFillColor(rgba(0.36, 0.42, 0.56))
    for (x, y) in [(32, 17.5), (32, 46.5), (17.5, 32), (46.5, 32)] as [(CGFloat, CGFloat)] {
        c.fillEllipse(in: CGRect(x: x - 1.8, y: y - 1.8, width: 3.6, height: 3.6))
    }
    for red in [true, false] {
        let s: CGFloat = red ? -1 : 1
        let needle = CGMutablePath()
        needle.move(to: CGPoint(x: 32 - s * 11, y: 32 + s * 13))
        needle.addLine(to: CGPoint(x: 32 - 4.6, y: 32 - 3.9))
        needle.addLine(to: CGPoint(x: 32 + 4.6, y: 32 + 3.9))
        needle.closeSubpath()
        c.addPath(needle)
        c.setFillColor(red ? rgba(0.88, 0.16, 0.14) : rgba(0.18, 0.36, 0.74))
        c.fillPath()
    }
    c.setFillColor(rgba(1.0, 0.86, 0.44))
    c.fillEllipse(in: CGRect(x: 29, y: 29, width: 6, height: 6))
}

inCell(col: 2, row: 6) { c, w, h in bigKey(c) }

inCell(col: 3, row: 6) { c, w, h in
    let dark = rgba(0.18, 0.05, 0.03, 0.96)
    let red = [rgba(0.90, 0.32, 0.24), rgba(0.58, 0.10, 0.10)]
    let gold = [rgba(1.0, 0.93, 0.60), rgba(0.90, 0.64, 0.18)]
    let lid = CGMutablePath()
    lid.move(to: CGPoint(x: 8, y: 26))
    lid.addQuadCurve(to: CGPoint(x: 56, y: 26), control: CGPoint(x: 32, y: -8))
    lid.closeSubpath()
    outlined(c, lid, red, from: CGPoint(x: 32, y: 8), to: CGPoint(x: 32, y: 27), line: dark)
    let inside = CGPath(rect: CGRect(x: 9, y: 25, width: 46, height: 9), transform: nil)
    outlined(c, inside, [rgba(1.0, 0.96, 0.66), rgba(1.0, 0.78, 0.26)], from: CGPoint(x: 32, y: 25),
             to: CGPoint(x: 32, y: 34), line: dark, width: 4.0)
    let body = CGPath(roundedRect: CGRect(x: 7, y: 33, width: 50, height: 24), cornerWidth: 3, cornerHeight: 3, transform: nil)
    outlined(c, body, red, from: CGPoint(x: 32, y: 33), to: CGPoint(x: 32, y: 57), line: dark)
    for x in [CGFloat(12), CGFloat(45)] {
        drawLinearGradient(c, path: CGPath(rect: CGRect(x: x, y: 33, width: 7, height: 24), transform: nil),
                           colors: gold, start: CGPoint(x: x, y: 33), end: CGPoint(x: x, y: 57))
    }
    drawLinearGradient(c, path: CGPath(rect: CGRect(x: 7, y: 33, width: 50, height: 4.5), transform: nil),
                       colors: gold, start: CGPoint(x: 7, y: 33), end: CGPoint(x: 57, y: 38))
    let lock = CGPath(roundedRect: CGRect(x: 26, y: 35, width: 12, height: 13), cornerWidth: 3, cornerHeight: 3, transform: nil)
    outlined(c, lock, gold, from: CGPoint(x: 26, y: 35), to: CGPoint(x: 38, y: 48), line: rgba(0.36, 0.16, 0.03), width: 3.0)
    c.setFillColor(rgba(0.30, 0.10, 0.02))
    c.fillEllipse(in: CGRect(x: 30, y: 38.5, width: 4, height: 6))
}

guard let image = ctx.makeImage() else {
    fputs("Failed to create CGImage\n", stderr)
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
    fputs("Failed to write PNG to \(outPath)\n", stderr)
    exit(1)
}
print("Generated HD HUD status atlas: \(outPath) (\(atlasW)x\(atlasH) RGBA)")
