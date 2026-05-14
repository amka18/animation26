#include <ShaderProgramManager.hpp>

namespace tide::render_system::vulkan
{

ShaderProgramManager::ShaderProgramManager(const CreateInfo& config)
  : m_device(config.device)
{
}

void ShaderProgramManager::CreateProgram(
  const std::string& programName,
  std::filesystem::path vertexShaderPath,
  std::filesystem::path fragmentShaderPath)
{
  std::vector<char> vertexCode = LoadShader(vertexShaderPath);
  std::vector<char> fragmentCode = LoadShader(fragmentShaderPath);

  vk::ShaderModuleCreateInfo vetrexCreateInfo{
    .codeSize = vertexCode.size() * sizeof(char),
    .pCode = reinterpret_cast<const uint32_t*>(vertexCode.data())};
  vk::UniqueShaderModule vertexModule = m_device.createShaderModuleUnique(vetrexCreateInfo);
  vk::PipelineShaderStageCreateInfo vertShaderStageInfo{
    .stage = vk::ShaderStageFlagBits::eVertex, .module = vertexModule.get(), .pName = "main"};

  vk::ShaderModuleCreateInfo fragmentCreateInfo{
    .codeSize = fragmentCode.size() * sizeof(char),
    .pCode = reinterpret_cast<const uint32_t*>(fragmentCode.data())};
  vk::UniqueShaderModule fragmentModule = m_device.createShaderModuleUnique(fragmentCreateInfo);
  vk::PipelineShaderStageCreateInfo fragShaderStageInfo{
    .stage = vk::ShaderStageFlagBits::eFragment, .module = fragmentModule.get(), .pName = "main"};

  m_shaderPrograms[programName] = {
    .firstModule = static_cast<std::uint32_t>(m_shaderModules.size()), .moduleCount = 2};

  m_shaderModules.push_back({.module = std::move(vertexModule), .stage = vertShaderStageInfo});
  m_shaderModules.push_back({.module = std::move(fragmentModule), .stage = fragShaderStageInfo});

  spdlog::info(std::format("vulkan: create shader program {}", programName));
}

std::vector<vk::PipelineShaderStageCreateInfo> ShaderProgramManager::GetVkShaderStages(
  const std::string& programName)
{
  std::vector<vk::PipelineShaderStageCreateInfo> stages;

  auto it = m_shaderPrograms.find(programName);
  assert(it != m_shaderPrograms.end());

  ShaderProgram shaderProgram = it->second;
  for (std::uint32_t i = 0; i < shaderProgram.moduleCount; i++)
  {
    stages.push_back(m_shaderModules[shaderProgram.firstModule + i].stage);
  }

  return stages;
}

std::vector<char> ShaderProgramManager::LoadShader(const std::filesystem::path& shaderPath)
{
  std::ifstream file(shaderPath, std::ios::ate | std::ios::binary);

  if (!file.is_open())
  {
    spdlog::error("Cannot open shader file");
  }

  std::vector<char> data(file.tellg());

  file.seekg(0, std::ios::beg);
  file.read(data.data(), static_cast<std::streamsize>(data.size()));

  file.close();

  return data;
}

} // namespace tide::render_system::vulkan
