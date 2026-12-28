#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/ui/GeodeUI.hpp>

using namespace geode::prelude;

static bool on(char const* key) {
    return Mod::get()->getSettingValue<bool>(key);
}

class $modify(StatsPlayLayer, PlayLayer) {
    struct Fields {
        CCLabelBMFont* label = nullptr;
    };

    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;

        auto label = CCLabelBMFont::create("", "bigFont.fnt");
        label->setAnchorPoint({0.f, 1.f});
        label->setOpacity(160);
        this->addChild(label, 1000);
        m_fields->label = label;
        return true;
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        auto label = m_fields->label;
        if (!label) return;

        label->setVisible(on("show"));
        if (!label->isVisible()) return;

        std::string text;
        auto line = [&](char const* key, char const* name, int value) {
            if (on(key)) text += fmt::format("{}: {}\n", name, value);
        };
        auto area = [&](char const* key, char const* name, int value, int total) {
            if (on(key)) text += fmt::format("{}: {} / {}\n", name, value, total);
        };

        line("active", "Active", m_activeObjectsCount);
        line("particles", "Particles", m_particleCount);
        line("particlec", "ParticleC", m_customParticleCount);

        if (on("move") || on("rotate") || on("scale-count") || on("follow")) {
            text += "-- Perf --\n";
        }
        line("move", "Move", m_movedCountDisplay);
        line("rotate", "Rotate", m_rotatedCountDisplay);
        line("scale-count", "Scale", m_scaledCountDisplay);
        line("follow", "Follow", m_followedCountDisplay);

        if (on("area-move") || on("area-rotate") || on("area-scale") || on("area-colop")) {
            text += "-- Area --\n";
        }
        area("area-move", "Move", m_areaMovedCountDisplay, m_areaMovedCountTotalDisplay);
        area("area-rotate", "Rotate", m_areaRotatedCountDisplay, m_areaRotatedCountTotalDisplay);
        area("area-scale", "Scale", m_areaScaledCountDisplay, m_areaScaledCountTotalDisplay);
        area("area-colop", "ColOp", m_areaColorCountDisplay, m_areaColorCountTotalDisplay);

        float x = static_cast<float>(Mod::get()->getSettingValue<double>("pos-x"));
        float scale = static_cast<float>(Mod::get()->getSettingValue<double>("scale"));
        label->setPosition({x, CCDirector::get()->getWinSize().height - 10.f});
        label->setScale(scale);
        label->setString(text.c_str());
    }
};

class $modify(StatsPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto menu = this->getChildByID("left-button-menu");
        if (!menu) return;

        auto sprite = ButtonSprite::create("TS");
        sprite->setScale(0.6f);
        auto button = CCMenuItemSpriteExtra::create(
            sprite, this, menu_selector(StatsPauseLayer::onStats)
        );
        button->setID("tiny-stats-button"_spr);
        menu->addChild(button);
        menu->updateLayout();
    }

    void onStats(CCObject*) {
        openSettingsPopup(Mod::get());
    }
};
