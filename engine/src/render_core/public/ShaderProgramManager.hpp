#pragma once
#include <render_core/export.hpp>
#include <Vulkan.hpp>

#include <filesystem>
#include <spdlog/spdlog.h>

namespace tide::render_system::vulkan
{

class VULKAN_CONTEXT_API ShaderProgramManager final
{
public:
  struct CreateInfo
  {
    vk::Device device;
  };
  ShaderProgramManager(const CreateInfo& config);

  ShaderProgramManager() = delete;

  ShaderProgramManager(const ShaderProgramManager&) = delete;
  ShaderProgramManager& operator=(const ShaderProgramManager&) = delete;

  ShaderProgramManager(ShaderProgramManager&&) = delete;
  ShaderProgramManager& operator=(ShaderProgramManager&&) = delete;

public:
  void CreateProgram(
    const std::string& programName,
    std::filesystem::path vertexShaderPath,
    std::filesystem::path fragmentShaderPath);
  std::vector<vk::PipelineShaderStageCreateInfo> GetVkShaderStages(const std::string& programName);

private:
  std::vector<char> LoadShader(const std::filesystem::path& shaderPath);

private:
  struct ShaderModule
  {
    vk::UniqueShaderModule module;
    vk::PipelineShaderStageCreateInfo stage;
  };
  std::vector<ShaderModule> m_shaderModules;

private:
  struct ShaderProgram
  {
    std::uint32_t firstModule;
    std::uint32_t moduleCount;
  };
  std::unordered_map<std::string, ShaderProgram> m_shaderPrograms;

private:
  vk::Device m_device;
};
} // namespace tide::render_system::vulkan
