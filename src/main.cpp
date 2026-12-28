#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(StatsPlayLayer, PlayLayer) {
    struct Fields {
        CCLabelBMFont* label = nullptr;
    };

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;

        auto label = CCLabelBMFont::create("", "bigFont.fnt");
        label->setAnchorPoint({0.f, 1.f});
        label->setPosition({40.f, CCDirector::get()->getWinSize().height - 20.f});
        label->setScale(0.3f);
        label->setOpacity(160);
        this->addChild(label, 1000);
        m_fields->label = label;
        return true;
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        if (auto label = m_fields->label) {
            auto text = fmt::format(
                "Active: {}\nParticles: {}\nMove: {}\nRotate: {}\nScale: {}",
                m_activeObjectsCount, m_particleCount,
                m_movedCountDisplay, m_rotatedCountDisplay, m_scaledCountDisplay
            );
            label->setString(text.c_str());
        }
    }
};
