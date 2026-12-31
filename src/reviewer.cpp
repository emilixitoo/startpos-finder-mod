#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>

using namespace geode::prelude;

class $modify(ReviewerLevelInfoLayer, LevelInfoLayer) {
    void onReviewerButton(CCObject* target) {
        MDPopup::create("StartPos", "test", "OK")->show();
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