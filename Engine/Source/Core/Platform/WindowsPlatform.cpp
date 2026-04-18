#include "WindowsPlatform.h"

#include <chrono>
#include <stdexcept>
#include <string>

#ifdef _WIN32
#include <Windows.h>
#include <commdlg.h>

#include <vector>
#endif

namespace Nexus::Core::Platform
{
namespace
{
#ifdef _WIN32
std::wstring Utf8ToWide(const std::string& value)
{
    if (value.empty())
    {
        return {};
    }

    const int size = MultiByteToWideChar(CP_UTF8, 0, value.c_str(), -1, nullptr, 0);
    if (size <= 0)
    {
        return {};
    }

    std::wstring wide(static_cast<std::size_t>(size), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, value.c_str(), -1, wide.data(), size);
    if (!wide.empty() && wide.back() == L'\0')
    {
        wide.pop_back();
    }

    return wide;
}

std::string WideToUtf8(const std::wstring& value)
{
    if (value.empty())
    {
        return {};
    }

    const int size = WideCharToMultiByte(CP_UTF8, 0, value.c_str(), -1, nullptr, 0, nullptr, nullptr);
    if (size <= 0)
    {
        return {};
    }

    std::string utf8(static_cast<std::size_t>(size), '\0');
    WideCharToMultiByte(CP_UTF8, 0, value.c_str(), -1, utf8.data(), size, nullptr, nullptr);
    if (!utf8.empty() && utf8.back() == '\0')
    {
        utf8.pop_back();
    }

    return utf8;
}

std::wstring ConvertDialogFilter(const std::string& filter)
{
    // Accept "Label|*.ext|All Files|*.*|" and convert to Win32 double-null format.
    std::wstring wide = Utf8ToWide(filter);
    if (wide.empty())
    {
        return L"All Files (*.*)\0*.*\0\0";
    }

    for (auto& ch : wide)
    {
        if (ch == L'|')
        {
            ch = L'\0';
        }
    }

    if (wide.back() != L'\0')
    {
        wide.push_back(L'\0');
    }
    wide.push_back(L'\0');
    return wide;
}

class WindowsDynamicLibrary final : public IDynamicLibrary
{
public:
    explicit WindowsDynamicLibrary(HMODULE module)
        : module_(module)
    {
    }

    ~WindowsDynamicLibrary() override
    {
        if (module_ != nullptr)
        {
            FreeLibrary(module_);
        }
    }

private:
    HMODULE module_ = nullptr;
};
#endif
} // namespace

std::uint64_t WindowsPlatform::GetCurrentTimeMs() const
{
    const auto now = std::chrono::steady_clock::now().time_since_epoch();
    return static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::milliseconds>(now).count());
}

std::string WindowsPlatform::GetExecutablePath() const
{
#ifdef _WIN32
    std::wstring pathBuffer(260, L'\0');

    while (true)
    {
        const DWORD copied = GetModuleFileNameW(nullptr, pathBuffer.data(), static_cast<DWORD>(pathBuffer.size()));
        if (copied == 0)
        {
            return {};
        }

        if (copied < pathBuffer.size() - 1)
        {
            pathBuffer.resize(copied);
            break;
        }

        pathBuffer.resize(pathBuffer.size() * 2);
    }

    return WideToUtf8(pathBuffer);
#else
    return {};
#endif
}

std::unique_ptr<IDynamicLibrary> WindowsPlatform::LoadDynamicLib(const std::string& path) const
{
#ifdef _WIN32
    const std::wstring widePath = Utf8ToWide(path);
    HMODULE module = LoadLibraryW(widePath.c_str());
    if (module == nullptr)
    {
        throw std::runtime_error("Failed to load dynamic library: " + path);
    }

    return std::make_unique<WindowsDynamicLibrary>(module);
#else
    (void)path;
    return nullptr;
#endif
}

std::string WindowsPlatform::OpenFileDialog(const std::string& title, const std::string& filter) const
{
#ifdef _WIN32
    OPENFILENAMEW ofn{};
    std::wstring file(4096, L'\0');
    const std::wstring titleWide = Utf8ToWide(title);
    const std::wstring filterWide = ConvertDialogFilter(filter);

    ofn.lStructSize = sizeof(OPENFILENAMEW);
    ofn.hwndOwner = nullptr;
    ofn.lpstrFile = file.data();
    ofn.nMaxFile = static_cast<DWORD>(file.size());
    ofn.lpstrFilter = filterWide.c_str();
    ofn.nFilterIndex = 1;
    ofn.lpstrTitle = titleWide.empty() ? nullptr : titleWide.c_str();
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

    if (GetOpenFileNameW(&ofn) == TRUE)
    {
        return WideToUtf8(std::wstring(ofn.lpstrFile));
    }
#endif
    (void)title;
    (void)filter;
    return {};
}
} // namespace Nexus::Core::Platform
