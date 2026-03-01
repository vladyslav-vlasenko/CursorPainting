#version 460 core

in vec2 TexCoord;
uniform sampler2D circle;
out vec4 FragColor;
void main()
{
	FragColor = texture(circle, TexCoord);
	if(FragColor.x>0.75f && FragColor.y>0.75f && FragColor.z>0.75f)
	{
		discard;
	}
}