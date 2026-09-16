#include <Geode/modify/RewardUnlockLayer.hpp>
#include <Geode/modify/GameStatsManager.hpp>
#include <Geode/modify/RewardsPage.hpp>
#include "StopAskingForThisTypeOfMod.hpp"

using namespace geode::prelude;

class $modify(MyRewardUnlockLayer, RewardUnlockLayer) {
	void playRewardEffect() {
		RewardUnlockLayer::playRewardEffect();
		if (!this->getUserFlag("hide-currencyrewardlayer"_spr)) return;

		CurrencyRewardLayer* crl = this->getChildByType<CurrencyRewardLayer>(-1);
		if (!crl) return;

		for (CCNode* childNode : CCArrayExt<CCNode*>(crl->getChildren())) {
			const std::string_view objectNameString = geode::cocos::getObjectName(childNode);
			const bool ccpsq = objectNameString == "cocos2d::CCParticleSystemQuad";
			const bool ccsbn = objectNameString == "cocos2d::CCSpriteBatchNode";
			if (!ccpsq && !ccsbn) continue;

			childNode->setVisible(false);
			childNode->stopAllActions();
			childNode->setScale(0.f);

			if (ccpsq) static_cast<CCParticleSystemQuad*>(childNode)->stopSystem();
			else if (ccsbn) static_cast<CCSpriteBatchNode*>(childNode)->removeAllChildrenWithCleanup(true);
		}
	}
};

class $modify(MyRewardsPage, RewardsPage) {
	bool init() {
		if (!RewardsPage::init()) return false;
		if (!m_buttonMenu) return true;
		if (!Mod::get()->getSettingValue<bool>("enabled") || !Mod::get()->getSettingValue<bool>("generateFakeChests")) return true;

		CCSprite* edit = CCSprite::createWithSpriteFrameName("GJ_editModeBtn_001.png");
		edit->setScale(.8f);
		if (GJBaseGameLayer::get()) edit->setOpacity(128);

		CCMenuItemSpriteExtra* button = CCMenuItemSpriteExtra::create(edit, this, menu_selector(MyRewardsPage::onPeopleReallyNeedToStopBeggingForThisTypeOfMod));
		button->setID("people-really-need-to-stop-begging-for-this-type-of-mod-jfc-just-play-the-f-ing-game-normally-g-d-d-m"_spr);
		button->setTag(12292025);
		button->setPosition({-147.f, -87.f});

		if (Loader::get()->isModLoaded("cvolton.betterinfo")) button->setPositionY(button->getPositionY() + button->getContentHeight() + 2.5f);

		m_buttonMenu->addChild(button);

		return true;
	}
	void onPeopleReallyNeedToStopBeggingForThisTypeOfMod(CCObject* sender) {
		if (!sender || sender->getTag() != 12292025) return;
		if (GJBaseGameLayer::get()) {
			return FLAlertLayer::create("RevisionistRewardsHistory", "This menu is not available when inside a level.", "I Understand")->show();
		}
		StopAskingForThisTypeOfMod::create()->show();
	}
};

class $modify(MyGameStatsManager, GameStatsManager) {
	void registerRewardsFromItem(GJRewardItem* item) {
		if (!Mod::get()->getSettingValue<bool>("enabled") || item->getTag() == 12292025) return GameStatsManager::registerRewardsFromItem(item);
		for (GJRewardObject* obj : CCArrayExt<GJRewardObject*>(item->m_rewardObjects)) {
			if (!obj->isSpecialType() && static_cast<int>(obj->m_specialRewardItem) != 7 && static_cast<int>(obj->m_specialRewardItem) != 8) continue;
			if (!Mod::get()->getSettingValue<bool>("overrideDiamondsAndOrbs")) continue;

			const std::string& shardToUse = Mod::get()->getSettingValue<std::string>("shardToUse");
			const std::string_view shardOriginally = enumToString(obj->m_specialRewardItem);
			if (shardToUse == shardOriginally) continue;

			log::info("originally rewarding {} of shard type {} shard", obj->m_total, shardOriginally);

			const int shardCount = GameStatsManager::get()->getStat(stringToConstChar(shardToUse));
			if (shardCount > 99) continue;

			obj->m_specialRewardItem = stringToEnum(shardToUse);
			if (shardCount + obj->m_total > 99) obj->m_total = 100 - shardCount;

			log::info("now rewarding {} of shard type {} shard", obj->m_total, shardToUse);
		}
		GameStatsManager::registerRewardsFromItem(item);
	}
};
