uniform sampler2D texture;
uniform float time;
varying vec2 uv;

float gt(float x, float y) {
    return max(sign(x - y), 0.0);
}

void main()
{
    vec2 texUV = gl_TexCoord[0].xy;
    // lookup the pixel in the texture
    vec4 pixel = texture2D(texture, texUV);
    // multiply it by the color
    gl_FragColor = gl_Color * pixel;
    vec2 maxSize = uv / texUV;
    texUV -= 0.5;
    float left = (time * gt(0.1, uv.x));
    float right = (time * gt(uv.x, maxSize.x - 0.1));
    gl_FragColor.xyz += round(mod(uv.y + left - right, 1.0)) * gt(left + right, 0);
    float top = (time * gt(0.1, uv.y));
    float bottom = (time * gt(uv.y, maxSize.y - 0.1));
    gl_FragColor.xyz += round(mod(uv.x + bottom - top, 1.0)) * gt(top + bottom, 0);
}