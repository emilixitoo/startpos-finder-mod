#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/utils/web.hpp>

using namespace geode::prelude;

matjson::Value SPlist;

void getSPList() {
    async::spawn(
        web::WebRequest().get("https://raw.githubusercontent.com/emilixitoo/startposcopyfinder/refs/heads/main/levels.json"),
        [](web::WebResponse res) {
            SPlist = res.json().unwrapOr(matjson::Value());
            log::info("sp list obtained! {} levels found", SPlist["levels"].size());
        }
    );
}

$on_mod(Loaded) {
    getSPList();
}

class $modify(SPLevelInfoLayer,LevelInfoLayer) {
    //functions
    void onSPButton(CCObject* target) {
        auto currentLevelID = m_level->m_levelID.value();
        auto spID = SPlist["levels"][std::to_string(currentLevelID)]["spID"].asInt().unwrapOr(0);

        auto search = GJSearchObject::create(SearchType::Search,std::to_string(spID));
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