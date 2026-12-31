#include <Geode/Geode.hpp>
#include <Geode/modify/CCDirector.hpp>
#include <EGL/egl.h>
#include <algorithm>
#include <chrono>
#include <thread>

using namespace geode::prelude;
using Clock = std::chrono::steady_clock;

class $modify(CCDirector) {
    void drawScene() {
        static auto next = Clock::now();
        bool on = Mod::get()->getSettingValue<bool>("enabled");

        // 0 = sin V-Sync, 1 = normal. Se repite porque Android puede reiniciarlo.
        eglSwapInterval(eglGetCurrentDisplay(), on ? 0 : 1);

        if (on) {
            // Limitador propio: espera hasta que toque el siguiente frame
            auto fps = Mod::get()->getSettingValue<int64_t>("fps");
            auto step = std::chrono::nanoseconds(1'000'000'000 / fps);
            std::this_thread::sleep_until(next);
            next = std::max<Clock::time_point>(next + step, Clock::now());
        }

        CCDirector::drawScene();
    }
};
