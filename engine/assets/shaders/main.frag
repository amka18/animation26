#version 450
#extension GL_EXT_nonuniform_qualifier : enable

layout(location = 0) out vec4 FragColor;

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec2 texCoord;
layout(location = 3) in flat uint materialID;

layout(binding = 0, set = 2) buffer materialsBuf
{
  uint materialsData[100];
}
materials;

layout(set = 3, binding = 0) uniform sampler2D textures[];

void main()
{
  vec3 lightColor = vec3(1.0, 1.0, 1.0);
  vec3 lightPosition = vec3(0.0, 10.0, 0.0);

  float ambientStrength = 0.1;
  vec3 ambient = ambientStrength * lightColor;

  vec3 lightDir = normalize(lightPosition - position);

  float diff = max(dot(normal, lightDir), 0.0);
  vec3 diffuse = diff * lightColor;

  uint textureID = materials.materialsData[materialID];

  vec3 result = (ambient + diffuse) * texture(textures[textureID], texCoord).rgb;

  FragColor = vec4(result, 1.0);
}
