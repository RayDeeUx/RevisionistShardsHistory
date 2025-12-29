#include "StopFuckingAskingForThisTypeOfMod.hpp"

using namespace geode::prelude;

StopFuckingAskingForThisTypeOfMod* StopFuckingAskingForThisTypeOfMod::create() {
	StopFuckingAskingForThisTypeOfMod* ret = new StopFuckingAskingForThisTypeOfMod();
	if (ret->initAnchored(420.f, 300.f, "GJ_square02.png")) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}

CCNode* StopFuckingAskingForThisTypeOfMod::createRow(const SpecialRewardItem type) {
	const auto underlyingType = fmt::underlying(type);
	CCNode* row = CCNode::create();
	row->setContentSize({167.5f, 30.f});
	row->setAnchorPoint({0.f, .5f});

	CCSprite* theDamnSprite = CCSprite::createWithSpriteFrameName(enumToSprite(type));
	CCNode* containerNode = CCNode::create();
	containerNode->setContentSize({30.f, 30.f});
	containerNode->setAnchorPoint({.5f, .5f});
	containerNode->addChildAtPosition(theDamnSprite, Anchor::Center);
	containerNode->setLayout(RowLayout::create()->setDefaultScaleLimits(.0001, .75f));

	containerNode->setID(geode::utils::string::toLower(fmt::format("{}-sprite-container-node"_spr, underlyingType)));
	theDamnSprite->setID(geode::utils::string::toLower(fmt::format("{}-sprite"_spr, underlyingType)));

	geode::TextInput* textInput = geode::TextInput::create(167.5f / 2.f, "Amount");
	textInput->setCommonFilter(geode::CommonFilter::Uint);
	textInput->setMaxCharCount(0);
	textInput->setID(geode::utils::string::toLower(fmt::format("{}-input-node"_spr, underlyingType)));
	this->m_enumToInputNode[type] = textInput;

	row->addChild(containerNode);
	row->addChild(textInput);

	row->setLayout(RowLayout::create()->setGap(5.f)->setAxisAlignment(AxisAlignment::Center)->setAutoScale(true));
	row->setID(geode::utils::string::toLower(fmt::format("{}-row"_spr, underlyingType)));

	return row;
}

CCNode* StopFuckingAskingForThisTypeOfMod::createColumn() {
	CCNode* ret = CCNode::create();
	ret->setContentSize({167.5f, 270.f});
	ret->setAnchorPoint({.5f, .0f});
	ret->setLayout(ColumnLayout::create()->setGap(5.f)->setAxisAlignment(AxisAlignment::End)->setAutoScale(true)->setAxisReverse(true));
	return ret;
}

bool StopFuckingAskingForThisTypeOfMod::setup() {
	this->setUserObject("user95401.scrollbar_everywhere/scrollbar", CCBool::create(true)); // fuck off, user95401.
	this->m_noElasticity = true;
	this->setTitle("You wanna cheat in this game? SHAME ON YOU! >:(");
	this->m_title->setID("cheaters-get-banned-popup-title"_spr);

	CCNode* columnOne = StopFuckingAskingForThisTypeOfMod::createColumn();
	for (const SpecialRewardItem s : columnOneRewards) columnOne->addChild(StopFuckingAskingForThisTypeOfMod::createRow(s));
	columnOne->updateLayout();
	columnOne->setID("left-column"_spr);

	CCNode* columnTwo = StopFuckingAskingForThisTypeOfMod::createColumn();
	for (const SpecialRewardItem s : columnTwoRewards) columnTwo->addChild(StopFuckingAskingForThisTypeOfMod::createRow(s));
	columnTwo->updateLayout();
	columnTwo->setID("right-column"_spr);

	CCNode* container = CCNode::create();
	container->setContentSize(this->getContentSize() * .9f);
	container->setContentWidth(275.f);
	container->setAnchorPoint({.5f, .5f});
	container->addChild(columnOne);
	container->addChild(columnTwo);
	container->setLayout(RowLayout::create()->setGap(5.f)->setAxisAlignment(AxisAlignment::Center)->setAutoScale(true));
	container->setID("the-larger-container"_spr);

	m_mainLayer->addChildAtPosition(container, Anchor::Center);

	CCMenu* buttonContainer = CCMenu::create();
	buttonContainer->setContentSize({167.5f, 30.f});
	buttonContainer->setAnchorPoint({.5f, .5f});

	CCMenuItemSpriteExtra* cancel = CCMenuItemSpriteExtra::create(ButtonSprite::create("Cancel"), this, menu_selector(StopFuckingAskingForThisTypeOfMod::onClose));
	cancel->setID("cancel-button"_spr);
	buttonContainer->addChild(cancel);
	CCMenuItemSpriteExtra* create = CCMenuItemSpriteExtra::create(ButtonSprite::create("Create"), this, menu_selector(StopFuckingAskingForThisTypeOfMod::onClose));
	create->setID("create-button"_spr);
	buttonContainer->addChild(create);

	buttonContainer->setLayout(RowLayout::create()->setGap(5.f)->setAxisAlignment(AxisAlignment::Center)->setAutoScale(true));
	buttonContainer->setID("two-button-container"_spr);
	m_mainLayer->addChildAtPosition(buttonContainer, Anchor::Bottom, {0, 25.f});

	this->setID("StopFuckingAskingForThisTypeOfMod"_spr);
	this->m_mainLayer->setID("main-layer"_spr);
	this->m_buttonMenu->setID("button-menu"_spr);
	this->m_closeBtn->setID("close-button"_spr);

	return true;
}