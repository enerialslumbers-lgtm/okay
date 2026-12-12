#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/UILayer.hpp>
#include "Manager.hpp"
#include "Overlay.hpp"
#include "EditLayer.hpp"

using namespace geode::prelude;

// The HUD layer (UILayer) is created while a level loads. Adding the buttons here
// (instead of in PlayLayer::init, where the HUD may not exist yet) makes sure they show up.
class $modify(KbUILayer, UILayer) {
	bool init(GJBaseGameLayer* layer) {
		if (!UILayer::init(layer)) return false;

		if (typeinfo_cast<PlayLayer*>(layer)) {
			kb::resetHeld();
			if (Mod::get()->getSettingValue<bool>("enabled")) {
				if (auto overlay = KeybindOverlay::create(false)) {
					overlay->setID("overlay"_spr);
					this->addChild(overlay, 1000);
					log::info("Mobile Keybinds: overlay added with {} button(s)", kb::buttons().size());
				}
			}
		}
		return true;
	}
};

// Adds the "KB" button to the main menu that opens the editor.
class $modify(KbMenuLayer, MenuLayer) {
	bool init() {
		if (!MenuLayer::init()) return false;

		auto label = CCLabelBMFont::create("KB", "bigFont.fnt");
		auto spr = CircleButtonSprite::create(label);
		auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(KbMenuLayer::onOpenKeybinds));
		btn->setID("keybinds-button"_spr);

		if (auto menu = typeinfo_cast<CCMenu*>(this->getChildByID("bottom-menu"))) {
			menu->addChild(btn);
			menu->updateLayout();
		} else {
			auto win = CCDirector::get()->getWinSize();
			auto m = CCMenu::create();
			m->setPosition({ win.width - 30.f, 30.f });
			m->addChild(btn);
			this->addChild(m);
		}
		log::info("Mobile Keybinds: main menu button added");
		return true;
	}

	void onOpenKeybinds(CCObject*) {
		EditLayer::open();
	}
};
