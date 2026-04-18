#pragma once

#include <cstdint>
#include <memory>
#include <string>

namespace Nexus::Core::Platform
{
class IDynamicLibrary
{
public:
    virtual ~IDynamicLibrary() = default;
};

class IPlatform
{
public:
    virtual ~IPlatform() = default;

    IPlatform(const IPlatform&) = delete;
    IPlatform& operator=(const IPlatform&) = delete;
    IPlatform(IPlatform&&) = delete;
    IPlatform& operator=(IPlatform&&) = delete;

    virtual std::uint64_t GetCurrentTimeMs() const = 0;
    virtual std::string GetExecutablePath() const = 0;
    virtual std::unique_ptr<IDynamicLibrary> LoadDynamicLib(const std::string& path) const = 0;
    virtual std::string OpenFileDialog(const std::string& title, const std::string& filter) const = 0;

protected:
    IPlatform() = default;
};

class PlatformFactory
{
public:
    static std::unique_ptr<IPlatform> Create();
};
} // namespace Nexus::Core::Platform
