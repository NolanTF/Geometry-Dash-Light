// Swaps the main levels for the two pack levels and hides everything else.
#include <Geode/Geode.hpp>
#include <Geode/modify/GameLevelManager.hpp>
#include <Geode/modify/LocalLevelManager.hpp>
#include <Geode/modify/LevelSelectLayer.hpp>
#include <Geode/modify/BoomScrollLayer.hpp>
#include <Geode/modify/LevelPage.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include "Levels.hpp"
#include <string>

using namespace geode::prelude;

static bool isPackSlotID(int id) {
    return id >= 1 && id <= static_cast<int>(PACK.size());
}

static PackLevel const* findPackLevel(int levelID) {
    for (auto const& pack : PACK) {
        if (pack.levelID == levelID) return &pack;
    }
    return nullptr;
}

static bool isComingSoonID(int id) {
    auto pack = findPackLevel(id);
    return pack && pack->comingSoon;
}

class $modify(PackGameLevelManager, GameLevelManager) {
    GJGameLevel* getMainLevel(int id, bool dontGetLevelString) {
        auto level = GameLevelManager::getMainLevel(id, dontGetLevelString);
        if (!level || !isPackSlotID(id)) return level;

        auto const& pack = PACK[id - 1];
        level->m_levelID = pack.levelID;
        level->m_levelName = pack.name;
        level->m_difficulty = static_cast<GJDifficulty>(pack.difficulty);
        level->m_demon = 0;
        level->m_stars = pack.stars;
        level->m_coins = pack.userCoins;
        level->m_objectCount = pack.objects;
        level->m_audioTrack = 0;
        level->m_songID = pack.songID;
        if (!dontGetLevelString) level->m_levelString = pack.data;
        return level;
    }
};

class $modify(PackLocalLevelManager, LocalLevelManager) {
    std::string getMainLevelString(int id) {
        if (isPackSlotID(id)) return PACK[id - 1].data;
        if (auto pack = findPackLevel(id)) return pack->data;
        return LocalLevelManager::getMainLevelString(id);
    }
};

static bool s_buildingSelect = false;

class $modify(PackLevelSelectLayer, LevelSelectLayer) {
    bool init(int page) {
        int count = static_cast<int>(PACK.size());
        s_buildingSelect = true;
        bool result = LevelSelectLayer::init(((page % count) + count) % count);
        s_buildingSelect = false;
        return result;
    }
};

// The level list handed to the scroller is cut down to the pack levels.
class $modify(PackBoomScrollLayer, BoomScrollLayer) {
    bool init(CCArray* pages, int offset, bool looped, CCArray* objects, DynamicScrollDelegate* delegate) {
        if (s_buildingSelect && objects && objects->count() > PACK.size()) {
            while (objects->count() > PACK.size()) objects->removeLastObject();
        }
        return BoomScrollLayer::init(pages, offset, looped, objects, delegate);
    }
};

// Main levels normally ship with their songs, so custom songs need downloading.
class $modify(SongPage, LevelPage) {
    struct Fields {
        bool m_skipSongCheck = false;
    };

    void onPlay(CCObject* sender) {
        auto level = m_level;
        auto music = MusicDownloadManager::sharedState();
        if (level && isComingSoonID(level->m_levelID.value())) {
            FLAlertLayer::create(
                "Coming Soon",
                "The next level is coming soon.",
                "OK lets wait 7 yrs like robtop!"
            )->show();
            return;
        }
        if (!m_fields->m_skipSongCheck && level) {
            auto pack = findPackLevel(level->m_levelID.value());
            if (pack && !pack->comingSoon) {
                int song = level->m_songID;
                if (!music->isSongDownloaded(song)) {
                    if (music->getSongInfoObject(song)) music->downloadSong(song);
                    else music->getSongInfo(song, true);

                    Ref<LevelPage> self = this;
                    createQuickPopup(
                        "Song", "Getting the song. Wait a few seconds, then press play again.",
                        "Wait", "Play now",
                        [self, sender = Ref<CCObject>(sender)](FLAlertLayer*, bool playNow) {
                            if (!playNow) return;
                            auto page = static_cast<SongPage*>(self.data());
                            page->m_fields->m_skipSongCheck = true;
                            page->onPlay(sender.data());
                            page->m_fields->m_skipSongCheck = false;
                        }
                    );
                    return;
                }
            }
        }
        LevelPage::onPlay(sender);
    }
};

class $modify(PackPlayLayer, PlayLayer) {
    void levelComplete() {
        auto pack = m_level ? findPackLevel(m_level->m_levelID.value()) : nullptr;
        bool practiceMode = m_isPracticeMode;
        PlayLayer::levelComplete();

        if (!pack || pack->comingSoon || practiceMode) return;
        GameManager::sharedState()->unlockIcon(pack->cubeIconReward, IconType::Cube);
    }
};

// Online, saved and created levels are all reached through the Create button.
class $modify(PackMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        if (auto button = this->getChildByIDRecursive("editor-button")) {
            auto menu = button->getParent();
            button->removeFromParent();
            menu->updateLayout();
        }
        return true;
    }

    void onCreator(CCObject*) {
        // also covers keyboard or controller shortcuts
        FLAlertLayer::create("Hidden", "Other levels are hidden while this mod is installed.", "OK")->show();
    }
};
