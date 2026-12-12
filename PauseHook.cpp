#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include "EditLayer.hpp"

using namespace geode::prelude;

// Adds a KB button (bottom-right) to the pause menu that opens the editor.
class $modify(KbPauseLayer, PauseLayer) {
	void customSetup() {
		PauseLayer::customSetup();

		auto label = CCLabelBMFont::create("KB", "bigFont.fnt");
		auto spr = CircleButtonSprite::create(label);
		spr->setScale(0.7f);
		auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(KbPauseLayer::onKeybinds));
		btn->setID("keybinds-button"_spr);

		auto win = CCDirector::get()->getWinSize();
		auto menu = CCMenu::create();
		menu->setPosition({ win.width - 35.f, 35.f });
		menu->addChild(btn);
		this->addChild(menu, 10);
	}

	void onKeybinds(CCObject*) {
		EditLayer::open();
	}
};
