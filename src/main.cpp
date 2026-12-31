#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/modify/LevelSearchLayer.hpp>
#include <Geode/utils/web.hpp>

using namespace geode::prelude;

matjson::Value SPlist;

void getSPList(bool sNotification) {
    async::spawn(
        web::WebRequest().get("https://raw.githubusercontent.com/emilixitoo/startposcopyfinder/refs/heads/main/levels.json"),
        [sNotification](web::WebResponse res) {
            auto SpRdata = res.json().unwrapOr(matjson::Value());
            if (!SpRdata.contains("levels")) {
                log::error("couldnt download the sp list");
                Notification::create("Couldn't download the StartPos list")->show();
            } else {
                int oldSize = SPlist.contains("levels") ? SPlist["levels"].size() : 0;
                int newSize = SpRdata["levels"].size();
                int diff = newSize-oldSize;

                SPlist = SpRdata;
                log::info("sp list downloaded, {} levels found!", newSize);

                if (sNotification) {
                    std::string msg = "";
                    if (diff > 0) msg = fmt::format(", {} added",diff);
                    if (diff < 0) msg = fmt::format(", {} removed",-diff);
                    Notification::create(fmt::format("StartPos list refreshed{}",msg),NotificationIcon::Success)->show();
                }
            }
        }
    );
}

$on_mod(Loaded) {
    getSPList(false);
    ButtonSettingPressedEvent(Mod::get(),"refresh-sp-list").listen([](std::string_view buttonKey) {getSPList(true);}).leak();
}

class $modify(SPLevelInfoLayer,LevelInfoLayer) {
    struct Fields {
        std::string suggestedBy;
    };

    void onSPButton(CCObject* target) {
        auto currentLevelID = m_level->m_levelID.value();
        auto lvIDString = std::to_string(currentLevelID);
        if (!SPlist.contains("levels") || !SPlist["levels"].contains(lvIDString)) return;

        auto& lvCInfo = SPlist["levels"][lvIDString];
        if (!lvCInfo.contains("spID")) {
            log::error("level {} info not found", lvIDString);
            return;
        }
        auto spID = lvCInfo["spID"].asInt().unwrapOr(0);

        bool showLvCopies = Mod::get()->getSettingValue<bool>("show-lv-copies");
        bool showSpCopies = Mod::get()->getSettingValue<bool>("show-sp-copies");

        std::string idslist = std::to_string(spID);
        if (lvCInfo.contains("alts")) {
            for (auto& alt : lvCInfo["alts"]) {
                if (!alt.contains("spID") || !alt.contains("type")) continue;
                auto type = alt["type"].asString().unwrapOr("");
                if (type == "lv" && !showLvCopies) continue;
                if (type == "sp" && !showSpCopies) continue;
                idslist += "," + std::to_string(alt["spID"].asInt().unwrapOr(0));
            }
        }

        auto search = GJSearchObject::create(SearchType::Type19,idslist);
        auto scene = LevelBrowserLayer::scene(search);
        switchToScene(scene);
    }

    void onCreditsButton(CCObject* target) {
        FLAlertLayer::create(
            "StartPos",
            fmt::format("SP copy suggested by <cy>{}</c>",m_fields->suggestedBy),
            "OK"
        )->show();
    }

