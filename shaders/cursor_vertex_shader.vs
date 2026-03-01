#version 460 core
layout(location=0) in vec3 Coord;
layout(location=1) in vec2 TCoord;

out vec2 TexCoord;
uniform mat4 transform;
void main()
{
	gl_Position = transform * vec4(Coord, 1.0f);
	TexCoord = TCoord;
}