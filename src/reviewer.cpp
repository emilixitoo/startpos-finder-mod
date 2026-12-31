#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>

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
        auto pos = levelData.find(";1,31,");
        while (pos != std::string::npos) {
            spCount ++;
            pos = levelData.find(";1,31,",pos+1);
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