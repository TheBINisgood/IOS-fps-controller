#include <Geode/Geode.hpp>
#include <algorithm>
#include <cstdint>

using namespace geode::prelude;

namespace {
constexpr int64_t kMinFPS = 30;
constexpr int64_t kMaxFPS = 240;

int64_t configuredFPS() {
    const auto value = Mod::get()->getSettingValue<int64_t>("fps-limit");
    return std::clamp(value, kMinFPS, kMaxFPS);
}

void applyFPS() {
    auto* director = CCDirector::sharedDirector();
    if (!director) {
        log::warn("FPS Controller: CCDirector is not ready; skipping setting application.");
        return;
    }

    const auto fps = configuredFPS();
    director->setAnimationInterval(1.0 / static_cast<double>(fps));
    log::info("FPS Controller applied requested limit: {} FPS", fps);
}
} // namespace

$execute {
    // Apply the persisted value once the mod is loaded.
    applyFPS();

    // Geode v6 requires an explicit setting type for this listener.
    listenForSettingChanges<int64_t>("fps-limit", [](int64_t) {
        applyFPS();
    });
}
