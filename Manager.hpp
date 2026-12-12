#pragma once
#include <Geode/Geode.hpp>
#include <functional>
#include <vector>

enum class KbAction : int {
	Jump1 = 0,
	Jump2,
	Left1,
	Right1,
	Left2,
	Right2,
	Pause,
	PlaceCheckpoint,
	RemoveCheckpoint,
	COUNT
};

struct ButtonDef {
	KbAction action = KbAction::Jump1;
	float x = 0.5f;      // normalized 0..1 of screen width
	float y = 0.5f;      // normalized 0..1 of screen height
	float scale = 1.f;
	int key = -1;        // cocos enumKeyCodes value, -1 = none
};

namespace kb {
	const char* actionName(KbAction a);
	const char* actionShort(KbAction a);
	std::string keyName(int key);

	std::vector<ButtonDef>& buttons();
	void save();
	void resetDefaults();
	void resetHeld();

	// press (down=true) or release (down=false) an action inside the current PlayLayer
	void trigger(KbAction a, bool down);

	// when set, the keyboard hook sends the next pressed key here instead of playing
	extern std::function<void(int)> keyCapture;
}
