#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/RingObject.hpp>
#include <Geode/modify/DashRingObject.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

class $modify(DummyOrbsPlayer, PlayerObject) {
    void addToTouchedRings(RingObject* object) {
        if (Mod::get()->getSettingValue<bool>("enable-dummy-orbs")) {
            return;
        }
        PlayerObject::addToTouchedRings(object);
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

        auto toggle = CCMenuItemToggler::createWithStandardSprites(
            this,
            menu_selector(DummyOrbsPauseLayer::onToggleDummyOrbs),
            0.7f
        );

        bool isEnabled = Mod::get()->getSettingValue<bool>("enable-dummy-orbs");
        toggle->toggle(isEnabled);

        auto label = CCLabelBMFont::create("Dummy Orbs", "bigFont.fnt");
        label->setScale(0.35f);

        auto container = CCMenu::create();
        container->setContentSize({ 110.f, 30.f });
        container->setPosition({ 75.f, 45.f });
        container->setTouchPriority(-500);

        toggle->setPosition({ 15.f, 15.f });
        label->setPosition({ 68.f, 15.f });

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
