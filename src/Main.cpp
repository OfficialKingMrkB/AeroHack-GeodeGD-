#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/ui/GeodeUI.hpp>

using namespace geode::prelude;

class $modify(AeroPlayLayer, PlayLayer) {
    struct Fields {
        bool m_cheatedThisAttempt = false;
    };

    void resetLevel() {
        PlayLayer::resetLevel();
        m_fields->m_cheatedThisAttempt = false;
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        if (Mod::get()->getSettingValue<bool>("noclip") && object != m_anticheatSpike) {
            return;
        }
        PlayLayer::destroyPlayer(player, object);
    }

    void startMusic() {
        if (Mod::get()->getSettingValue<bool>("practice-music") && m_isPracticeMode) {
            m_isPracticeMode = false;
            PlayLayer::startMusic();
            m_isPracticeMode = true;
            return;
        }
        PlayLayer::startMusic();
    }

    void update(float dt) {
        bool noclip = Mod::get()->getSettingValue<bool>("noclip");
        float speed = static_cast<float>(Mod::get()->getSettingValue<double>("speedhack"));
        if (speed <= 0.0f) speed = 1.0f;

        if (noclip || speed != 1.0f) {
            m_fields->m_cheatedThisAttempt = true;
        }

        CCDirector::sharedDirector()->getScheduler()->setTimeScale(speed);
        PlayLayer::update(dt);
    }

    void levelComplete() {
        if (m_fields->m_cheatedThisAttempt) {
            this->onQuit();
            FLAlertLayer::create(
                "AeroHack Safe Mode",
                "Completion blocked because cheats were active during this attempt.",
                "OK"
            )->show();
            return;
        }
        PlayLayer::levelComplete();
    }

    void onQuit() {
        CCDirector::sharedDirector()->getScheduler()->setTimeScale(1.0f);
        PlayLayer::onQuit();
    }
};

class $modify(AeroPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto sprite = CCSprite::createWithSpriteFrameName("GJ_optionsBtn_001.png");
        sprite->setScale(0.75f);

        auto btn = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(AeroPauseLayer::onAeroHackBtn)
        );

        if (auto menu = this->getChildByID("right-button-menu")) {
            menu->addChild(btn);
            menu->updateLayout();
        }
    }

    void onAeroHackBtn(CCObject*) {
        openSettingsPopup(Mod::get());
    }
};
