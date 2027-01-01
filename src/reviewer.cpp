#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/utils/base64.hpp>

using namespace geode::prelude;

class $modify(ReviewerLevelInfoLayer, LevelInfoLayer) {
    void onReviewerButton(CCObject* target) {
        std::string levelString = m_level->m_levelString;
        
        if (levelString.empty()) {
            Notification::create("The level hasn't downloaded yet",NotificationIcon::Warning)->show();
            return;
        }

        std::string levelData = ZipUtils::decompressString(levelString,false,0);

        int spCount = 0;
        for (auto& object : utils::string::split(levelData,";")) {
            if (!object.starts_with("1,31,")) continue;

            bool online = false;
            std::string name = "";
            auto values = utils::string::split(object,",");
            for (size_t i=0; i+1 < values.size(); i+=2) {
                if (values[i] == "kA50") online = values[i+1] == "1";
                if (values[i] == "kA53") name = utils::base64::decodeString(values[i+1],utils::base64::Base64Variant::Normal).unwrapOr("");
            }

            log::info("name: '{}' online: {}",name,online);
            spCount ++;
        }

        MDPopup::create("StartPos", fmt::format("This level has {} StartPos", spCount), "OK")->show();
    }

    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level,challenge)) return false;
        if (!Mod::get()->getSettingValue<bool>("reviewer-mode")) return true;

        auto leftmenu = this->getChildByID("left-side-menu");
        if (!leftmenu) return true;

        auto reviewerSprite = CCSprite::createWithSpriteFrameName("sideBtn_config_001.png");
        auto reviewerButton = CCMenuItemSpriteExtra::create(reviewerSprite,nullptr,this,menu_selector(ReviewerLevelInfoLayer::onReviewerButton));
        reviewerButton->setID("review-button"_spr);

        leftmenu->addChild(reviewerButton);
        leftmenu->updateLayout();
        return true;
    }
};