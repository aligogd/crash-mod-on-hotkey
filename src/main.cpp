#include <Geode/Geode.hpp>
#include <Geode/modify/CCKeyboardDispatcher.hpp>
#include <cstdlib>
#include <string>

using namespace geode::prelude;

namespace {
    cocos2d::enumKeyCodes parseKey(const std::string& raw) {
        if (raw == "F10") return cocos2d::KEY_F10;
        if (raw == "K") return cocos2d::KEY_K;
        return cocos2d::KEY_F9;
    }
}

class $modify(MyKeyboardDispatcher, CCKeyboardDispatcher) {
    bool dispatchKeyboardMSG(cocos2d::enumKeyCodes key, bool down, bool isRepeat) {
        auto mod = Mod::get();
        if (down && !isRepeat && mod->getSettingValue<bool>("enabled")) {
            auto configured = mod->getSettingValue<std::string>("trigger-key");
            if (key == parseKey(configured)) {
                log::warn("Panic key triggered: {}", configured);

                if (mod->getSettingValue<bool>("hard-crash")) {
                    volatile int* ptr = nullptr;
                    *ptr = 1;
                } else {
                    std::abort();
                }
            }
        }
        return CCKeyboardDispatcher::dispatchKeyboardMSG(key, down, isRepeat);
    }
};
