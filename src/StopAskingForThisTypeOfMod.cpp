#include "StopAskingForThisTypeOfMod.hpp"

using namespace geode::prelude;

StopAskingForThisTypeOfMod* StopAskingForThisTypeOfMod::create() {
	StopAskingForThisTypeOfMod* ret = new StopAskingForThisTypeOfMod();
	if (ret->init()) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}

CCNode* StopAskingForThisTypeOfMod::createRow(const SpecialRewardItem type) {
	CCNode* row = CCNode::create();
	row->setContentSize({167.5f, 30.f});
	row->setAnchorPoint({0.f, .5f});

	CCSprite* theDamnSprite = CCSprite::createWithSpriteFrameName(enumToSprite(type));
	CCNode* containerNode = CCNode::create();
	containerNode->setContentSize({30.f, 30.f});
	containerNode->setAnchorPoint({.5f, .5f});
	containerNode->addChildAtPosition(theDamnSprite, Anchor::Center);
	containerNode->setLayout(RowLayout::create()->setDefaultScaleLimits(.75f, .75f));

	containerNode->setID(geode::utils::string::toLower(fmt::format("{}-sprite-container-node"_spr, enumToDisplayName(type))));
	theDamnSprite->setID(geode::utils::string::toLower(fmt::format("{}-sprite"_spr, enumToDisplayName(type))));

	geode::TextInput* textInput = geode::TextInput::create(167.5f / 2.f, "Amount");
	textInput->setCommonFilter(geode::CommonFilter::Uint);
	textInput->setMaxCharCount(0);
	textInput->setID(geode::utils::string::toLower(fmt::format("{}-input-node"_spr, enumToDisplayName(type))));
	this->m_enumToInputNode[type] = textInput;

	if (GJRewardItem::isShardType(type) && GameStatsManager::get()->getStat(enumToGSMKey(type)) > 99) {
		textInput->setEnabled(false);
		textInput->setPlaceholder("N/A");
	}

	row->addChild(containerNode);
	row->addChild(textInput);

	row->setLayout(RowLayout::create()->setGap(5.f)->setAxisAlignment(AxisAlignment::Center)->setAutoScale(true));
	row->setID(geode::utils::string::toLower(fmt::format("{}-row"_spr, enumToDisplayName(type))));

	return row;
}

CCNode* StopAskingForThisTypeOfMod::createColumn() {
	CCNode* ret = CCNode::create();
	ret->setContentSize({167.5f, 270.f});
	ret->setAnchorPoint({.5f, .0f});
	ret->setLayout(ColumnLayout::create()->setGap(5.f)->setAxisAlignment(AxisAlignment::End)->setAutoScale(true)->setAxisReverse(true));
	return ret;
}

void StopAskingForThisTypeOfMod::onCreate(CCObject* sender) {
	if (!sender || sender->getTag() != 12292025 || this->m_enumToInputNode.empty()) return log::info("bruh moment");
	CCArray* tempArray = CCArray::create();
	GameStatsManager* gsm = GameStatsManager::get();
	for (const auto& entry : this->m_enumToInputNode) {
		const SpecialRewardItem rewardItemType = entry.first;
		geode::TextInput* inputNode = entry.second;
		if (!inputNode || static_cast<int>(rewardItemType) == 9) continue;

		inputNode->defocus();
		int rewardAmount = geode::utils::numFromString<int>(inputNode->getString()).unwrapOr(-1);
		inputNode->setString("");

		if (rewardAmount < 1) continue;

		if (GJRewardItem::isShardType(rewardItemType)) {
			const int originalShardAmt = gsm->getStat(enumToGSMKey(rewardItemType));
			if (rewardAmount + originalShardAmt > 99) {
				inputNode->setEnabled(false);
				inputNode->setPlaceholder("N/A");
				if (100 - originalShardAmt < 1) continue;
				rewardAmount = 100 - originalShardAmt;
			}
		}

		tempArray->addObject(GJRewardObject::create(rewardItemType, rewardAmount, 12292025));
	}

	if (tempArray->count() < 1) {
		MDPopup* temp = MDPopup::create("If you're going to cheese your stats, do it now!", "# <c-ff0000>***__I don't have all day!__***</c>", "I Understand");
		temp->setUserFlag("undefined0.draggable-popups/undraggable-popup", true);
		temp->setUserFlag("chs000.customizepopupanimation/dont-animate", true);
		temp->m_noElasticity = true;
		return temp->show();
	}

	const int accountID = GJAccountManager::get()->m_accountID;
	const auto timeSinceEpoch = std::chrono::system_clock::now().time_since_epoch();
	const auto millisecondsSinceEpoch = std::chrono::duration_cast<std::chrono::milliseconds>(timeSinceEpoch).count();

	GJRewardItem* reward = GJRewardItem::createWithObjects(GJRewardType::Large, tempArray);
	reward->m_chestID = static_cast<int>(millisecondsSinceEpoch % 12292025);
	const std::string& chestKey = fmt::format("{}_is_a_cheater_{}_{}_{}", accountID, millisecondsSinceEpoch, reward->m_chestID, Mod::get()->getID());

	reward->setTag(12292025);
	gsm->m_dailyChests->setObject(reward, chestKey);
	gsm->registerRewardsFromItem(reward);

	StopAskingForThisTypeOfMod::onClose(nullptr);

	RewardUnlockLayer* rul = RewardUnlockLayer::create(static_cast<int>(GJRewardType::Large), nullptr);
	rul->setUserFlag("undefined0.draggable-popups/undraggable-popup", true);
	rul->setUserFlag("chs000.customizepopupanimation/dont-animate", true);
	rul->setUserFlag("hide-currencyrewardlayer"_spr, Mod::get()->getSettingValue<bool>("disableRewardsAnimations"));
	rul->m_noElasticity = true;
	rul->show();
	rul->showCollectReward(reward);
	rul->showCloseButton();
}


