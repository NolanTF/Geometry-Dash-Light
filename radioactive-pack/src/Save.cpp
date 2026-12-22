// Keeps the player's real save untouched.
// While the mod is installed, GD reads and writes "radioactive_..." save files.
// The real files are never written to, so they are simply used again after uninstall.
#include <Geode/Geode.hpp>
#include <Geode/modify/DS_Dictionary.hpp>
#include <Geode/modify/GManager.hpp>
#include <filesystem>
#include <string>

using namespace geode::prelude;

namespace {
    constexpr char const* PREFIX = "radioactive_";

    // "dir/CCGameManager2.dat" -> "dir/radioactive_CCGameManager2.dat"
    std::string redirect(std::string path) {
        auto slash = path.find_last_of("/\\");
        auto start = slash == std::string::npos ? 0 : slash + 1;
        if (path.compare(start, 13, "CCGameManager") == 0 ||
            path.compare(start, 13, "CCLocalLevels") == 0) {
            path.insert(start, PREFIX);
        }
        return path;
    }

    std::filesystem::path fromUtf8(std::string const& str) {
        return std::filesystem::path(std::u8string(str.begin(), str.end()));
    }
}

// Second safety net: a one-time copy of the real save, made before GD loads it.
$execute {
    auto dir = fromUtf8(dirs::getSaveDir().string());
    auto backup = dir / "radioactive-real-save-backup";
    std::error_code ec;
    std::filesystem::create_directories(backup, ec);
    for (auto name : { "CCGameManager.dat", "CCGameManager2.dat", "CCLocalLevels.dat", "CCLocalLevels2.dat" }) {
        std::error_code copyError;
        if (std::filesystem::exists(dir / name, copyError)) {
            std::filesystem::copy_file(dir / name, backup / name,
                std::filesystem::copy_options::skip_existing, copyError);
            if (copyError) log::warn("Could not back up {}: {}", name, copyError.message());
        }
    }
}

// Every compressed save read or write goes through these two.
class $modify(PackDS_Dictionary, DS_Dictionary) {
    bool loadRootSubDictFromCompressedFile(char const* file, bool encrypted) {
        auto path = redirect(file);
        return DS_Dictionary::loadRootSubDictFromCompressedFile(path.c_str(), encrypted);
    }

    bool saveRootSubDictToCompressedFile(char const* file, bool encrypted) {
        auto path = redirect(file);
        return DS_Dictionary::saveRootSubDictToCompressedFile(path.c_str(), encrypted);
    }
};

// Also rename at the manager level, for any file check that uses the name directly.
class $modify(PackGManager, GManager) {
    void setup() {
        std::string name = m_fileName;
        m_fileName = redirect(name);
        GManager::setup();
    }
};
