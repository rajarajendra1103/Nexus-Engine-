#include "LinuxPlatform.h"

#include <array>
#include <chrono>
#include <dlfcn.h>
#include <filesystem>
#include <stdexcept>
#include <unistd.h>

namespace Nexus::Core::Platform
{
namespace
{
class LinuxDynamicLibrary final : public IDynamicLibrary
{
public:
    explicit LinuxDynamicLibrary(void* handle)
        : handle_(handle)
    {
    }

    ~LinuxDynamicLibrary() override
    {
        if (handle_ != nullptr)
        {
            dlclose(handle_);
        }
    }

private:
    void* handle_ = nullptr;
};
} // namespace

std::uint64_t LinuxPlatform::GetCurrentTimeMs() const
{
    const auto now = std::chrono::steady_clock::now().time_since_epoch();
    return static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::milliseconds>(now).count());
}

std::string LinuxPlatform::GetExecutablePath() const
{
    std::array<char, 4096> buffer{};
    const ssize_t len = readlink("/proc/self/exe", buffer.data(), buffer.size() - 1);
    if (len <= 0)
    {
        return {};
    }

    buffer[static_cast<std::size_t>(len)] = '\0';
    return std::string(buffer.data());
}

std::unique_ptr<IDynamicLibrary> LinuxPlatform::LoadDynamicLib(const std::string& path) const
{
    void* handle = dlopen(path.c_str(), RTLD_NOW);
    if (handle == nullptr)
    {
        throw std::runtime_error("Failed to load dynamic library: " + path + " - " + dlerror());
    }

    return std::make_unique<LinuxDynamicLibrary>(handle);
}

std::string LinuxPlatform::OpenFileDialog(const std::string& title, const std::string& filter) const
{
    (void)title;
    (void)filter;
    // Stub: Linux desktop file dialogs generally depend on toolkit integration.
    return {};
}

} // namespace Nexus::Core::Platform
