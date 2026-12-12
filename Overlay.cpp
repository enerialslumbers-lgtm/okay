#include "Overlay.hpp"
#include <Geode/binding/PauseLayer.hpp>
#include <algorithm>

using namespace geode::prelude;

static ccColor3B tintFor(KbAction a) {
	switch (a) {
		case KbAction::Jump1: return {255, 255, 255};
		case KbAction::Jump2: return {120, 220, 255};
		case KbAction::Left1:
		case KbAction::Right1: return {150, 255, 150};
		case KbAction::Left2:
		case KbAction::Right2: return {200, 150, 255};
		case KbAction::Pause: return {255, 220, 120};
		default: return {255, 150, 150};
	}
}

KeybindOverlay* KeybindOverlay::create(bool edit) {
	auto ret = new KeybindOverlay();
	if (ret->init(edit)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}

bool KeybindOverlay::init(bool edit) {
	if (!CCLayer::init()) return false;
	m_edit = edit;
	this->setTouchEnabled(true);
	this->rebuild();
	return true;
}

void KeybindOverlay::registerWithTouchDispatcher() {
	CCTouchDispatcher::get()->addTargetedDelegate(this, -500, true);
}

void KeybindOverlay::onExit() {
	if (!m_edit) {
		for (auto& [touch, idx] : m_active) {
			if (idx >= 0 && idx < static_cast<int>(kb::buttons().size())) {
				kb::trigger(kb::buttons()[idx].action, false);
			}
		}
	}
	m_active.clear();
	CCLayer::onExit();
}

void KeybindOverlay::rebuild() {
	for (auto n : m_nodes) n->removeFromParent();
	m_nodes.clear();
	m_active.clear();

	auto& defs = kb::buttons();
	for (size_t i = 0; i < defs.size(); i++) {
		auto spr = CCSprite::createWithSpriteFrameName("GJ_button_01.png");
		if (!spr) continue;

		auto lbl = CCLabelBMFont::create("", "bigFont.fnt");
		lbl->setTag(1);
		lbl->setPosition(spr->getContentSize() / 2);
		spr->addChild(lbl);

		auto keyLbl = CCLabelBMFont::create("", "chatFont.fnt");
		keyLbl->setTag(2);
		keyLbl->setScale(0.9f);
		keyLbl->setPosition({ spr->getContentSize().width / 2, -8.f });
		spr->addChild(keyLbl);

		this->addChild(spr);
		m_nodes.push_back(spr);
		this->refresh(i);
	}
}

void KeybindOverlay::refresh(size_t i) {
	auto& defs = kb::buttons();
	if (i >= defs.size() || i >= m_nodes.size()) return;
	auto const& d = defs[i];
	auto spr = m_nodes[i];
	auto win = CCDirector::get()->getWinSize();

	spr->setPosition({ d.x * win.width, d.y * win.height });
	float gs = m_edit ? 1.f : static_cast<float>(Mod::get()->getSettingValue<double>("scale"));
	spr->setScale(d.scale * gs);

	GLubyte op = m_edit ? 220 : static_cast<GLubyte>(std::clamp<int64_t>(Mod::get()->getSettingValue<int64_t>("opacity"), 10, 255));
	spr->setOpacity(op);
	spr->setColor(m_edit && static_cast<int>(i) == m_selected ? ccColor3B{255, 255, 0} : tintFor(d.action));

	if (auto lbl = typeinfo_cast<CCLabelBMFont*>(spr->getChildByTag(1))) {
		lbl->setString(kb::actionShort(d.action));
		lbl->limitLabelWidth(spr->getContentSize().width * 0.8f, 0.7f, 0.1f);
		lbl->setOpacity(op);
	}
	if (auto keyLbl = typeinfo_cast<CCLabelBMFont*>(spr->getChildByTag(2))) {
		keyLbl->setString(m_edit && d.key >= 0 ? kb::keyName(d.key).c_str() : "");
	}
}

void KeybindOverlay::select(int i) {
	int old = m_selected;
	m_selected = i;
	if (old >= 0) this->refresh(old);
	if (i >= 0) this->refresh(i);
	if (onSelect) onSelect(i);
}

int KeybindOverlay::hit(CCPoint const& local) const {
	for (int i = static_cast<int>(m_nodes.size()) - 1; i >= 0; i--) {
		if (m_nodes[i]->boundingBox().containsPoint(local)) return i;
	}
	return -1;
}

bool KeybindOverlay::ccTouchBegan(CCTouch* t, CCEvent*) {
	if (!m_edit) {
		// don't steal touches while the pause menu is open
		auto scene = CCScene::get();
		if (scene && scene->getChildByType<PauseLayer>(0)) return false;
	}

	auto p = this->convertToNodeSpace(t->getLocation());
	int i = this->hit(p);
	if (i < 0) return false;

	m_active[t] = i;
	if (m_edit) {
		this->select(i);
		m_dragOffset = m_nodes[i]->getPosition() - p;
	} else {
		kb::trigger(kb::buttons()[i].action, true);
		m_nodes[i]->setColor({140, 140, 140});
	}
	return true;
}

void KeybindOverlay::ccTouchMoved(CCTouch* t, CCEvent*) {
	if (!m_edit) return;
	auto it = m_active.find(t);
	if (it == m_active.end()) return;
	int i = it->second;
	if (i < 0 || i >= static_cast<int>(kb::buttons().size())) return;

	auto win = CCDirector::get()->getWinSize();
	auto p = this->convertToNodeSpace(t->getLocation()) + m_dragOffset;
	p.x = std::clamp(p.x, 0.f, win.width);
	p.y = std::clamp(p.y, 0.f, win.height);

	auto& d = kb::buttons()[i];
	d.x = p.x / win.width;
	d.y = p.y / win.height;
	this->refresh(i);
}

void KeybindOverlay::ccTouchEnded(CCTouch* t, CCEvent*) {
	auto it = m_active.find(t);
	if (it == m_active.end()) return;
	int i = it->second;
	m_active.erase(it);
	if (i < 0 || i >= static_cast<int>(kb::buttons().size())) return;

	if (m_edit) {
		kb::save();
	} else {
		kb::trigger(kb::buttons()[i].action, false);
		this->refresh(i);
	}
}

void KeybindOverlay::ccTouchCancelled(CCTouch* t, CCEvent* e) {
	this->ccTouchEnded(t, e);
}
