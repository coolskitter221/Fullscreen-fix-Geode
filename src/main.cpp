#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <algorithm>

using namespace geode::prelude;

class $modify(FSFixPlayLayer, PlayLayer) {
    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        if (!Mod::get()->getSettingValue<bool>("auto")) {
            this->setScale(1.f);
            return;
        }

        float zoom = m_objectLayer->getScale();
        float maxScale = static_cast<float>(
            Mod::get()->getSettingValue<double>("max-scale"));

        float fix = 1.f;
        if (zoom > 0.05f && zoom < 1.f) {
            fix = std::min(1.f / zoom, maxScale);
        }

        auto win = CCDirector::get()->getWinSize();
        this->setAnchorPoint({0.5f, 0.5f});
        this->setPosition({win.width / 2.f, win.height / 2.f});
        this->setScale(fix);
    }
};
