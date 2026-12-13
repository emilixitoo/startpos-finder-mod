#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>

using namespace geode::prelude;

class $modify(SPLevelInfoLayer,LevelInfoLayer) {
    //funciones
    void onSPButton(CCObject* target) {
        FLAlertLayer::create(
            "test",
            "ola",
            "ok"
        )->show();
    }

    //init
    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) return false;

        auto SPbuttonSprite = CircleButtonSprite::createWithSprite("sp.png"_spr);
        auto SPbutton = CCMenuItemSpriteExtra::create(
            SPbuttonSprite, nullptr, this, menu_selector(SPLevelInfoLayer::onSPButton)
        );

        auto leftmenu = this->getChildByID("left-side-menu");
        leftmenu->addChild(SPbutton);
        leftmenu->updateLayout();
        return true;
    }
};