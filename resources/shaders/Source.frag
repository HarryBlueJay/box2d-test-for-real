uniform sampler2D texture;
uniform float time;
uniform float tangentSpeed;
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
    float speed = tangentSpeed * time;
    float offset = 0.1;
    offset *= 1;//gt(abs(tangentSpeed), 0);

    float left = (speed * gt(offset, uv.x));
    float right = (speed * gt(uv.x, maxSize.x - offset));
    gl_FragColor.xyz += round(mod((uv.y + right - left) / 2, 1.0)) * gt(abs(left + right), 0);
    float top = (speed * gt(offset, uv.y));
    float bottom = (speed * gt(uv.y, maxSize.y - offset));
    gl_FragColor.xyz += round(mod((uv.x + top - bottom) / 2, 1.0)) * gt(abs(top + bottom), 0);
}