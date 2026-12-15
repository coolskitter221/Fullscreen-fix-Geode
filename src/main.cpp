#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <algorithm>
#include <cmath>

using namespace geode::prelude;

class $modify(FSFixPlayLayer, PlayLayer) {
    struct Fields {
        float current = 1.f;
    };

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        // Target scale dihitung ulang tiap frame dari zoom level saat ini
        float target = 1.f;
        if (Mod::get()->getSettingValue<bool>("auto")) {
            float zoom = m_objectLayer->getScale();
            if (zoom > 0.05f && zoom < 1.f) {
                float maxScale = static_cast<float>(
                    Mod::get()->getSettingValue<double>("max-scale"));
                target = std::min(1.f / zoom, maxScale);
            }
        }

        // Transisi halus, tidak patah saat zoom berubah
        auto& cur = m_fields->current;
        cur += (target - cur) * std::min(1.f, dt * 12.f);
        if (std::abs(target - cur) < 0.001f) cur = target;

        // Ukuran layar dibaca tiap frame, jadi otomatis ikut kalau
        // window di-resize atau rasio layar beda
        auto win = CCDirector::get()->getWinSize();
        this->setScale(cur);
        this->setPosition({
            win.width * (1.f - cur) / 2.f,
            win.height * (1.f - cur) / 2.f
        });
    }
};
