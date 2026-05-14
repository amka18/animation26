#version 450
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec2 texCoord;
layout(location = 3) in uvec4 boneIDs;
layout(location = 4) in vec4 weights;

struct Instance
{
  uint meshID;
  uint transformID;
  uint materialID;
  uint boneMatOffset;
};

layout(binding = 0, set = 0) buffer transformsBuf
{
  mat4 transform[1000];
}
transforms;

layout(binding = 0, set = 1) buffer boneMatricesBuf
{
  mat4 boneMatrix[1000];
}
boneMatrices;

layout(push_constant) uniform push_constants
{
  mat4 projView;
  Instance instanceData;
}
constants;

layout(location = 0) out vec3 out_position;
layout(location = 1) out vec3 out_normal;
layout(location = 2) out vec2 out_texCoord;
layout(location = 3) out uint out_materialID;

void main()
{
  uint transformID = constants.instanceData.transformID;

  uint boneMatrixOffset = constants.instanceData.boneMatOffset;

  mat4 totalBoneMatrix = weights[0] * boneMatrices.boneMatrix[boneMatrixOffset + boneIDs[0]] +
    weights[1] * boneMatrices.boneMatrix[boneMatrixOffset + boneIDs[1]] +
    weights[2] * boneMatrices.boneMatrix[boneMatrixOffset + boneIDs[2]] +
    weights[3] * boneMatrices.boneMatrix[boneMatrixOffset + boneIDs[3]];

  vec4 totalPosition = totalBoneMatrix * vec4(position, 1.0);

  vec4 worldPosition = constants.projView * totalPosition;

  gl_Position = worldPosition;

  out_position = worldPosition.xyz;
  out_normal = normal;
  out_texCoord = texCoord;
  out_materialID = constants.instanceData.materialID;
}
