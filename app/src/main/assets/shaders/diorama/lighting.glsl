#version 130

#pragma parameter DIORAMA_COLOR "Color intensity" 0.65 0.0 1.0 0.01
#pragma parameter DIORAMA_BLOOM "Bloom" 0.35 0.0 1.0 0.01
#pragma parameter DIORAMA_SHADOW "Shadow intensity" 0.40 0.0 1.0 0.01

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
uniform vec2 OrigTextureSize;
uniform float DIORAMA_COLOR;
uniform float DIORAMA_BLOOM;
uniform float DIORAMA_SHADOW;

float luma(vec3 c) {
    return dot(c, vec3(0.2126, 0.7152, 0.0722));
}

vec3 highlight(vec2 offset) {
    vec3 c = texture(Texture, uv + offset).rgb;
    return c * smoothstep(0.72, 0.96, luma(c));
}

void main() {
    vec3 c = texture(Texture, uv).rgb;
    float y = luma(c);

    // Keep near-black detail and taper the warm tint back to neutral at white.
    float lit = smoothstep(0.12, 0.80, y);
    float green = smoothstep(0.0, 0.35, c.g - max(c.r, c.b));
    vec3 tint = vec3(0.105, 0.040, -0.085) * lit * (1.0 - y);
    tint += vec3(-0.035, 0.115, -0.035) * green * (1.0 - c.g);
    c += DIORAMA_COLOR * (tint + 0.12 * lit * (c - y));

    float shade = smoothstep(0.08, 0.26, y) * (1.0 - smoothstep(0.26, 0.56, y));
    c *= 1.0 - 0.24 * DIORAMA_SHADOW * shade;

    // Sample in original game pixels so the halo scales with the viewport.
    vec2 d = 0.85 / OrigTextureSize;
    vec3 glow = 2.0 * (highlight(vec2(d.x, 0.0)) + highlight(vec2(-d.x, 0.0))
                     + highlight(vec2(0.0, d.y)) + highlight(vec2(0.0, -d.y)));
    glow += highlight(d) + highlight(-d) + highlight(vec2(d.x, -d.y)) + highlight(vec2(-d.x, d.y));
    // Screen blend leaves highlight detail intact and limits spill on black outlines.
    c += (1.0 - c) * glow * (DIORAMA_BLOOM / 12.0) * (0.25 + 0.75 * lit);
    FragColor = vec4(clamp(c, 0.0, 1.0), 1.0);
}
#endif
