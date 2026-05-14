#include <Sampler.hpp>

namespace tide::render_system::vulkan
{

void Sampler::Init(const InitInfo& info)
{
  vk::SamplerCreateInfo sampleInfo{
    .magFilter = vk::Filter::eLinear,
    .minFilter = vk::Filter::eLinear,
    .mipmapMode = vk::SamplerMipmapMode::eLinear,
    .addressModeU = vk::SamplerAddressMode::eRepeat,
    .addressModeV = vk::SamplerAddressMode::eRepeat,
    .addressModeW = vk::SamplerAddressMode::eRepeat,
    .mipLodBias = 0.0f,
    .maxAnisotropy = 1.0f,
    .minLod = 0.0f,
    .maxLod = 0.0f,
    .borderColor = vk::BorderColor::eFloatOpaqueWhite,
  };

  m_sampler = info.device.createSamplerUnique(sampleInfo);
}

void Sampler::Reset()
{
  if (m_sampler)
  {
    m_sampler.reset();
  }
}

void Sampler::MoveFrom(Sampler& sampler)
{
  m_sampler = std::move(sampler.m_sampler);
}

Sampler::Sampler(Sampler&& other) noexcept
{
  MoveFrom(other);
}

Sampler& Sampler::operator=(Sampler&& other) noexcept
{
  if (this == &other)
  {
    return *this;
  }
  Reset();
  MoveFrom(other);
  return *this;
}

} // namespace tide::render_system::vulkan
