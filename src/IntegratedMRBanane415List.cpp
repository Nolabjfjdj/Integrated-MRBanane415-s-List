#include "IntegratedMRBanane415List.hpp"
#include "classes/IntegratedListLayer.hpp"
#include <Geode/cocos/layers_scenes_transitions_nodes/CCTransition.h>
#include <Geode/utils/web.hpp>
#include <cstdio>

using namespace geode::prelude;

namespace {
    constexpr char RELEASES_API[] = "https://api.github.com/repos/Nolabjfjdj/Integrated-MRBanane415-s-List/releases/latest";
    async::TaskHolder<web::WebResponse> updateCheckTask;

    bool isNewerVersion(const std::string& remoteTag) {
        int remoteMajor = 0;
        int remoteMinor = 0;
        int remotePatch = 0;

        if (std::sscanf(remoteTag.c_str(), "v%d.%d.%d", &remoteMajor, &remoteMinor, &remotePatch) != 3) {
            return false;
        }

        auto current = Mod::get()->getVersion();
        if (remoteMajor != current.getMajor()) return remoteMajor > current.getMajor();
        if (remoteMinor != current.getMinor()) return remoteMinor > current.getMinor();
        return remotePatch > current.getPatch();
    }

    void checkForUpdates() {
        if (!Mod::get()->getSettingValue<bool>("check-for-updates")) return;

        updateCheckTask.spawn(
            web::WebRequest().get(RELEASES_API),
            [](web::WebResponse response) {
                if (!response.ok()) {
                    log::warn("Unable to check for Integrated List updates.");
                    return;
                }

                auto json = response.json();
                if (!json.isOk()) {
                    log::warn("GitHub returned an invalid release response.");
                    return;
                }

                auto release = json.unwrap();
                auto tagResult = release.get<std::string>("tag_name");
                auto urlResult = release.get<std::string>("html_url");
                if (!tagResult.isOk() || !urlResult.isOk()) return;

                auto remoteTag = tagResult.unwrap();
                auto releaseUrl = urlResult.unwrap();
                if (!isNewerVersion(remoteTag)) return;

                createQuickPopup(
                    "Integrated List update",
                    fmt::format("A new version is available: <cy>{}</c>.\nYou are using <cr>{}.{}.{} </c>.", remoteTag, Mod::get()->getVersion().getMajor(), Mod::get()->getVersion().getMinor(), Mod::get()->getVersion().getPatch()),
                    "Later",
                    "Open release",
                    [releaseUrl](auto, bool openRelease) {
                        if (openRelease) web::openLinkInBrowser(releaseUrl);
                    }
                );
            }
        );
    }
}

void IntegratedMRBanane415List::openList() {
    CCDirector::get()->pushScene(CCTransitionFade::create(0.5f, IntegratedListLayer::scene()));
}

$on_mod(Loaded) {
    checkForUpdates();
    listenForSettingChanges<bool>("check-for-updates", [](bool enabled) {
        if (enabled) checkForUpdates();
    });
}
