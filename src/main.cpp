#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>

using namespace geode::prelude;

class $modify(SPLevelInfoLayer,LevelInfoLayer) {
    //functions
    void onSPButton(CCObject* target) {
        auto search = GJSearchObject::create(SearchType::Search,"153694628");
        auto scene = LevelBrowserLayer::scene(search);
        switchToScene(scene);
    }

    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) return false;

        //create sp button
        auto SPbuttonSprite = CircleButtonSprite::createWithSprite("sp.png"_spr);
        auto SPbutton = CCMenuItemSpriteExtra::create(
            SPbuttonSprite, nullptr, this, menu_selector(SPLevelInfoLayer::onSPButton)
        );

        //add sp button to the menu
        auto leftmenu = this->getChildByID("left-side-menu");
        leftmenu->addChild(SPbutton);
        leftmenu->updateLayout();
        return true;
    }
};