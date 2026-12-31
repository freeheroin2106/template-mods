#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/RingObject.hpp>
#include <Geode/modify/DashRingObject.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

class $modify(DummyOrbsPlayer, PlayerObject) {
    void ringJump(RingObject* ring, bool p1) {
        if (Mod::get()->getSettingValue<bool>("enable-dummy-orbs")) {
            return;
        }
        PlayerObject::ringJump(ring, p1);
    }
};

class $modify(DummyRingObject, RingObject) {
    void activatedByPlayer(PlayerObject* player) {
        if (Mod::get()->getSettingValue<bool>("enable-dummy-orbs")) {
            return;
        }
        RingObject::activatedByPlayer(player);
    }
};

class $modify(DummyDashRingObject, DashRingObject) {
    void activatedByPlayer(PlayerObject* player) {
        if (Mod::get()->getSettingValue<bool>("enable-dummy-orbs")) {
            return;
        }
        DashRingObject::activatedByPlayer(player);
    }
};

class $modify(DummyOrbsPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto toggle = CCMenuItemToggler::createWithStandardSprites(
            this,
            menu_selector(DummyOrbsPauseLayer::onToggleDummyOrbs),
            0.7f
        );

        bool isEnabled = Mod::get()->getSettingValue<bool>("enable-dummy-orbs");
        toggle->toggle(isEnabled);

        auto label = CCLabelBMFont::create("PLACEBO ORBS", "bigFont.fnt");
        label->setScale(0.25f);

        auto container = CCMenu::create();
        container->setContentSize({ 80.f, 45.f });
        container->setPosition({ winSize.width - 85.f, 30.f });
        container->setTouchPriority(-500);

        toggle->setPosition({ 40.f, 14.f });
        label->setPosition({ 40.f, 35.f });

        container->addChild(toggle);
        container->addChild(label);

        this->addChild(container);
    }

    void onToggleDummyOrbs(CCObject* sender) {
        auto toggle = static_cast<CCMenuItemToggler*>(sender);
        bool newState = !toggle->isToggled();
        Mod::get()->setSettingValue<bool>("enable-dummy-orbs", newState);
    }
};
