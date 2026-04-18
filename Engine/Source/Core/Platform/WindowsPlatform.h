#pragma once

#include "Platform.h"

namespace Nexus::Core::Platform
{
class WindowsPlatform final : public IPlatform
{
public:
    WindowsPlatform() = default;
    ~WindowsPlatform() override = default;

    std::uint64_t GetCurrentTimeMs() const override;
    std::string GetExecutablePath() const override;
    std::unique_ptr<IDynamicLibrary> LoadDynamicLib(const std::string& path) const override;
    std::string OpenFileDialog(const std::string& title, const std::string& filter) const override;
};
} // namespace Nexus::Core::Platform
