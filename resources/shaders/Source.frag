uniform sampler2D texture;
uniform float time;
varying vec2 uv;
varying vec2 spacing;

void main()
{
    vec2 texUV = gl_TexCoord[0].xy;
    // lookup the pixel in the texture
    vec4 pixel = texture2D(texture, texUV);
    // multiply it by the color
    gl_FragColor = gl_Color * pixel;
    texUV -= 0.5;
    if (abs(texUV.x) > spacing.x || abs(texUV.y) > spacing.y) {
        gl_FragColor.xyz += round(mod(uv.x - time, 1.0));
    }
}