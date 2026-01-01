VertexShader
#version 330 core 
layout (location = 0) in vec3 inPosition;
layout (location = 1) in vec4 inColor;
out vec4 color;
uniform float uMoveX;
void main()
{
   gl_Position = vec4(inPosition.x+uMoveX,inPosition.y,inPosition.z, 1.0);
   color=inColor;
}                         