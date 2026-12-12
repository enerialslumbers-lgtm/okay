#pragma once
#include <Geode/Geode.hpp>
#include "Overlay.hpp"

class EditLayer : public cocos2d::CCLayer {
protected:
	KeybindOverlay* m_overlay = nullptr;
	cocos2d::CCLabelBMFont* m_status = nullptr;

	bool init() override;
	void onEnter() override;
	void onExit() override;
	void keyBackClicked() override;
	void updateStatus();
	void addToolbarButton(cocos2d::CCMenu* menu, char const* text, cocos2d::SEL_MenuHandler cb, float x);

	void onAdd(cocos2d::CCObject*);
	void onPrev(cocos2d::CCObject*);
	void onNext(cocos2d::CCObject*);
	void onBigger(cocos2d::CCObject*);
	void onSmaller(cocos2d::CCObject*);
	void onDelete(cocos2d::CCObject*);
	void onReset(cocos2d::CCObject*);
	void onBack(cocos2d::CCObject*);
	void cycleAction(int dir);
	void changeScale(float delta);

public:
	static EditLayer* create();
	static void open();
};
