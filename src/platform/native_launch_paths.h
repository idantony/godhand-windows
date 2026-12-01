#ifndef GH_NATIVE_LAUNCH_PATHS_H
#define GH_NATIVE_LAUNCH_PATHS_H

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <filesystem>
#include <string>
#include <vector>

struct gh_native_launch_paths {
    std::filesystem::path iso, ffmpeg, profile;
};

static inline bool gh_native_executable_path(std::filesystem::path &path, std::wstring &error)
{
    for (DWORD capacity = 512; capacity <= 32768; capacity *= 2) {
        std::vector<wchar_t> buffer(capacity);
        const DWORD length = GetModuleFileNameW(nullptr, buffer.data(), capacity);
        if (!length) break;
        if (length < capacity) {
            path = std::wstring(buffer.data(), length);
            return true;
        }
    }
    error = L"Cannot determine the executable's full Windows path.";
    return false;
}

namespace gh_native_launch_detail {
namespace fs = std::filesystem;

static inline std::wstring lower_ascii(std::wstring value)
{
    for (wchar_t &letter : value)
        if (letter >= L'A' && letter <= L'Z') letter += L'a' - L'A';
    return value;
}

static inline bool top_level_isos(const fs::path &directory, std::vector<fs::path> &files,
                                  std::wstring &error)
{
    std::error_code code;
    fs::directory_iterator entry(directory, code), end;
    while (!code && entry != end) {
        if (lower_ascii(entry->path().extension().wstring()) == L".iso" &&
            entry->is_regular_file(code)) files.push_back(entry->path());
        if (!code) entry.increment(code);
    }
    if (!code) return true;
    error = L"Cannot read the resource directory: " + directory.wstring();
    return false;
}

static inline bool nonempty_file(const fs::path &path)
{
    std::error_code code;
    if (!fs::is_regular_file(path, code) || code) return false;
    const auto bytes = fs::file_size(path, code);
    return !code && bytes > 0;
}

static inline fs::path project_root(fs::path directory)
{
    for (const wchar_t *component : {L"windows-native", L"build", L"main", L"builds", L".work"}) {
        if (lower_ascii(directory.filename().wstring()) != component) return {};
        directory = directory.parent_path();
    }
    return directory;
}

static inline bool packaged_ffmpeg(const fs::path &root, fs::path &ffmpeg, std::wstring &error)
{
    std::error_code code;
    std::vector<fs::path> candidates;
    fs::directory_iterator entry(root / L".tools", code), end;
    while (!code && entry != end) {
        if (lower_ascii(entry->path().filename().wstring()).rfind(L"ffmpeg-", 0) == 0 &&
            entry->is_directory(code)) {
            const fs::path candidate = entry->path() / L"bin" / L"ffmpeg.exe";
            if (nonempty_file(candidate)) candidates.push_back(candidate);
        }
        if (!code) entry.increment(code);
    }
    if (code || candidates.size() != 1) {
        error = L"The project needs exactly one nonempty .tools/ffmpeg-*/bin/ffmpeg.exe.";
        return false;
    }
    ffmpeg = candidates.front();
    return true;
}

static inline bool card_directory(const fs::path &directory, std::wstring &error)
{
    // Check each level before creating the next; never follow a save-directory
    // reparse point. Another launch may create the same empty directory first.
    DWORD attributes = GetFileAttributesW(directory.c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES) {
        const DWORD missing = GetLastError();
        if ((missing != ERROR_FILE_NOT_FOUND && missing != ERROR_PATH_NOT_FOUND) ||
            (!CreateDirectoryW(directory.c_str(), nullptr) && GetLastError() != ERROR_ALREADY_EXISTS)) {
            error = L"Cannot create the default card directory: " + directory.wstring();
            return false;
        }
        attributes = GetFileAttributesW(directory.c_str());
    }
    if (attributes == INVALID_FILE_ATTRIBUTES || !(attributes & FILE_ATTRIBUTE_DIRECTORY) ||
        (attributes & FILE_ATTRIBUTE_REPARSE_POINT)) {
        error = L"The default card path must be a real directory, not a file or link: " + directory.wstring();
        return false;
    }
    return true;
}
} // namespace gh_native_launch_detail

// Only the executable directory and the exact shared main-build layout qualify.
// No working-directory, PATH, recursive search or original-data copies are used.
static inline bool gh_native_default_launch(const std::filesystem::path &executable,
                                            gh_native_launch_paths &paths, std::wstring &error)
{
    namespace fs = std::filesystem;
    using namespace gh_native_launch_detail;
    paths = {};
    std::error_code code;
    if (executable.empty() || !executable.is_absolute()) {
        error = L"An absolute executable path is required.";
        return false;
    }
    const fs::path actual = fs::canonical(executable, code);
    if (code || !fs::is_regular_file(actual, code) || code) {
        error = L"The executable path does not identify an existing file.";
        return false;
    }
    const fs::path directory = actual.parent_path();
    fs::path root = directory;
    std::vector<fs::path> isos;
    if (!top_level_isos(directory, isos, error)) return false;
    const fs::path portable_ffmpeg = directory / L"ffmpeg.exe";
    if (nonempty_file(portable_ffmpeg)) {
        if (isos.size() > 1) {
            error = L"Multiple top-level ISO files were found beside the executable.";
            return false;
        }
        if (isos.size() == 1) paths.ffmpeg = portable_ffmpeg;
    }
    if (paths.ffmpeg.empty()) {
        root = project_root(directory);
        if (root.empty()) {
            error = L"Portable launch needs exactly one top-level ISO and a nonempty ffmpeg.exe beside the executable.";
            return false;
        }
        isos.clear();
        if (!top_level_isos(root, isos, error) || !packaged_ffmpeg(root, paths.ffmpeg, error)) return false;
    }
    if (isos.size() != 1 || !nonempty_file(isos.front())) {
        error = L"The resource directory needs exactly one nonempty top-level ISO: " + root.wstring();
        return false;
    }
    paths.iso = isos.front();
    paths.profile = root / L"saves" / L"slot0";
    return card_directory(root / L"saves", error) && card_directory(paths.profile, error);
}
#endif
