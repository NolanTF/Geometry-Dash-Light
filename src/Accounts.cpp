// No account login, save or load while the mod is installed.
#include <Geode/Geode.hpp>
#include <Geode/modify/OptionsLayer.hpp>
#include <Geode/modify/AccountLayer.hpp>
#include <Geode/modify/GJAccountManager.hpp>
#include <string>

using namespace geode::prelude;

static void showBlocked() {
    FLAlertLayer::create(
        "Account locked",
        "Accounts are off while this mod is installed. Uninstall it and restart to get your save back.",
        "OK"
    )->show();
}

class $modify(PackOptionsLayer, OptionsLayer) {
    void onAccount(CCObject*) { showBlocked(); }
};

class $modify(PackAccountLayer, AccountLayer) {
    void onLogin(CCObject*) { showBlocked(); }
    void onRegister(CCObject*) { showBlocked(); }
    void onBackup(CCObject*) { showBlocked(); }
    void onSync(CCObject*) { showBlocked(); }
};

class $modify(PackGJAccountManager, GJAccountManager) {
    void loginAccount(std::string, std::string) {}
    void registerAccount(std::string, std::string, std::string) {}
    bool backupAccount(std::string) { return false; }
    bool syncAccount(std::string) { return false; }
};
