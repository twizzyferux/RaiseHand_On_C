#version 440

layout(location = 0) in vec2 qt_TexCoord0;
layout(location = 0) out vec4 fragColor;

layout(std140, binding = 0) uniform buf {
    mat4 qt_Matrix;
    float qt_Opacity;
    float leftR;
    float rightR;
    float imgW;
    float imgH;
};

layout(binding = 1) uniform sampler2D source;

float cornerAlpha(vec2 p, float r) {
    if (r < 0.5)
        return 1.0;
    if (p.x >= r || p.y >= r)
        return 1.0;
    float s = sqrt(max(p.x, 0.0)) + sqrt(max(p.y, 0.0));
    float limit = sqrt(r);
    return smoothstep(limit - 0.85, limit + 0.15, s);
}

void main() {
    vec2 p = qt_TexCoord0 * vec2(imgW, imgH);
    float a = 1.0;
    if (p.x < leftR && p.y < leftR)
        a = cornerAlpha(p, leftR);
    else if (p.x > imgW - rightR && p.y < rightR)
        a = cornerAlpha(vec2(imgW - p.x, p.y), rightR);
    else if (p.x < leftR && p.y > imgH - leftR)
        a = cornerAlpha(vec2(p.x, imgH - p.y), leftR);
    else if (p.x > imgW - rightR && p.y > imgH - rightR)
        a = cornerAlpha(vec2(imgW - p.x, imgH - p.y), rightR);
    fragColor = texture(source, qt_TexCoord0) * a * qt_Opacity;
}
