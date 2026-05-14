#include <PlatformUtils.hpp>
#include <winnls.h>

namespace tide::core::platform_utils
{

std::string ConvertToMultiByte(std::string& str)
{
  if (str.empty())
  {
    return "";
  }

  std::wstring wstr;
  wstr.resize(str.size());
  int wideCharCount = MultiByteToWideChar(
    CP_ACP,
    0,
    str.c_str(),
    static_cast<int>(str.size()),
    wstr.data(),
    static_cast<int>(wstr.size()));
  assert(wideCharCount > 0);

  std::string result;
  result.resize(str.size());
  int strResultSize = WideCharToMultiByte(
    CP_UTF8,
    0,
    wstr.c_str(),
    static_cast<int>(wstr.size()),
    result.data(),
    static_cast<int>(result.size()),
    nullptr,
    nullptr);

  return result;
}

} // namespace tide::core::paltform_utils
