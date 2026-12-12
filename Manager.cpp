#include "Manager.hpp"
#include <Geode/modify/PlayLayer.hpp>
#include <array>
#include <sstream>

using namespace geode::prelude;

namespace kb {

static std::vector<ButtonDef> g_buttons;
static bool g_loaded = false;
static std::array<int, static_cast<size_t>(KbAction::COUNT)> g_held{};

std::function<void(int)> keyCapture = nullptr;

const char* actionName(KbAction a) {
	switch (a) {
		case KbAction::Jump1: return "Jump (P1)";
		case KbAction::Jump2: return "Jump (P2)";
		case KbAction::Left1: return "Left (P1)";
		case KbAction::Right1: return "Right (P1)";
		case KbAction::Left2: return "Left (P2)";
		case KbAction::Right2: return "Right (P2)";
		case KbAction::Pause: return "Pause";
		case KbAction::PlaceCheckpoint: return "Place Checkpoint";
		case KbAction::RemoveCheckpoint: return "Remove Checkpoint";
		default: return "?";
	}
}

const char* actionShort(KbAction a) {
	switch (a) {
		case KbAction::Jump1: return "J1";
		case KbAction::Jump2: return "J2";
		case KbAction::Left1: return "L1";
		case KbAction::Right1: return "R1";
		case KbAction::Left2: return "L2";
		case KbAction::Right2: return "R2";
		case KbAction::Pause: return "||";
		case KbAction::PlaceCheckpoint: return "+CP";
		case KbAction::RemoveCheckpoint: return "-CP";
		default: return "?";
	}
}

std::string keyName(int key) {
	if (key < 0) return "none";
	auto name = CCDirector::get()->getKeyboardDispatcher()->keyToString(static_cast<enumKeyCodes>(key));
	return name ? name : "?";
}

void resetDefaults() {
	g_buttons.clear();
	ButtonDef j1; j1.action = KbAction::Jump1; j1.x = 0.90f; j1.y = 0.25f; j1.scale = 1.5f; j1.key = 33; // Page Up
	ButtonDef j2; j2.action = KbAction::Jump2; j2.x = 0.10f; j2.y = 0.25f; j2.scale = 1.5f; j2.key = 34; // Page Down
	g_buttons.push_back(j1);
	g_buttons.push_back(j2);
}

static void load() {
	if (g_loaded) return;
	g_loaded = true;
	g_buttons.clear();

	if (Mod::get()->getSavedValue<int>("layout-version", 0) != 2) {
		resetDefaults();
		save();
		return;
	}

	auto s = Mod::get()->getSavedValue<std::string>("layout", "");
	if (s.empty()) { resetDefaults(); return; }
	if (s == "none") return;

	std::stringstream ss(s);
	std::string item;
	while (std::getline(ss, item, ';')) {
		if (item.empty()) continue;
		std::stringstream is(item);
		std::string f[5];
		int n = 0;
		std::string t;
		while (n < 5 && std::getline(is, t, ',')) f[n++] = t;
		if (n < 5) continue;
		try {
			ButtonDef d;
			int a = std::stoi(f[0]);
			if (a < 0 || a >= static_cast<int>(KbAction::COUNT)) continue;
			d.action = static_cast<KbAction>(a);
			d.x = std::stof(f[1]);
			d.y = std::stof(f[2]);
			d.scale = std::stof(f[3]);
			d.key = std::stoi(f[4]);
			g_buttons.push_back(d);
		} catch (...) {}
	}
}

std::vector<ButtonDef>& buttons() {
	load();
	return g_buttons;
}

void save() {
	load();
	if (g_buttons.empty()) {
		Mod::get()->setSavedValue<std::string>("layout", "none");
		Mod::get()->setSavedValue<int>("layout-version", 2);
		return;
	}
	std::string out;
	for (auto const& b : g_buttons) {
		out += fmt::format("{},{:.4f},{:.4f},{:.3f},{};", static_cast<int>(b.action), b.x, b.y, b.scale, b.key);
	}
	Mod::get()->setSavedValue<std::string>("layout", out);
	Mod::get()->setSavedValue<int>("layout-version", 2);
}

void resetHeld() {
	g_held.fill(0);
}

void trigger(KbAction a, bool down) {
	auto pl = PlayLayer::get();
	if (!pl) return;

	auto idx = static_cast<size_t>(a);
	if (down) {
		if (g_held[idx]++ > 0) return;
	} else {
		if (g_held[idx] <= 0) return;
		if (--g_held[idx] > 0) return;
	}

	bool dual = pl->m_gameState.m_isDualMode;

	switch (a) {
		case KbAction::Jump1:
			if (down) pl->pushButton(PlayerButton::Jump, false); else pl->releaseButton(PlayerButton::Jump, false);
			break;
		case KbAction::Left1:
			if (down) pl->pushButton(PlayerButton::Left, false); else pl->releaseButton(PlayerButton::Left, false);
			break;
		case KbAction::Right1:
			if (down) pl->pushButton(PlayerButton::Right, false); else pl->releaseButton(PlayerButton::Right, false);
			break;
		case KbAction::Jump2:
			if (!dual) break;
			if (down) pl->pushButton(PlayerButton::Jump, true); else pl->releaseButton(PlayerButton::Jump, true);
			break;
		case KbAction::Left2:
			if (!dual) break;
			if (down) pl->pushButton(PlayerButton::Left, true); else pl->releaseButton(PlayerButton::Left, true);
			break;
		case KbAction::Right2:
			if (!dual) break;
			if (down) pl->pushButton(PlayerButton::Right, true); else pl->releaseButton(PlayerButton::Right, true);
			break;
		case KbAction::Pause:
			if (down) pl->pauseGame(true);
			break;
		case KbAction::PlaceCheckpoint:
			if (down && pl->m_isPracticeMode && pl->m_uiLayer) pl->m_uiLayer->onCheck(nullptr);
			break;
		case KbAction::RemoveCheckpoint:
			if (down && pl->m_isPracticeMode && pl->m_uiLayer) pl->m_uiLayer->onDeleteCheck(nullptr);
			break;
		default: break;
	}
}

} // namespace kb
