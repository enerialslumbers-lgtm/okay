#pragma once
#include <Geode/Geode.hpp>
#include <functional>
#include <map>
#include "Manager.hpp"

// The layer that draws the touch buttons and handles (multi)touch.
// edit = false: buttons trigger actions in the PlayLayer.
// edit = true : buttons can be dragged and selected (used by the editor screen).
class KeybindOverlay : public cocos2d::CCLayer {
protected:
	bool m_edit = false;
	int m_selected = -1;
	cocos2d::CCPoint m_dragOffset = {0, 0};
	std::vector<cocos2d::CCSprite*> m_nodes;
	std::map<cocos2d::CCTouch*, int> m_active;

	bool init(bool edit);
	void registerWithTouchDispatcher() override;
	void onExit() override;
	int hit(cocos2d::CCPoint const& local) const;

public:
	std::function<void(int)> onSelect = nullptr;

	static KeybindOverlay* create(bool edit);

	void rebuild();
	void refresh(size_t i);
	void select(int i);
	int selected() const { return m_selected; }

	bool ccTouchBegan(cocos2d::CCTouch* t, cocos2d::CCEvent* e) override;
	void ccTouchMoved(cocos2d::CCTouch* t, cocos2d::CCEvent* e) override;
	void ccTouchEnded(cocos2d::CCTouch* t, cocos2d::CCEvent* e) override;
	void ccTouchCancelled(cocos2d::CCTouch* t, cocos2d::CCEvent* e) override;
};
