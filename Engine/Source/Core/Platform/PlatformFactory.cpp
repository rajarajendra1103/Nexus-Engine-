#include "Platform.h"

#if defined(_WIN32)
#include "WindowsPlatform.h"
#elif defined(__linux__)
#include "LinuxPlatform.h"
#endif

namespace Nexus::Core::Platform
{
std::unique_ptr<IPlatform> PlatformFactory::Create()
{
#if defined(_WIN32)
    return std::make_unique<WindowsPlatform>();
#elif defined(__linux__)
    return std::make_unique<LinuxPlatform>();
#else
    return nullptr;
#endif
}
} // namespace Nexus::Core::Platform
