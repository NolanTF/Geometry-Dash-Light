#include <Geode/Geode.hpp>
#include <Geode/modify/CCHttpClient.hpp>
#include <string>

using namespace geode::prelude;

namespace {
    constexpr char const* OFFICIAL_HTTP = "http://www.boomlings.com/database/";
    constexpr char const* OFFICIAL_HTTPS = "https://www.boomlings.com/database/";
    constexpr char const* GDPS_SERVER = "https://glowhost.us/jlhihqyp/";
}

class $modify(PackHttpClient, cocos2d::extension::CCHttpClient) {
    void send(cocos2d::extension::CCHttpRequest* request) {
        if (request) {
            auto requestURL = request->getUrl();
            if (requestURL) {
                std::string url = requestURL;
                auto server = url.find(OFFICIAL_HTTPS);
                auto prefix = OFFICIAL_HTTPS;
                if (server == std::string::npos) {
                    server = url.find(OFFICIAL_HTTP);
                    prefix = OFFICIAL_HTTP;
                }
                if (server != std::string::npos) {
                    url.replace(server, std::char_traits<char>::length(prefix), GDPS_SERVER);
                    request->setUrl(url.c_str());
                }
            }
        }
        CCHttpClient::send(request);
    }
};
