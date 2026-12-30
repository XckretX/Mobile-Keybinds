#include <Geode/Geode.hpp>
#include <Geode/modify/UILayer.hpp>

using namespace geode::prelude;

struct $modify(UILayer) {
    bool init(GJBaseGameLayer* layer) {
        if (!UILayer::init(layer))
            return false;

        geode::Loader::get()->queueInMainThread([this, self = Ref(this)] {
            auto baseLayer = GJBaseGameLayer::get();
            if (!baseLayer) return;

            baseLayer->addEventListener(
                KeybindSettingPressedEventV3(Mod::get(), "jump-p1"),
                [](Keybind const&, bool down, bool repeat, double timestamp) {
                    if (repeat) return ListenerResult::Propagate;

                    GJBaseGameLayer::get()->queueButton(1, down, false, timestamp);
                    return ListenerResult::Stop;
                }
            );

            baseLayer->addEventListener(
                KeybindSettingPressedEventV3(Mod::get(), "jump-p2"),
                [](Keybind const&, bool down, bool repeat, double timestamp) {
                    if (repeat) return ListenerResult::Propagate;

                    GJBaseGameLayer::get()->queueButton(1, down, true, timestamp);
                    return ListenerResult::Stop;
                }
            );
        });

        return true;
    }
};