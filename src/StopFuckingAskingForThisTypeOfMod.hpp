#pragma once

using namespace geode::prelude;

constexpr std::array<std::pair<std::string_view, SpecialRewardItem>, 10> settingsToShards{{
	{"Fire",	SpecialRewardItem::FireShard},
	{"Ice",		SpecialRewardItem::IceShard},
	{"Poison",	SpecialRewardItem::PoisonShard},
	{"Shadow",	SpecialRewardItem::ShadowShard},
	{"Lava",	SpecialRewardItem::LavaShard},
	{"Earth",	SpecialRewardItem::EarthShard},
	{"Blood",	SpecialRewardItem::BloodShard},
	{"Metal",	SpecialRewardItem::MetalShard},
	{"Light",	SpecialRewardItem::LightShard},
	{"Soul",	SpecialRewardItem::SoulShard}
}};

constexpr std::array<std::pair<std::string_view, const char*>, 10> settingsToGSMKeys{{
	{"Fire",	"16"},
	{"Ice",		"17"},
	{"Poison",	"18"},
	{"Shadow",	"19"},
	{"Lava",	"20"},
	{"Earth",	"23"},
	{"Blood",	"24"},
	{"Metal",	"25"},
	{"Light",	"26"},
	{"Soul",	"27"}
}};

constexpr std::array<std::pair<SpecialRewardItem, const char*>, 14> enumToGSMKeys{{
	{SpecialRewardItem::Diamonds,		"13"},
	{SpecialRewardItem::Orbs,			"14"},
	{SpecialRewardItem::FireShard,		"16"},
	{SpecialRewardItem::IceShard,		"17"},
	{SpecialRewardItem::PoisonShard,	"18"},
	{SpecialRewardItem::ShadowShard,	"19"},
	{SpecialRewardItem::LavaShard,		"20"},
	{SpecialRewardItem::BonusKey,		"21"},
	{SpecialRewardItem::EarthShard,		"23"},
	{SpecialRewardItem::BloodShard,		"24"},
	{SpecialRewardItem::MetalShard,		"25"},
	{SpecialRewardItem::LightShard,		"26"},
	{SpecialRewardItem::SoulShard,		"27"},
	{SpecialRewardItem::GoldKey,		"43"}
}};

constexpr std::array<std::pair<SpecialRewardItem, std::string_view>, 14> enumToDisplayNames{{
	{SpecialRewardItem::Diamonds,		"diamonds"},
	{SpecialRewardItem::Orbs,			"orbs"},
	{SpecialRewardItem::FireShard,		"fire-shard"},
	{SpecialRewardItem::IceShard,		"ice-shard"},
	{SpecialRewardItem::PoisonShard,	"poison-shard"},
	{SpecialRewardItem::ShadowShard,	"shadow-shard"},
	{SpecialRewardItem::LavaShard,		"lava-shard"},
	{SpecialRewardItem::BonusKey,		"bonus-key"},
	{SpecialRewardItem::EarthShard,		"earth-shard"},
	{SpecialRewardItem::BloodShard,		"blood-shard"},
	{SpecialRewardItem::MetalShard,		"metal-shard"},
	{SpecialRewardItem::LightShard,		"light-shard"},
	{SpecialRewardItem::SoulShard,		"soul-shard"},
	{SpecialRewardItem::GoldKey,		"gold-key"}
}};

constexpr std::array<std::pair<SpecialRewardItem, const char*>, 14> enumToSpriteFrameName{{
	{SpecialRewardItem::Diamonds,		"GJ_bigDiamond_001.png"},
	{SpecialRewardItem::Orbs,			"currencyOrbIcon_001.png"},
	{SpecialRewardItem::FireShard,		"fireShardBig_001.png"},
	{SpecialRewardItem::IceShard,		"iceShardBig_001.png"},
	{SpecialRewardItem::PoisonShard,	"poisonShardBig_001.png"},
	{SpecialRewardItem::ShadowShard,	"shadowShardBig_001.png"},
	{SpecialRewardItem::LavaShard,		"lavaShardBig_001.png"},
	{SpecialRewardItem::BonusKey,		"GJ_bigKey_001.png"},
	{SpecialRewardItem::EarthShard,		"shard0201ShardBig_001.png"},
	{SpecialRewardItem::BloodShard,		"shard0202ShardBig_001.png"},
	{SpecialRewardItem::MetalShard,		"shard0203ShardBig_001.png"},
	{SpecialRewardItem::LightShard,		"shard0204ShardBig_001.png"},
	{SpecialRewardItem::SoulShard,		"shard0205ShardBig_001.png"},
	{SpecialRewardItem::GoldKey,		"GJ_bigGoldKey_001.png"}
}};

constexpr SpecialRewardItem stringToEnum(const std::string_view s) {
	for (const auto&[first, second] : settingsToShards) {
		if (first == s) return second;
	}
	return SpecialRewardItem::FireShard;
}

constexpr const char* stringToConstChar(const std::string_view s) {
	for (const auto&[first, second] : settingsToGSMKeys) {
		if (first == s) return second;
	}
	return "16";
}

constexpr const char* enumToGSMKey(const SpecialRewardItem s) {
	for (const auto&[first, second] : enumToGSMKeys) {
		if (first == s) return second;
	}
	return "16";
}

constexpr const char* enumToSprite(const SpecialRewardItem s) {
	for (const auto&[first, second] : enumToSpriteFrameName) {
		if (first == s) return second;
	}
	return "fireShardBig_001.png";
}

constexpr std::string_view enumToString(const SpecialRewardItem v) {
	for (const auto&[first, second] : settingsToShards) {
		if (second == v) return first;
	}
	return {};
}

constexpr std::string_view enumToDisplayName(const SpecialRewardItem v) {
	for (const auto&[first, second] : enumToDisplayNames) {
		if (first == v) return second;
	}
	return {};
}

constexpr std::array<SpecialRewardItem, 7> columnOneRewards = {
	SpecialRewardItem::Diamonds,
	SpecialRewardItem::Orbs,
	SpecialRewardItem::FireShard,
	SpecialRewardItem::IceShard,
	SpecialRewardItem::LavaShard,
	SpecialRewardItem::PoisonShard,
	SpecialRewardItem::ShadowShard
};

constexpr std::array<SpecialRewardItem, 7> columnTwoRewards = {
	SpecialRewardItem::BonusKey,
	SpecialRewardItem::GoldKey,
	SpecialRewardItem::EarthShard,
	SpecialRewardItem::BloodShard,
	SpecialRewardItem::MetalShard,
	SpecialRewardItem::LightShard,
	SpecialRewardItem::SoulShard
};

class StopFuckingAskingForThisTypeOfMod final : public geode::Popup<> {
protected:
	std::unordered_map<SpecialRewardItem, geode::TextInput*> m_enumToInputNode {};
	static CCNode* createColumn();
	CCNode* createRow(SpecialRewardItem type);
public:
	static StopFuckingAskingForThisTypeOfMod* create();
	bool setup() override;
	void onCreate(CCObject*);
};