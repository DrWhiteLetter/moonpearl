#version 130

#pragma parameter DIORAMA_COLOR "Color intensity" 0.65 0.0 1.0 0.01
#pragma parameter DIORAMA_BLOOM "Bloom" 0.35 0.0 1.0 0.01
#pragma parameter DIORAMA_SHADOW "Shadow intensity" 0.40 0.0 1.0 0.01

#pragma parameter DIORAMA_SMOOTH "Edge smoothing" 0.80 0.0 1.0 0.01
#pragma parameter DIORAMA_MINIATURE "Miniature" 0.25 0.0 1.0 0.01
#pragma parameter DIORAMA_SHARPEN "Sharpening" 0.0 0.0 0.20 0.01

#ifdef VERTEX
in vec4 VertexCoord;
in vec2 TexCoord;
uniform mat4 MVPMatrix;
out vec2 uv;

void main() {
    gl_Position = MVPMatrix * VertexCoord;
    uv = TexCoord;
}
#elif defined(FRAGMENT)
in vec2 uv;
out vec4 FragColor;
uniform sampler2D Texture;
uniform sampler2D OrigTexture;
uniform vec2 OrigTextureSize;
uniform float DIORAMA_SMOOTH;
uniform float DIORAMA_MINIATURE;
uniform float DIORAMA_COLOR;
uniform float DIORAMA_BLOOM;
uniform float DIORAMA_SHADOW;
uniform float DIORAMA_SHARPEN;

float luma(vec3 c) {
    return dot(c, vec3(0.2126, 0.7152, 0.0722));
}

vec3 highlight(vec3 c) {
    return c * smoothstep(0.72, 0.96, luma(c));
}

void main() {
    vec4 pass0 = texture(Texture, uv);
    // HD tiles composited after xBR drive alpha to 0 so OrigTexture never ghosts through them.
    float smoothMix = mix(1.0, DIORAMA_SMOOTH, pass0.a);
    vec3 center = mix(texture(OrigTexture, uv).rgb, pass0.rgb, smoothMix);

    // Reuse the bloom samples for a 3x3 Gaussian blur in game-pixel units.
    vec2 d = 0.85 / OrigTextureSize;
    vec3 left = texture(Texture, uv - vec2(d.x, 0.0)).rgb;
    vec3 right = texture(Texture, uv + vec2(d.x, 0.0)).rgb;
    vec3 up = texture(Texture, uv - vec2(0.0, d.y)).rgb;
    vec3 down = texture(Texture, uv + vec2(0.0, d.y)).rgb;
    vec3 tl = texture(Texture, uv - d).rgb;
    vec3 tr = texture(Texture, uv + vec2(d.x, -d.y)).rgb;
    vec3 bl = texture(Texture, uv + vec2(-d.x, d.y)).rgb;
    vec3 br = texture(Texture, uv + d).rgb;
    vec3 blur = (4.0 * center + 2.0 * (left + right + up + down) + tl + tr + bl + br) / 16.0;

    // Keep the middle half sharp. Ease off over the top-center status display.
    vec2 edge = abs(2.0 * uv - 1.0);
    float hud = (1.0 - smoothstep(0.16, 0.21, uv.y)) * (1.0 - smoothstep(0.64, 0.82, edge.x));
    float strength = DIORAMA_MINIATURE * (1.0 - 0.9 * hud);
    float focus = smoothstep(0.50, 1.0, edge.y);
    float blurWeight = focus * strength * (2.0 - strength);

    // Recover a little contrast in the focused area using the existing blur taps.
    // Bound the luma change by the local range and keep RGB in gamut.
    float centerLuma = luma(center);
    vec4 axialLuma = vec4(luma(left), luma(right), luma(up), luma(down));
    float low = min(centerLuma, min(min(axialLuma.x, axialLuma.y), min(axialLuma.z, axialLuma.w)));
    float high = max(centerLuma, max(max(axialLuma.x, axialLuma.y), max(axialLuma.z, axialLuma.w)));
    float detail = centerLuma - dot(axialLuma, vec4(0.25));
    float sharpen = clamp(DIORAMA_SHARPEN, 0.0, 0.20) * DIORAMA_SMOOTH * (1.0 - blurWeight);
    float correction = clamp(detail * sharpen, -0.016, 0.016);
    correction = clamp(correction, low - centerLuma, high - centerLuma);
    correction = clamp(correction, -min(center.r, min(center.g, center.b)),
                       1.0 - max(center.r, max(center.g, center.b)));
    vec3 c = mix(center + correction, blur, blurWeight);
    float y = luma(c);

    // Keep near-black detail and taper the warm tint back to neutral at white.
    float lit = smoothstep(0.12, 0.80, y);
    float green = smoothstep(0.0, 0.35, c.g - max(c.r, c.b));
    vec3 tint = vec3(0.105, 0.040, -0.085) * lit * (1.0 - y);
    tint += vec3(-0.035, 0.115, -0.035) * green * (1.0 - c.g);
    c += DIORAMA_COLOR * (tint + 0.12 * lit * (c - y));

    float shade = smoothstep(0.08, 0.26, y) * (1.0 - smoothstep(0.26, 0.56, y));
    c *= 1.0 - 0.24 * DIORAMA_SHADOW * shade;

    vec3 glow = 2.0 * (highlight(left) + highlight(right) + highlight(up) + highlight(down))
              + highlight(tl) + highlight(tr) + highlight(bl) + highlight(br);
    // Screen blend leaves highlight detail intact and limits spill on black outlines.
    c += (1.0 - c) * glow * (DIORAMA_BLOOM / 12.0) * (0.25 + 0.75 * lit);
    float vignette = smoothstep(0.65, 1.75, dot(edge, edge));
    c *= 1.0 - 0.35 * strength * vignette;
    FragColor = vec4(clamp(c, 0.0, 1.0), 1.0);
}
#endif
