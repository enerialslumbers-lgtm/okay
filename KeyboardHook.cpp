#include <Geode/Geode.hpp>
#include <Geode/modify/CCKeyboardDispatcher.hpp>
#include "Manager.hpp"

using namespace geode::prelude;

class $modify(KbKeyboard, CCKeyboardDispatcher) {
	bool dispatchKeyboardMSG(enumKeyCodes key, bool down, bool repeat, double timestamp) {
		// editor is waiting for a key to bind
		if (kb::keyCapture) {
			if (down && !repeat) {
				auto cb = kb::keyCapture;
				cb(static_cast<int>(key));
			}
			return true;
		}

		if (!repeat && PlayLayer::get() && Mod::get()->getSettingValue<bool>("enabled")) {
			// ignore new presses while the pause menu is open, but always allow releases
			bool paused = down && CCScene::get() && CCScene::get()->getChildByType<PauseLayer>(0);
			if (!paused) {
				for (auto const& b : kb::buttons()) {
					if (b.key == static_cast<int>(key)) kb::trigger(b.action, down);
				}
			}
		}
		return CCKeyboardDispatcher::dispatchKeyboardMSG(key, down, repeat, timestamp);
	}
};