    void onNSPInfoButton() {
        createQuickPopup(
            "StartPos",
            "This level doesn't have a StartPos copy yet, but you can suggest one on the <cl>Discord Server</c>",
            "OK",
            "Discord",[](FLAlertLayer* popup,bool ch2) {if (ch2) web::openLinkInBrowser("https://discord.gg/bYnU2q9jek");}
        );
    }

    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) return false;
        if (!SPlist.contains("levels")) return true;

        auto currentLevelID = level->m_levelID.value();
        std::string suggestedBy = "";
        for (auto& n : SPlist["levels"]) {
            if (!n.contains("spID") || !n.contains("suggestedBy")) {
                log::error("level {} info not found", n.getKey().value_or("NA"));
                continue;
            }
            auto copyID = n["spID"].asInt().unwrapOr(0);
            if (copyID == currentLevelID) {
                suggestedBy = n["suggestedBy"].asString().unwrapOr("N/A");
                break;
            }
            if (n.contains("alts")) {
                for (auto& alt : n["alts"]) {
                    if (!alt.contains("spID") || !alt.contains("suggestedBy")) continue;
                    auto altID = alt["spID"].asInt().unwrapOr(0);
                    if (altID == currentLevelID) {
                        suggestedBy = alt["suggestedBy"].asString().unwrapOr("N/A");
                        break;
                    }
                }
            }
            if (suggestedBy != "") break;
        }
        auto leftmenu = this->getChildByID("left-side-menu");
        if (!leftmenu) return true;
        if (suggestedBy!="") {
            m_fields->suggestedBy = suggestedBy;
            auto creditsSprite = CircleButtonSprite::createWithSprite("spcredits.png"_spr, 1.0f, CircleBaseColor::Pink);
            auto creditsButton = CCMenuItemSpriteExtra::create(creditsSprite,nullptr,this,menu_selector(SPLevelInfoLayer::onCreditsButton));
            creditsButton->setID("sp-credits-button"_spr);

            leftmenu->addChild(creditsButton);
            leftmenu->updateLayout();
            return true;
        }
        bool hasSP = SPlist["levels"].contains(std::to_string(currentLevelID));
        if (!hasSP && level->m_demon.value() == 0) {return true;}

        auto SPbuttonSprite = CircleButtonSprite::createWithSprite(hasSP ? "sp.png"_spr:"spoff.png"_spr, 1.0f, hasSP ? CircleBaseColor::Green:CircleBaseColor::Gray);
        auto SPbutton = CCMenuItemSpriteExtra::create(
            SPbuttonSprite, nullptr, this, menu_selector(SPLevelInfoLayer::onSPButton)
        );
        SPbutton->setID("sp-button"_spr);

        SPbutton->setEnabled(hasSP);
        if (!hasSP) {
            auto nSPInfoButton = Button::createWithSpriteFrameName("GJ_infoIcon_001.png",[this](Button* sender){this->onNSPInfoButton();});
            nSPInfoButton->setID("no-sp-info-button"_spr);
            nSPInfoButton->setScale(0.5f);
            nSPInfoButton->setPosition(SPbutton->getContentSize());
            SPbutton->addChild(nSPInfoButton);
        }

        leftmenu->addChild(SPbutton);
        leftmenu->updateLayout();
        return true;
    }
};

class $modify(SPLevelSearchLayer, LevelSearchLayer) {
    void onSPListButton(CCObject* target) {
        if (!SPlist.contains("levels")) {
            Notification::create("Couldn't open the StartPos list",NotificationIcon::Warning)->show();
            return;
        }

        std::string idslist = "";
        int idCount = 0;
        bool showOriginalLevels = Mod::get()->getSettingValue<bool>("show-original-levels");
        for (auto& n : SPlist["levels"]) {
            if (!n.contains("spID")) continue;
            if (idCount == 100) break;
            if (idslist!="") idslist += ",";
            if (showOriginalLevels) idslist += n.getKey().value_or("0");
            else idslist += std::to_string(n["spID"].asInt().unwrapOr(0));
            idCount++;
        }

        auto search = GJSearchObject::create(SearchType::Type19,idslist);
        auto scene = LevelBrowserLayer::scene(search);
        switchToScene(scene);
    }

    bool init(int type) {
        if (!LevelSearchLayer::init(type)) return false;
        if (!Mod::get()->getSettingValue<bool>("show-sp-list-button")) return true;

        auto filtermenu = this->getChildByID("other-filter-menu");
        if (!filtermenu) return true;

        auto SPListButtonSprite = CircleButtonSprite::createWithSprite("sp.png"_spr);
        SPListButtonSprite->setScale(0.8f);
        auto SPListButton = CCMenuItemSpriteExtra::create(SPListButtonSprite,nullptr,this,menu_selector(SPLevelSearchLayer::onSPListButton));
        SPListButton->setID("sp-list-button"_spr);

        filtermenu->addChild(SPListButton);
        filtermenu->updateLayout();
        return true;
    }
};