bool StopAskingForThisTypeOfMod::init() {
	if (!geode::Popup::init(420.f, 300.f, "GJ_square02.png")) return false;

	this->setUserObject("user95401.scrollbar_everywhere/scrollbar", CCBool::create(true)); // fuck off, user95401.
	this->setUserFlag("undefined0.draggable-popups/undraggable-popup", true);
	this->setUserFlag("chs000.customizepopupanimation/dont-animate", true);
	this->m_noElasticity = true;
	this->setTitle("Generate Falsified Chest Contents");
	this->m_title->setID("cheaters-get-banned-popup-title"_spr);

	CCNode* columnOne = StopAskingForThisTypeOfMod::createColumn();
	for (const SpecialRewardItem s : columnOneRewards) columnOne->addChild(StopAskingForThisTypeOfMod::createRow(s));
	columnOne->updateLayout();
	columnOne->setID("left-column"_spr);

	CCNode* columnTwo = StopAskingForThisTypeOfMod::createColumn();
	for (const SpecialRewardItem s : columnTwoRewards) columnTwo->addChild(StopAskingForThisTypeOfMod::createRow(s));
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

	CCMenuItemSpriteExtra* cancel = CCMenuItemSpriteExtra::create(ButtonSprite::create("Cancel"), this, menu_selector(StopAskingForThisTypeOfMod::onClose));
	cancel->setID("cancel-button"_spr);
	buttonContainer->addChild(cancel);
	CCMenuItemSpriteExtra* create = CCMenuItemSpriteExtra::create(ButtonSprite::create("Create"), this, menu_selector(StopAskingForThisTypeOfMod::onCreate));
	create->setID("create-button"_spr);
	create->setTag(12292025);
	buttonContainer->addChild(create);

	buttonContainer->setLayout(RowLayout::create()->setGap(15.f)->setAxisAlignment(AxisAlignment::Center)->setAutoScale(true));
	buttonContainer->setID("two-button-container"_spr);
	m_mainLayer->addChildAtPosition(buttonContainer, Anchor::Bottom, {0, 25.f});

	CCLabelBMFont* warning = CCLabelBMFont::create("FOR BEST RESULTS: You should probably use this with as few mods as possible.", "chatFont.fnt");
	warning->setID("warning-label"_spr);
	warning->limitLabelWidth(400.f, 1.f, .0001f);
	m_mainLayer->addChildAtPosition(warning, Anchor::Bottom, {0, 48.5f});

	this->setID("StopAskingForThisTypeOfMod"_spr);
	this->m_mainLayer->setID("main-layer"_spr);
	this->m_buttonMenu->setID("button-menu"_spr);
	this->m_closeBtn->setID("close-button"_spr);

	return true;
}