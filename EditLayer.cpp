#include "EditLayer.hpp"
#include <algorithm>

using namespace geode::prelude;

EditLayer* EditLayer::create() {
	auto ret = new EditLayer();
	if (ret->init()) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}

void EditLayer::open() {
	auto scene = CCScene::create();
	scene->addChild(EditLayer::create());
	CCDirector::get()->pushScene(CCTransitionFade::create(0.4f, scene));
}

void EditLayer::addToolbarButton(CCMenu* menu, char const* text, SEL_MenuHandler cb, float x) {
	auto spr = ButtonSprite::create(text);
	spr->setScale(0.6f);
	auto btn = CCMenuItemSpriteExtra::create(spr, this, cb);
	btn->setPosition({ x, 0.f });
	menu->addChild(btn);
}

bool EditLayer::init() {
	if (!CCLayer::init()) return false;
	auto win = CCDirector::get()->getWinSize();

	this->addChild(CCLayerColor::create({ 20, 22, 40, 255 }));

	m_overlay = KeybindOverlay::create(true);
	m_overlay->onSelect = [this](int) { this->updateStatus(); };
	this->addChild(m_overlay, 1);

	auto menu = CCMenu::create();
	menu->setPosition({ 0.f, win.height - 22.f });
	this->addChild(menu, 5);

	float step = win.width / 9.f;
	float x = step;
	this->addToolbarButton(menu, "Add", menu_selector(EditLayer::onAdd), x); x += step;
	this->addToolbarButton(menu, "<", menu_selector(EditLayer::onPrev), x); x += step;
	this->addToolbarButton(menu, ">", menu_selector(EditLayer::onNext), x); x += step;
	this->addToolbarButton(menu, "-", menu_selector(EditLayer::onSmaller), x); x += step;
	this->addToolbarButton(menu, "+", menu_selector(EditLayer::onBigger), x); x += step;
	this->addToolbarButton(menu, "Del", menu_selector(EditLayer::onDelete), x); x += step;
	this->addToolbarButton(menu, "Reset", menu_selector(EditLayer::onReset), x); x += step;
	this->addToolbarButton(menu, "Back", menu_selector(EditLayer::onBack), x);

	auto hint = CCLabelBMFont::create(
		"Drag to move. Tap to select. < > changes action. +/- resizes.\nWith a keyboard connected: press a key to bind it (Esc clears).",
		"chatFont.fnt"
	);
	hint->setScale(0.7f);
	hint->setOpacity(180);
	hint->setPosition({ win.width / 2, win.height / 2 });
	this->addChild(hint, 0);

	m_status = CCLabelBMFont::create("Nothing selected", "bigFont.fnt");
	m_status->setScale(0.4f);
	m_status->setPosition({ win.width / 2, win.height - 52.f });
	this->addChild(m_status, 5);

	this->setKeypadEnabled(true);
	this->updateStatus();
	return true;
}

void EditLayer::onEnter() {
	CCLayer::onEnter();
	kb::keyCapture = [this](int key) {
		int sel = m_overlay->selected();
		auto& defs = kb::buttons();
		if (sel < 0 || sel >= static_cast<int>(defs.size())) return;
		defs[sel].key = (key == static_cast<int>(enumKeyCodes::KEY_Escape)) ? -1 : key;
		kb::save();
		m_overlay->refresh(sel);
		this->updateStatus();
	};
}

void EditLayer::onExit() {
	kb::keyCapture = nullptr;
	CCLayer::onExit();
}

void EditLayer::keyBackClicked() {
	this->onBack(nullptr);
}

void EditLayer::updateStatus() {
	int sel = m_overlay->selected();
	auto& defs = kb::buttons();
	if (sel < 0 || sel >= static_cast<int>(defs.size())) {
		m_status->setString("Nothing selected");
		return;
	}
	auto const& d = defs[sel];
	m_status->setString(fmt::format("{}  |  key: {}  |  size {:.1f}", kb::actionName(d.action), kb::keyName(d.key), d.scale).c_str());
}

void EditLayer::onAdd(CCObject*) {
	ButtonDef d;
	d.scale = 1.2f;
	kb::buttons().push_back(d);
	kb::save();
	m_overlay->rebuild();
	m_overlay->select(static_cast<int>(kb::buttons().size()) - 1);
}

void EditLayer::cycleAction(int dir) {
	int sel = m_overlay->selected();
	auto& defs = kb::buttons();
	if (sel < 0 || sel >= static_cast<int>(defs.size())) return;
	int n = static_cast<int>(KbAction::COUNT);
	int a = (static_cast<int>(defs[sel].action) + dir + n) % n;
	defs[sel].action = static_cast<KbAction>(a);
	kb::save();
	m_overlay->refresh(sel);
	this->updateStatus();
}

void EditLayer::onPrev(CCObject*) { this->cycleAction(-1); }
void EditLayer::onNext(CCObject*) { this->cycleAction(1); }

void EditLayer::changeScale(float delta) {
	int sel = m_overlay->selected();
	auto& defs = kb::buttons();
	if (sel < 0 || sel >= static_cast<int>(defs.size())) return;
	defs[sel].scale = std::clamp(defs[sel].scale + delta, 0.4f, 3.f);
	kb::save();
	m_overlay->refresh(sel);
	this->updateStatus();
}

void EditLayer::onBigger(CCObject*) { this->changeScale(0.1f); }
void EditLayer::onSmaller(CCObject*) { this->changeScale(-0.1f); }

void EditLayer::onDelete(CCObject*) {
	int sel = m_overlay->selected();
	auto& defs = kb::buttons();
	if (sel < 0 || sel >= static_cast<int>(defs.size())) return;
	defs.erase(defs.begin() + sel);
	kb::save();
	m_overlay->select(-1);
	m_overlay->rebuild();
	this->updateStatus();
}

void EditLayer::onReset(CCObject*) {
	kb::resetDefaults();
	kb::save();
	m_overlay->select(-1);
	m_overlay->rebuild();
	this->updateStatus();
}

void EditLayer::onBack(CCObject*) {
	kb::save();
	CCDirector::get()->popSceneWithTransition(0.4f, PopTransition::kPopTransitionFade);
}
