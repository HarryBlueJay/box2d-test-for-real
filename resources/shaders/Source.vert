varying vec2 uv;
varying vec2 spacing;

void main()
{
    // transform the vertex position
    gl_Position = gl_ModelViewProjectionMatrix * gl_Vertex;

    // transform the texture coordinates
    gl_TexCoord[0] = gl_TextureMatrix[0] * gl_MultiTexCoord0;

    // forward the vertex color
    gl_FrontColor = gl_Color;
    
    vec2 scale = vec2(length(gl_ModelViewMatrix[0].xyz), length(gl_ModelViewMatrix[1].xyz));
    uv = gl_Vertex * scale;
    spacing = vec2(0.4, 0.4) / scale;
}