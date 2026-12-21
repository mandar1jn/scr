#pragma once

#include "tfbPortalDriver.h"

#include <stdarg.h>

class BlockRange {
  public:
    unsigned char mStart;
    unsigned char mLength;
};

class DataRegion {
  public:
    unsigned int blockBase;
    unsigned int blockBaseRaw;
    unsigned int magicMomentBlockCount;
    unsigned int magicMomentBlockCountRaw;
    unsigned int remainingBlockCount;
    unsigned int remainingBlockCountRaw;
};

class DataRegionDef {
  public:
    unsigned int magicMomentBlockSize;
    unsigned int remainingDataBlockSize;
};

class DataRegionStatus {
  public:
    unsigned int checked;
    unsigned int valid;
    int activeArea;
    bool skipWrite;
    bool needsReset[2];
};

enum InternalState {
    iState_Error = 0,
    iState_NoTag = 1,
    iState_WaitForTagInactive = 2,
    iState_ReadTagHeader = 3,
    iState_ReadRegionHeaders = 4,
    iState_ReadMagicMoments = 5,
    iState_ReadRemainingData = 6,
    iState_VerifySecurity = 7,
    iState_ReadRestOfTag = 8,
    iState_ReadBlock = 9,
    iState_Write = 10,
    iState_Idle = 11,
};

class tfbSpyroTag_DataAreaHeader {
  public:
    unsigned char Experience[3];
    unsigned char Money[2];
    unsigned char CumulativeTime[4];
    unsigned char Sequence[1];
    unsigned char AreaChecksum[2];
    unsigned char MagicMomentChecksum[2];
    unsigned char HeaderChecksum[2];
};

class tfbSpyroTag_MagicMomentData : tfbSpyroTag_DataAreaHeader {
  public:
    unsigned char Flags1[3];
    unsigned char PlatformUse[1];
    unsigned char Hat[2];
    unsigned char ResetDetectionFlags[1];
    unsigned char PlatformUse2[1];
    unsigned char OwnerId[8];
    unsigned char Name[30];
    unsigned char Mods[2];
};

class tfbSpyroTag_DateField {
  public:
    unsigned char Minutes;
    unsigned char Hours;
    unsigned char Day;
    unsigned char Month;
    unsigned char YearLSB;
    unsigned char YearMSB;
};

class tfbSpyroTag_RemainingData {
  public:
    tfbSpyroTag_DateField LastSeenTime;
    unsigned char ChallengeLevels[4];
    unsigned char HeroPoints[2];
    unsigned char Diagnostic_BuildYear[1];
    unsigned char Diagnostic_BuildMonth[1];
    unsigned char Diagnostic_BuildDay[1];
    unsigned char OwnerCount[1];
    tfbSpyroTag_DateField BirthTime;
    unsigned char PrEvents[2];
    unsigned char WiiData[4];
    unsigned char X360Data[4];
    unsigned char PlatformUsage[15];
    unsigned char _reserved_1[1];
};

class tfbSpyroTag_DataRegionHeader {
  public:
    unsigned char RegionChecksum[2];
    unsigned char Sequence[1];
    unsigned char _data[12];
    unsigned char HeaderFlags[1];
};

class Data {
  public:
    unsigned char _header_0[3];
    unsigned char Experience2[2];
    unsigned char Hat2[1];
    unsigned char Flags2[2];
    unsigned char Experience3[4];
    unsigned char Hat3[1];
    unsigned char _reserved_0[2];
    unsigned char _header_1[1];
};

class tfbSpyroTag_MagicMomentData2 {
  public:
    tfbSpyroTag_DataRegionHeader Header;
    Data Data;
};

class tfbSpyroTag_RemainingData2 {
  public:
    unsigned char MobileData[4];
    unsigned char Sky2ChallengeLEvels[3];
    unsigned char Trophies[16];
    unsigned char Sky3Trophies[9];
    unsigned char _reserved_0[16];
};

template <typename TMagicMoment, typename TRemainingData>
class tfbSpyroTag_DataRegion {
  public:
    TMagicMoment MagicMoment;
    TRemainingData RemainingData;
};

class tfbSpyroTag_SpyroData {
  public:
    tfbSpyroTag_MagicMomentData MagicMoment;
    tfbSpyroTag_RemainingData Remaining;
    tfbSpyroTag_DataRegion<tfbSpyroTag_MagicMomentData2, tfbSpyroTag_RemainingData2> Region2;
};

class tfbSpyroTag_OwnerId {
  public:
    unsigned char IdType[1];
    unsigned char OwnerId[8];
};

class tfbSpyroTag_TagHeader {
  public:
    unsigned char SerialNumber[4];
    unsigned char _reserved_0[12];
    unsigned char ToyType[3];
    unsigned char FranchiseId[1];
    unsigned char TradingCardId[8];
    unsigned char SubType[2];
    unsigned char TagChecksum[2];
};

class tfbSpyroTag_MagicMomentAll {
  public:
    tfbSpyroTag_MagicMomentData MagicMoment;
    tfbSpyroTag_MagicMomentData2 MagicMoment2;
};

class tfbSpyroTag_RemainingDataAll {
  public:
    tfbSpyroTag_RemainingData Remaining;
    tfbSpyroTag_RemainingData2 Remaining2;
};

enum kTfbSpyroTag_ToyType {
    kTfbSpyroTag_ToyType_CHARACTER_2011 = 0x0,
    kTfbSpyroTag_ToyType_Character_Whirlwind = 0x0,
    kTfbSpyroTag_ToyType_Character_SonicBoom = 0x1,
    kTfbSpyroTag_ToyType_Character_Warnado = 0x2,
    kTfbSpyroTag_ToyType_Character_LightningRod = 0x3,
    kTfbSpyroTag_ToyType_Character_Bash = 0x4,
    kTfbSpyroTag_ToyType_Character_Terrafin = 0x5,
    kTfbSpyroTag_ToyType_Character_DinoRang = 0x6,
    kTfbSpyroTag_ToyType_Character_PrismBreak = 0x7,
    kTfbSpyroTag_ToyType_Character_Sunburn = 0x8,
    kTfbSpyroTag_ToyType_Character_Eruptor = 0x9,
    kTfbSpyroTag_ToyType_Character_Ignitor = 0xA,
    kTfbSpyroTag_ToyType_Character_Flameslinger = 0xB,
    kTfbSpyroTag_ToyType_Character_Zap = 0xC,
    kTfbSpyroTag_ToyType_Character_WhamShell = 0xD,
    kTfbSpyroTag_ToyType_Character_GillGrunt = 0xE,
    kTfbSpyroTag_ToyType_Character_SlamBam = 0xF,
    kTfbSpyroTag_ToyType_Character_Spyro = 0x10,
    kTfbSpyroTag_ToyType_Character_Voodood = 0x11,
    kTfbSpyroTag_ToyType_Character_DoubleTrouble = 0x12,
    kTfbSpyroTag_ToyType_Character_TriggerHappy = 0x13,
    kTfbSpyroTag_ToyType_Character_Drobot = 0x14,
    kTfbSpyroTag_ToyType_Character_DrillSergeant = 0x15,
    kTfbSpyroTag_ToyType_Character_Boomer = 0x16,
    kTfbSpyroTag_ToyType_Character_WreckingBall = 0x17,
    kTfbSpyroTag_ToyType_Character_Camo = 0x18,
    kTfbSpyroTag_ToyType_Character_Zook = 0x19,
    kTfbSpyroTag_ToyType_Character_StealthElf = 0x1A,
    kTfbSpyroTag_ToyType_Character_StumpSmash = 0x1B,
    kTfbSpyroTag_ToyType_Character_DarkSpyro = 0x1C,
    kTfbSpyroTag_ToyType_Character_Hex = 0x1D,
    kTfbSpyroTag_ToyType_Character_ChopChop = 0x1E,
    kTfbSpyroTag_ToyType_Character_GhostRoaster = 0x1F,
    kTfbSpyroTag_ToyType_Character_Cynder = 0x20,
    kTfbSpyroTag_ToyType_CHARACTER_2011_MAX = 0x20,
    kTfbSpyroTag_ToyType_Character_2012 = 0x64,
    kTfbSpyroTag_ToyType_Character_JetVac = 0x64,
    kTfbSpyroTag_ToyType_Character_Swarm = 0x65,
    kTfbSpyroTag_ToyType_Character_Crusher = 0x66,
    kTfbSpyroTag_ToyType_Character_Flashwing = 0x67,
    kTfbSpyroTag_ToyType_Character_HotHead = 0x68,
    kTfbSpyroTag_ToyType_Character_HotDog = 0x69,
    kTfbSpyroTag_ToyType_Character_Chill = 0x6A,
    kTfbSpyroTag_ToyType_Character_Thumpback = 0x6B,
    kTfbSpyroTag_ToyType_Character_PopFizz = 0x6C,
    kTfbSpyroTag_ToyType_Character_Ninjinni = 0x6D,
    kTfbSpyroTag_ToyType_Character_Bouncer = 0x6E,
    kTfbSpyroTag_ToyType_Character_Sprocket = 0x6F,
    kTfbSpyroTag_ToyType_Character_TreeRex = 0x70,
    kTfbSpyroTag_ToyType_Character_Shroomboom = 0x71,
    kTfbSpyroTag_ToyType_Character_EyeBrawl = 0x72,
    kTfbSpyroTag_ToyType_Character_FrightRider = 0x73,
    kTfbSpyroTag_ToyType_Character_2012_MAX = 0x73,
    kTfbSpyroTag_ToyType_ITEM_2011 = 0xC8,
    kTfbSpyroTag_ToyType_Item_Anvil = 0xC8,
    kTfbSpyroTag_ToyType_Item_SecretStash = 0xC9,
    kTfbSpyroTag_ToyType_Item_Regeneration = 0xCA,
    kTfbSpyroTag_ToyType_Item_CrossedSwords = 0xCB,
    kTfbSpyroTag_ToyType_Item_Hourglass = 0xCC,
    kTfbSpyroTag_ToyType_Item_Shield = 0xCD,
    kTfbSpyroTag_ToyType_Item_SpeedBoots = 0xCE,
    kTfbSpyroTag_ToyType_Item_Sparx = 0xCF,
    kTfbSpyroTag_ToyType_ITEM_2011_MAX = 0xCF,
    kTfbSpyroTag_ToyType_ITEM_2012 = 0xD0,
    kTfbSpyroTag_ToyType_Item_Cannon = 0xD0,
    kTfbSpyroTag_ToyType_Item_Catapult = 0xD1,
    kTfbSpyroTag_ToyType_ITEM_2012_MAX = 0xD1,
    kTfbSpyroTag_ToyType_TRAP_2014 = 0xD2,
    kTfbSpyroTag_ToyType_Trap_Magic = 0xD2,
    kTfbSpyroTag_ToyType_Trap_Water = 0xD3,
    kTfbSpyroTag_ToyType_Trap_Air = 0xD4,
    kTfbSpyroTag_ToyType_Trap_Undead = 0xD5,
    kTfbSpyroTag_ToyType_Trap_Tech = 0xD6,
    kTfbSpyroTag_ToyType_Trap_Fire = 0xD7,
    kTfbSpyroTag_ToyType_Trap_Earth = 0xD8,
    kTfbSpyroTag_ToyType_Trap_Life = 0xD9,
    kTfbSpyroTag_ToyType_Trap_Dark = 0xDA,
    kTfbSpyroTag_ToyType_Trap_Light = 0xDB,
    kTfbSpyroTag_ToyType_Trap_Kaos = 0xDC,
    kTfbSpyroTag_ToyType_TRAP_2014_MAX = 0xDC,
    kTfbSpyroTag_ToyType_EXPANSION = 0x12C,
    kTfbSpyroTag_ToyType_Expansion_Dragon = 0x12C,
    kTfbSpyroTag_ToyType_Expansion_Ice = 0x12D,
    kTfbSpyroTag_ToyType_Expansion_Pirate = 0x12E,
    kTfbSpyroTag_ToyType_Expansion_Undead = 0x12F,
    kTfbSpyroTag_ToyType_Expansion_PVPUnlock = 0x130,
    kTfbSpyroTag_ToyType_EXPANSION_MAX = 0x130,
    kTfbSpyroTag_ToyType_EXPANSION_2014 = 0x131,
    kTfbSpyroTag_ToyType_Expansion_MirrorOfMystery = 0x131,
    kTfbSpyroTag_ToyType_Expansion_NightmareExpress = 0x132,
    kTfbSpyroTag_ToyType_Expansion_SunScraperSpire = 0x133,
    kTfbSpyroTag_ToyType_Expansion_MidnightMuseum = 0x134,
    kTfbSpyroTag_ToyType_EXPANSION_2014_MAX = 0x134,
    kTfbSpyroTag_ToyType_LEGENDARY = 0x190,
    kTfbSpyroTag_ToyType_Legendary_Bash = 0x194,
    kTfbSpyroTag_ToyType_Legendary_Spyro = 0x1A0,
    kTfbSpyroTag_ToyType_Legendary_TriggerHappy = 0x1A3,
    kTfbSpyroTag_ToyType_Legendary_ChopChop = 0x1AE,
    kTfbSpyroTag_ToyType_LEGENDARY_MAX = 0x1AE,
    kTfbSpyroTag_ToyType_PET = 0x1F4,
    kTfbSpyroTag_ToyType_SideKick_Bop = 0x1F6,
    kTfbSpyroTag_ToyType_SideKick_Spry = 0x1F7,
    kTfbSpyroTag_ToyType_SideKick_Hijinx = 0x1F8,
    kTfbSpyroTag_ToyType_Pet_Terrafin = 0x1F9,
    kTfbSpyroTag_ToyType_SideKick_Breeze = 0x1FA,
    kTfbSpyroTag_ToyType_SideKick_Weerupter = 0x1FB,
    kTfbSpyroTag_ToyType_SideKick_PetVac = 0x1FC,
    kTfbSpyroTag_ToyType_SideKick_SmallFry = 0x1FD,
    kTfbSpyroTag_ToyType_SideKick_Drobit = 0x1FE,
    kTfbSpyroTag_ToyType_Pet_GillGrunt = 0x202,
    kTfbSpyroTag_ToyType_Pet_TriggerHappy = 0x207,
    kTfbSpyroTag_ToyType_Pet_StealthElf = 0x20E,
    kTfbSpyroTag_ToyType_SideKick_TreeRex = 0x21C,
    kTfbSpyroTag_ToyType_SideKick_Thumpback = 0x21D,
    kTfbSpyroTag_ToyType_SideKick_Ninjini = 0x21E,
    kTfbSpyroTag_ToyType_SideKick_EyeBrawl = 0x21F,
    kTfbSpyroTag_ToyType_PET_MAX = 0x21F,
    kTfbSpyroTag_ToyType_2016 = 0x258,
    kTfbSpyroTag_Tech_Hamster = 0x258,
    kTfbSpyroTag_Water_Penguin = 0x259,
    kTfbSpyroTag_Earth_Triceratops = 0x25A,
    kTfbSpyroTag_Undead_Axe = 0x25B,
    kTfbSpyroTag_Dark_Snake = 0x25C,
    kTfbSpyroTag_Life_Whip = 0x25D,
    kTfbSpyroTag_ToyType_2016_MAX = 0x28A,
    kTfbSpyroTag_ToyType_CYOS = 0x2A8,
    kTfbSpyroTag_Creator_Magic = 0x2A8,
    kTfbSpyroTag_Creator_Water = 0x2A9,
    kTfbSpyroTag_Creator_Air = 0x2AA,
    kTfbSpyroTag_Creator_Death = 0x2AB,
    kTfbSpyroTag_Creator_Tech = 0x2AC,
    kTfbSpyroTag_Creator_Fire = 0x2AD,
    kTfbSpyroTag_Creator_Earth = 0x2AE,
    kTfbSpyroTag_Creator_Life = 0x2AF,
    kTfbSpyroTag_Creator_Dark = 0x2B0,
    kTfbSpyroTag_Creator_Light = 0x2B1,
    kTfbSpyroTag_Creator_Kaos = 0x2B2,
    kTfbSpyroTag_ToyType_CYOS_MAX = 0x2B2,
    kTfbSpyroTag_ToyType_Shapeshifter_LEGS = 0x3E8,
    kTfbSpyroTag_ToyType_Shapeshifter_Legs_Aviator = 0x3E8,
    kTfbSpyroTag_ToyType_Shapeshifter_Legs_StormBird = 0x3E9,
    kTfbSpyroTag_ToyType_Shapeshifter_Legs_Miner = 0x3EA,
    kTfbSpyroTag_ToyType_Shapeshifter_Legs_Statue = 0x3EB,
    kTfbSpyroTag_ToyType_Shapeshifter_Legs_FireKnight = 0x3EC,
    kTfbSpyroTag_ToyType_Shapeshifter_Legs_Fireworks = 0x3ED,
    kTfbSpyroTag_ToyType_Shapeshifter_Legs_Ninja = 0x3EE,
    kTfbSpyroTag_ToyType_Shapeshifter_Legs_Gorilla = 0x3EF,
    kTfbSpyroTag_ToyType_Shapeshifter_Legs_Fortune = 0x3F0,
    kTfbSpyroTag_ToyType_Shapeshifter_Legs_Panther = 0x3F1,
    kTfbSpyroTag_ToyType_Shapeshifter_Legs_Magnet = 0x3F2,
    kTfbSpyroTag_ToyType_Shapeshifter_Legs_Spyder = 0x3F3,
    kTfbSpyroTag_ToyType_Shapeshifter_Legs_Vampire = 0x3F4,
    kTfbSpyroTag_ToyType_Shapeshifter_Legs_Cowboy = 0x3F5,
    kTfbSpyroTag_ToyType_Shapeshifter_Legs_Freeze = 0x3F6,
    kTfbSpyroTag_ToyType_Shapeshifter_Legs_Pirate = 0x3F7,
    kTfbSpyroTag_ToyType_Shapeshifter_LEGS_MAX = 0x3F7,
    kTfbSpyroTag_ToyType_Shapeshifter_BODY = 0x7D0,
    kTfbSpyroTag_ToyType_Shapeshifter_Body_Aviator = 0x7D0,
    kTfbSpyroTag_ToyType_Shapeshifter_Body_StormBird = 0x7D1,
    kTfbSpyroTag_ToyType_Shapeshifter_Body_Miner = 0x7D2,
    kTfbSpyroTag_ToyType_Shapeshifter_Body_Statue = 0x7D3,
    kTfbSpyroTag_ToyType_Shapeshifter_Body_FireKnight = 0x7D4,
    kTfbSpyroTag_ToyType_Shapeshifter_Body_Fireworks = 0x7D5,
    kTfbSpyroTag_ToyType_Shapeshifter_Body_Ninja = 0x7D6,
    kTfbSpyroTag_ToyType_Shapeshifter_Body_Gorilla = 0x7D7,
    kTfbSpyroTag_ToyType_Shapeshifter_Body_Fortune = 0x7D8,
    kTfbSpyroTag_ToyType_Shapeshifter_Body_Panther = 0x7D9,
    kTfbSpyroTag_ToyType_Shapeshifter_Body_Magnet = 0x7DA,
    kTfbSpyroTag_ToyType_Shapeshifter_Body_Spyder = 0x7DB,
    kTfbSpyroTag_ToyType_Shapeshifter_Body_Vampire = 0x7DC,
    kTfbSpyroTag_ToyType_Shapeshifter_Body_Cowboy = 0x7DD,
    kTfbSpyroTag_ToyType_Shapeshifter_Body_Freeze = 0x7DE,
    kTfbSpyroTag_ToyType_Shapeshifter_Body_Pirate = 0x7DF,
    kTfbSpyroTag_ToyType_Shapeshifter_BODY_MAX = 0x7DF,
    kTfbSpyroTag_ToyType_Character_2013 = 0xBB8,
    kTfbSpyroTag_ToyType_Character_CatGryphon = 0xBB8,
    kTfbSpyroTag_ToyType_Character_PuffDragon = 0xBB9,
    kTfbSpyroTag_ToyType_Character_LockJaw = 0xBBA,
    kTfbSpyroTag_ToyType_Character_Scorpion = 0xBBB,
    kTfbSpyroTag_ToyType_Character_Fyno = 0xBBC,
    kTfbSpyroTag_ToyType_Character_SunGirl = 0xBBD,
    kTfbSpyroTag_ToyType_Character_BeeTree = 0xBBE,
    kTfbSpyroTag_ToyType_Character_Shaman = 0xBBF,
    kTfbSpyroTag_ToyType_Character_DuneBug = 0xBC0,
    kTfbSpyroTag_ToyType_Character_FanGirl = 0xBC1,
    kTfbSpyroTag_ToyType_Character_DaBomb = 0xBC2,
    kTfbSpyroTag_ToyType_Character_WindUp = 0xBC3,
    kTfbSpyroTag_ToyType_Character_TopsyDerby = 0xBC4,
    kTfbSpyroTag_ToyType_Character_Reaper = 0xBC5,
    kTfbSpyroTag_ToyType_Character_Swordfish = 0xBC6,
    kTfbSpyroTag_ToyType_Character_EelGirl = 0xBC7,
    kTfbSpyroTag_ToyType_Character_2013_MAX = 0xBC7,
    kTfbSpyroTag_ToyType_Character_2014 = 0x1C2,
    kTfbSpyroTag_ToyType_Character_2014_Gusto = 0x1C2,
    kTfbSpyroTag_ToyType_Character_2014_Thunderbolt = 0x1C3,
    kTfbSpyroTag_ToyType_Character_2014_FlingKong = 0x1C4,
    kTfbSpyroTag_ToyType_Character_2014_Blades = 0x1C5,
    kTfbSpyroTag_ToyType_Character_2014_Wallop = 0x1C6,
    kTfbSpyroTag_ToyType_Character_2014_HeadRush = 0x1C7,
    kTfbSpyroTag_ToyType_Character_2014_FistBump = 0x1C8,
    kTfbSpyroTag_ToyType_Character_2014_RockyRoll = 0x1C9,
    kTfbSpyroTag_ToyType_Character_2014_WildFire = 0x1CA,
    kTfbSpyroTag_ToyType_Character_2014_KaBoom = 0x1CB,
    kTfbSpyroTag_ToyType_Character_2014_TrailBlazer = 0x1CC,
    kTfbSpyroTag_ToyType_Character_2014_Torch = 0x1CD,
    kTfbSpyroTag_ToyType_Character_2014_SnapShot = 0x1CE,
    kTfbSpyroTag_ToyType_Character_2014_LobStar = 0x1CF,
    kTfbSpyroTag_ToyType_Character_2014_FlipWreck = 0x1D0,
    kTfbSpyroTag_ToyType_Character_2014_Echo = 0x1D1,
    kTfbSpyroTag_ToyType_Character_2014_Blastermind = 0x1D2,
    kTfbSpyroTag_ToyType_Character_2014_Enigma = 0x1D3,
    kTfbSpyroTag_ToyType_Character_2014_DejaVu = 0x1D4,
    kTfbSpyroTag_ToyType_Character_2014_CobraCadabra = 0x1D5,
    kTfbSpyroTag_ToyType_Character_2014_Jawbreaker = 0x1D6,
    kTfbSpyroTag_ToyType_Character_2014_Gearshift = 0x1D7,
    kTfbSpyroTag_ToyType_Character_2014_Chopper = 0x1D8,
    kTfbSpyroTag_ToyType_Character_2014_TreadHead = 0x1D9,
    kTfbSpyroTag_ToyType_Character_2014_Bushwhack = 0x1DA,
    kTfbSpyroTag_ToyType_Character_2014_TuffLuck = 0x1DB,
    kTfbSpyroTag_ToyType_Character_2014_FoodFight = 0x1DC,
    kTfbSpyroTag_ToyType_Character_2014_HighFive = 0x1DD,
    kTfbSpyroTag_ToyType_Character_2014_KryptKing = 0x1DE,
    kTfbSpyroTag_ToyType_Character_2014_ShortCut = 0x1DF,
    kTfbSpyroTag_ToyType_Character_2014_BatSpin = 0x1E0,
    kTfbSpyroTag_ToyType_Character_2014_FunnyBone = 0x1E1,
    kTfbSpyroTag_ToyType_Character_2014_KnightLight = 0x1E2,
    kTfbSpyroTag_ToyType_Character_2014_SpotLight = 0x1E3,
    kTfbSpyroTag_ToyType_Character_2014_KnightMare = 0x1E4,
    kTfbSpyroTag_ToyType_Character_2014_Blackout = 0x1E5,
    kTfbSpyroTag_ToyType_Character_2014_MAX = 0x1E5,
    kTfbSpyroTag_ToyType_Shapeshifter_Legs_Template = 0x7CF,
    kTfbSpyroTag_ToyType_Shapeshifter_Body_Template = 0xBB7,
    kTfbSpyroTag_ToyType_Character_Template = 0xF9F,
    kTfbSpyroTag_ToyType_Vehicle_Template = 0x1387,
    kTfbSpyroTag_ToyType_Vehicle_TemplateLand = 0x176F,
    kTfbSpyroTag_ToyType_Vehicle_TemplateAir = 0x1B57,
    kTfbSpyroTag_ToyType_Vehicle_TemplateSea = 0x1F3F,
    kTfbSpyroTag_ToyType_ITEM_2013 = 0xC80,
    kTfbSpyroTag_ToyType_Item_Hammer = 0xC80,
    kTfbSpyroTag_ToyType_Item_Diamonds = 0xC81,
    kTfbSpyroTag_ToyType_Item_GoldenSheep = 0xC82,
    kTfbSpyroTag_ToyType_Item_Gramophone = 0xC83,
    kTfbSpyroTag_ToyType_Item_HatPromo = 0xC84,
    kTfbSpyroTag_ToyType_ITEM_2013_MAX = 0xC84,
    kTfbSpyroTag_ToyType_ITEM_2014 = 0xE6,
    kTfbSpyroTag_ToyType_ITEM_HandOfFate = 0xE6,
    kTfbSpyroTag_ToyType_ITEM_PiggyBank = 0xE7,
    kTfbSpyroTag_ToyType_ITEM_RocketRam = 0xE8,
    kTfbSpyroTag_ToyType_ITEM_TikiSpeaky = 0xE9,
    kTfbSpyroTag_ToyType_ITEM_2014_MAX = 0xE9,
    kTfbSpyroTag_ToyType_VEHICLE_2015 = 0xC8E,
    kTfbSpyroTag_ToyType_Vehicle_AirJet = 0xC94,
    kTfbSpyroTag_ToyType_Vehicle_UndeadBuggy = 0xC95,
    kTfbSpyroTag_ToyType_Vehicle_WaterFishSub = 0xC96,
    kTfbSpyroTag_ToyType_Vehicle_FireBike = 0xC97,
    kTfbSpyroTag_ToyType_Vehicle_FireCar = 0xC98,
    kTfbSpyroTag_ToyType_Vehicle_EarthTank = 0xC99,
    kTfbSpyroTag_ToyType_Vehicle_EarthTruck = 0xC9A,
    kTfbSpyroTag_ToyType_Vehicle_UndeadCar = 0xC9B,
    kTfbSpyroTag_ToyType_Vehicle_LifeCopter = 0xC9C,
    kTfbSpyroTag_ToyType_Vehicle_WaterTorpedoSub = 0xC9F,
    kTfbSpyroTag_ToyType_Vehicle_AirPlane = 0xCA0,
    kTfbSpyroTag_ToyType_Vehicle_ClownPlane = 0xCA1,
    kTfbSpyroTag_ToyType_Vehicle_TechBike = 0xCA2,
    kTfbSpyroTag_ToyType_Vehicle_TechTruck = 0xCA3,
    kTfbSpyroTag_ToyType_Vehicle_LightPlane = 0xCA4,
    kTfbSpyroTag_ToyType_Vehicle_DarkMantaSub = 0xCA5,
    kTfbSpyroTag_ToyType_Vehicle_MagicSub = 0xCA6,
    kTfbSpyroTag_ToyType_Vehicle_MagicFloat = 0xCA7,
    kTfbSpyroTag_ToyType_Vehicle_DKCart = 0xCA8,
    kTfbSpyroTag_ToyType_Vehicle_LifePlane = 0xCA9,
    kTfbSpyroTag_ToyType_VEHICLE_2015_MAX = 0xCA9,
    kTfbSpyroTag_ToyType_EXPANSION_2013 = 0xCE4,
    kTfbSpyroTag_ToyType_Expansion_SheepWreckIsland = 0xCE4,
    kTfbSpyroTag_ToyType_Expansion_ClockTower = 0xCE5,
    kTfbSpyroTag_ToyType_Expansion_BattleArena1 = 0xCE6,
    kTfbSpyroTag_ToyType_Expansion_BattleArena2 = 0xCE7,
    kTfbSpyroTag_ToyType_EXPANSION_2013_MAX = 0xCE7,
    kTfbSpyroTag_ToyType_CHARACTER_2015 = 0xD48,
    kTfbSpyroTag_ToyType_Character_SoulJam = 0xD48,
    kTfbSpyroTag_ToyType_Character_Lightbulb = 0xD49,
    kTfbSpyroTag_ToyType_Character_InkGirl = 0xD4A,
    kTfbSpyroTag_ToyType_Character_Peacock = 0xD4E,
    kTfbSpyroTag_ToyType_Character_Koala = 0xD53,
    kTfbSpyroTag_ToyType_Character_Nitro = 0xD54,
    kTfbSpyroTag_ToyType_Character_DriverJetVac = 0xD55,
    kTfbSpyroTag_ToyType_Character_DriverTriggerHappy = 0xD56,
    kTfbSpyroTag_ToyType_Character_DriverStealthElf = 0xD57,
    kTfbSpyroTag_ToyType_Character_DriverTerrafin = 0xD58,
    kTfbSpyroTag_ToyType_Character_DriverRollerBrawl = 0xD59,
    kTfbSpyroTag_ToyType_Character_DriverPopFizz = 0xD5C,
    kTfbSpyroTag_ToyType_Character_DriverEruptor = 0xD5D,
    kTfbSpyroTag_ToyType_Character_DriverGillGrunt = 0xD5E,
    kTfbSpyroTag_ToyType_Character_DonkeyKong = 0xD5F,
    kTfbSpyroTag_ToyType_Character_Bowser = 0xD60,
    kTfbSpyroTag_ToyType_Character_AirLock = 0xD61,
    kTfbSpyroTag_ToyType_Character_LightDriver = 0xD62,
    kTfbSpyroTag_ToyType_Character_DarkDriver = 0xD63,
    kTfbSpyroTag_ToyType_Character_LifeBug = 0xD64,
    kTfbSpyroTag_ToyType_CHARACTER_2015_MAX = 0xD64,
    kTfbSpyroTag_ToyType_VILLAIN_DRIVER_2015 = 0xD70,
    kTfbSpyroTag_ToyType_RACING_PACK_AIR_VILLAIN_DRIVER_2015 = 0xD70,
    kTfbSpyroTag_ToyType_RACING_PACK_AIR_PLAYABLE_VILLAIN_DRIVER_2015 = 0xD70,
    kTfbSpyroTag_ToyType_Villain_Driver_ChefPepperJack = 0xD70,
    kTfbSpyroTag_ToyType_Villain_Driver_Stratos = 0xD71,
    kTfbSpyroTag_ToyType_Villain_Driver_Cluck = 0xD72,
    kTfbSpyroTag_ToyType_Villain_Driver_Wolfgang = 0xD73,
    kTfbSpyroTag_ToyType_RACING_PACK_AIR_PLAYABLE_VILLAIN_DRIVER_2015_MAX = 0xD73,
    kTfbSpyroTag_ToyType_Villain_Driver_ThreatPack = 0xD74,
    kTfbSpyroTag_ToyType_Villain_Driver_HoodSickle = 0xD75,
    kTfbSpyroTag_ToyType_Villain_Driver_BadJuju = 0xD76,
    kTfbSpyroTag_ToyType_RACING_PACK_AIR_VILLAIN_DRIVER_2015_MAX = 0xD76,
    kTfbSpyroTag_ToyType_RACING_PACK_LAND_VILLAIN_DRIVER_2015 = 0xD7A,
    kTfbSpyroTag_ToyType_RACING_PACK_LAND_PLAYABLE_VILLAIN_DRIVER_2015 = 0xD7A,
    kTfbSpyroTag_ToyType_Villain_Driver_Glumshanks = 0xD7A,
    kTfbSpyroTag_ToyType_Villain_Driver_KaosAgent = 0xD7B,
    kTfbSpyroTag_ToyType_Villain_Driver_Moneybone = 0xD7C,
    kTfbSpyroTag_ToyType_Villain_Driver_ChompyMage = 0xD7D,
    kTfbSpyroTag_ToyType_RACING_PACK_LAND_PLAYABLE_VILLAIN_DRIVER_2015_MAX = 0xD7D,
    kTfbSpyroTag_ToyType_Villain_Driver_Krankcase = 0xD7E,
    kTfbSpyroTag_ToyType_Villain_Driver_PainYatta = 0xD7F,
    kTfbSpyroTag_ToyType_Villain_Driver_BrocoliGuy = 0xD80,
    kTfbSpyroTag_ToyType_RACING_PACK_LAND_VILLAIN_DRIVER_2015_MAX = 0xD80,
    kTfbSpyroTag_ToyType_RACING_PACK_SEA_VILLAIN_DRIVER_2015 = 0xD84,
    kTfbSpyroTag_ToyType_RACING_PACK_SEA_PLAYABLE_VILLAIN_DRIVER_2015 = 0xD84,
    kTfbSpyroTag_ToyType_Villain_Driver_Mesmeralda = 0xD84,
    kTfbSpyroTag_ToyType_Villain_Driver_FreightBeard = 0xD85,
    kTfbSpyroTag_ToyType_Villain_Driver_GoldenQueen = 0xD86,
    kTfbSpyroTag_ToyType_Villain_Driver_SpellpunkBoss = 0xD87,
    kTfbSpyroTag_ToyType_RACING_PACK_SEA_PLAYABLE_VILLAIN_DRIVER_2015_MAX = 0xD87,
    kTfbSpyroTag_ToyType_Villain_Driver_ChillBill = 0xD88,
    kTfbSpyroTag_ToyType_Villain_Driver_Gulper = 0xD89,
    kTfbSpyroTag_ToyType_Villain_Driver_Noodles = 0xD8A,
    kTfbSpyroTag_ToyType_RACING_PACK_SEA_VILLAIN_DRIVER_2015_MAX = 0xD8A,
    kTfbSpyroTag_ToyType_Villain_Driver_Kaos = 0xD8B,
    kTfbSpyroTag_ToyType_VILLAIN_DRIVER_2015_MAX = 0xD8B,
    kTfbSpyroTag_ToyType_VILLAIN_VEHICLE_2015 = 0xD8E,
    kTfbSpyroTag_ToyType_RACING_PACK_AIR_VILLAIN_VEHICLE_2015 = 0xD8E,
    kTfbSpyroTag_ToyType_RACING_PACK_AIR_PLAYABLE_VILLAIN_VEHICLE_2015 = 0xD8E,
    kTfbSpyroTag_ToyType_Villain_Vehicle_ChefPepperJack = 0xD8E,
    kTfbSpyroTag_ToyType_Villain_Vehicle_Stratos = 0xD8F,
    kTfbSpyroTag_ToyType_Villain_Vehicle_Cluck = 0xD90,
    kTfbSpyroTag_ToyType_Villain_Vehicle_Wolfgang = 0xD91,
    kTfbSpyroTag_ToyType_RACING_PACK_AIR_PLAYABLE_VILLAIN_VEHICLE_2015_MAX = 0xD91,
    kTfbSpyroTag_ToyType_Villain_Vehicle_ThreatPack = 0xD92,
    kTfbSpyroTag_ToyType_Villain_Vehicle_HoodSickle = 0xD93,
    kTfbSpyroTag_ToyType_Villain_Vehicle_BadJuju = 0xD94,
    kTfbSpyroTag_ToyType_RACING_PACK_AIR_VILLAIN_VEHICLE_2015_MAX = 0xD94,
    kTfbSpyroTag_ToyType_RACING_PACK_LAND_VILLAIN_VEHICLE_2015 = 0xD98,
    kTfbSpyroTag_ToyType_RACING_PACK_LAND_PLAYABLE_VILLAIN_VEHICLE_2015 = 0xD98,
    kTfbSpyroTag_ToyType_Villain_Vehicle_Glumshanks = 0xD98,
    kTfbSpyroTag_ToyType_Villain_Vehicle_KaosAgent = 0xD99,
    kTfbSpyroTag_ToyType_Villain_Vehicle_Moneybone = 0xD9A,
    kTfbSpyroTag_ToyType_Villain_Vehicle_ChompyMage = 0xD9B,
    kTfbSpyroTag_ToyType_RACING_PACK_LAND_PLAYABLE_VILLAIN_VEHICLE_2015_MAX = 0xD9B,
    kTfbSpyroTag_ToyType_Villain_Vehicle_Krankcase = 0xD9C,
    kTfbSpyroTag_ToyType_Villain_Vehicle_PainYatta = 0xD9D,
    kTfbSpyroTag_ToyType_Villain_Vehicle_BrocoliGuy = 0xD9E,
    kTfbSpyroTag_ToyType_RACING_PACK_LAND_VILLAIN_VEHICLE_2015_MAX = 0xD9E,
    kTfbSpyroTag_ToyType_RACING_PACK_SEA_VILLAIN_VEHICLE_2015 = 0xDA2,
    kTfbSpyroTag_ToyType_RACING_PACK_SEA_PLAYABLE_VILLAIN_VEHICLE_2015 = 0xDA2,
    kTfbSpyroTag_ToyType_Villain_Vehicle_Mesmeralda = 0xDA2,
    kTfbSpyroTag_ToyType_Villain_Vehicle_FreightBeard = 0xDA3,
    kTfbSpyroTag_ToyType_Villain_Vehicle_GoldenQueen = 0xDA4,
    kTfbSpyroTag_ToyType_Villain_Vehicle_SpellpunkBoss = 0xDA5,
    kTfbSpyroTag_ToyType_RACING_PACK_SEA_PLAYABLE_VILLAIN_VEHICLE_2015_MAX = 0xDA5,
    kTfbSpyroTag_ToyType_Villain_Vehicle_ChillBill = 0xDA6,
    kTfbSpyroTag_ToyType_Villain_Vehicle_Gulper = 0xDA7,
    kTfbSpyroTag_ToyType_Villain_Vehicle_Noodles = 0xDA8,
    kTfbSpyroTag_ToyType_RACING_PACK_SEA_VILLAIN_VEHICLE_2015_MAX = 0xDA8,
    kTfbSpyroTag_ToyType_Villain_Vehicle_Kaos = 0xDA9,
    kTfbSpyroTag_ToyType_VILLAIN_VEHICLE_2015_MAX = 0xDA9,
    kTfbSpyroTag_ToyType_RACING_PACK_2015 = 0xDAC,
    kTfbSpyroTag_ToyType_Racing_Pack_Sky = 0xDAC,
    kTfbSpyroTag_ToyType_Racing_Pack_Land = 0xDAD,
    kTfbSpyroTag_ToyType_Racing_Pack_Sea = 0xDAE,
    kTfbSpyroTag_ToyType_RACING_PACK_2015_MAX = 0xDAE,
    kTfbSpyroTag_ToyType_Kaos_Trophy = 0xDAF,
    kTfbSpyroTag_ToyType_CHARACTER_2016 = 0x1194,
    kTfbSpyroTag_ToyType_Character_Fusion = 0x1194,
    kTfbSpyroTag_ToyType_Character_Synergy = 0x1195,
    kTfbSpyroTag_ToyType_Character_Unity = 0x1196,
    kTfbSpyroTag_ToyType_Character_BlueFalcon = 0x1197,
    kTfbSpyroTag_ToyType_Character_Prototype_00 = 0x1198,
    kTfbSpyroTag_ToyType_Character_Prototype_01 = 0x1199,
    kTfbSpyroTag_ToyType_Character_Prototype_02 = 0x119A,
    kTfbSpyroTag_ToyType_Character_Prototype_03 = 0x119B,
    kTfbSpyroTag_ToyType_Character_Prototype_04 = 0x119C,
    kTfbSpyroTag_ToyType_Character_Prototype_05 = 0x119D,
    kTfbSpyroTag_ToyType_Character_Prototype_06 = 0x119E,
    kTfbSpyroTag_ToyType_Character_Prototype_07 = 0x119F,
    kTfbSpyroTag_ToyType_Character_Prototype_08 = 0x11A0,
    kTfbSpyroTag_ToyType_Character_Prototype_09 = 0x11A1,
    kTfbSpyroTag_ToyType_Character_Prototype_10 = 0x11A2,
    kTfbSpyroTag_ToyType_Character_Prototype_11 = 0x11A3,
    kTfbSpyroTag_ToyType_Character_Prototype_12 = 0x11A4,
    kTfbSpyroTag_ToyType_Character_Prototype_13 = 0x11A5,
    kTfbSpyroTag_ToyType_Character_Prototype_14 = 0x11A6,
    kTfbSpyroTag_ToyType_Character_SmallGeneric_Base = 0x11A7,
    kTfbSpyroTag_ToyType_Character_MediumGeneric_Base = 0x11A8,
    kTfbSpyroTag_ToyType_Character_LargeGeneric_Base = 0x11A9,
    kTfbSpyroTag_ToyType_CHARACTER_2016_MAX = 0x11A9,
    kTfbSpyroTag_ToyType_MIN = 0x0,
    kTfbSpyroTag_ToyType_MAX = 0x1388,
    kTfbSpyroTag_ToyType_UNKNOWN = 0xFFFFFFFF
};

class tfbSpyroTag : tfbPortalDebug {
  public:
    class Configuration {
      public:
        int autoReadTagLevel;
    };
    enum DataType {
        kDataTypeTagHeader = 0,
        kDataTypeAreaHeader = 1,
        kDataTypeMagicMoment = 2,
        kDataTypeRemainingData = 3,
        kDataTypeMagicMoment2 = 4,
        kDataTypeRemainingData2 = 5,
        kDataTypeDataRegion2 = 6,
    };
    enum SaveState {
        kSaveStateInactive = 0,
        kSaveStateLoad = 1,
        kSaveStateSave = 2,
        kSaveStateActive = 3,
        kSaveStateLoadError = 4,
        kSaveStateSaveError = 5,
        kSaveStateInactkSaveStateBadParamErrorive = 6,
        kSaveStateGeneralError = 7,
        kSaveStateChecksumError = 8,
        kSaveStateNotReadyError = 9,
    };
    enum SaveType {
        kSaveTypeTagHeader = 0,
        kSaveTypeMagicMoment = 1,
        kSaveTypeRemainingData = 2,
        kSaveTypeRaw = 3,
        kSaveTypeSpyroData = 4,
        kSaveTypeSpyroReset = 5,
        kSaveTypeSpyroFormat = 6,
        kSaveTypeSpyroPermify = 7,
        kSaveTypeVerifySecurity = 8,
        kSaveTypeSpecialFeature = 9,
        kSaveTypePR_Event = 10,
        kSaveTypeRecover = 11,
        kSaveTypeOwnerId = 12,
    };
    enum StateMachineEvent {
        smeContinue = 0,
        smeComplete = 1,
        smeError = 2,
    };
    class TagDataValidator {
      public:
        int mNumberOfRegions;
        unsigned int mTagStatus;
        unsigned int mSectorKeyBlocksValid;
        unsigned int mRegionStatus[8];
        unsigned char mBlockIsZero[8];
        unsigned char mRegionBlockBase[8];
        unsigned char mRegionBlockCount[8];

        void copyBlocks(unsigned char* dst, unsigned int dstSize, unsigned char* tagData, unsigned int blockIndex,
          unsigned int blockCount);
        void validate(unsigned char* tagData);
    };

    static DataRegion _dataRegions[];

    tfbSpyroTag();
    ~tfbSpyroTag();
    static bool getChecksumInfo(DataType type, int regionIndex, unsigned int& checksumOffset, unsigned int& dataOffset,
      unsigned int& dataLength);
    bool computeChecksum(DataType type, int regionIndex, const void* memoryIn, unsigned short& checksum);
    bool getBlockRange(DataType type, int regionIndex, int area, unsigned int& offset, unsigned int& count);
    SaveState getState() const;
    void setState(SaveState newState);
    bool isUnreadable(unsigned int block) const;
    void setUnreadable(unsigned int block);
    bool isForceZero(unsigned int block) const;
    void setForceZeroRegion(int regionIndex, int area, bool forceZero);
    void setForceZero(unsigned int block, bool forceZero);
    bool isValid(DataType type, int regionIndex, int area) const;
    bool setValid(DataType type, bool valid, int regionIndex, int area);
    bool isChecked(DataType type, int regionIndex, int area) const;
    bool setChecked(DataType type, bool checked, int regionIndex, int area);
    int getActiveArea(int regionIndex) const;
    void setActiveArea(int regionIndex, int area);
    unsigned char getSequence(int regionIndex, int area);
    bool validateChecksum(DataType type, int regionIndex, int area);
    bool isBlockAllZeros(unsigned int block, int area);
    void loadImmediate();
    bool prepareDataAreaHeader(void* areaMem, unsigned char areaSequence);
    bool prepareRegion(int regionIndex, void* areaMemory, unsigned char areaSequence);
    bool shouldWriteRegion(int regionIndex) const;
    void propagateReset(int startingRegion);
    void markAreaForReset(int regionIndex, int areaIndex);
    void clearAreaForReset(int regionIndex, int areaIndex);
    unsigned int copyBlocks(unsigned char* saveMem, unsigned int saveSize, unsigned int blockOffset, unsigned int blockCount);
    bool requestIO(unsigned int offset, const void* memory, unsigned int size);
    int writeBlocks(const unsigned char* srcMem, const unsigned char* tagMem, unsigned int tagBlockOffset,
      unsigned int& reqBlockOffset, unsigned int& reqBlockCount);
    int getBlockReady(unsigned int blockIndex);
    void saveSpyroData();
    StateMachineEvent saveSpyroData_prepareData();
    StateMachineEvent saveSpyroData_SetWriteRegionData(bool start);
    StateMachineEvent saveSpyroData_WriteRegionData();
    StateMachineEvent saveSpyroData_SetWriteRegionHeaders(bool start);
    StateMachineEvent saveSpyroData_WriteRegionHeaders();
    StateMachineEvent saveSpyroData_Write();
    StateMachineEvent saveSpyroData_WaitForCompletion();
    StateMachineEvent saveSpyroData_WriteZeros();
    void setupForNextResetWrite(bool start);
    void resetSpyroTag();
    void recoverSpyroTag_NextArea(bool start);
    int recoverSpytoTag_writeZeroArea();
    void recoverSpyroTag();
    void saveOwnerId();
    void lazyWrite();
    void load(SaveType requestType, void* saveMemory, unsigned int saveSize, unsigned int saveOffset);
    void save(SaveType requestType, const void* saveMemory, unsigned int saveSize, unsigned int saveOffset, void* workMemory,
      unsigned int workSize);
    void clearErrors();
    tfbRfidTag::Presence getPresence() const;
    void update();
    static void setConfiguration(const Configuration& configIn);
    void cancelIo();
    StateMachineEvent prepareIo();
    StateMachineEvent prepareReadByMask(unsigned char* maskArray, bool readSectorKeyBlocks);
    StateMachineEvent prepareRead(unsigned int blockIndex, unsigned int blockCount, bool readSectorKeyBlocks);
    void resetValidation();
    void reset();
    void setRfidTag(tfbRfidTag* rfidTag);
    tfbRfidTag* getRfidTag() const;
    void setIoReqBit(unsigned int block);
    void clearIoReqBit(unsigned int block);
    bool getIoReqBit(unsigned int block) const;
    bool getNextIoReqBlock(unsigned int& block);
    unsigned short computeTagHeaderChecksum(const tfbSpyroTag_TagHeader& rd);
    unsigned short computeAreaHeaderChecksum(const tfbSpyroTag_DataAreaHeader& rd);
    unsigned short computeMagicMomentChecksum(const tfbSpyroTag_MagicMomentData& rd);
    unsigned short computeRemainingDataChecksum(const tfbSpyroTag_RemainingData& rd);
    unsigned short computeDataRegionChecksum(int regionIndex, const unsigned char* region);
    bool blockIsZero(void* blockData, unsigned int blockIndex, tfbSpyroTag_TagHeader* aHdr);
    static bool isShapeshifterPart(kTfbSpyroTag_ToyType toyType);
    static void setDataRegionSizeInternal(int regionIndex, unsigned int mmBc, unsigned int rdBc);
    static unsigned int calculateSaveSize(SaveType reqType);
    static unsigned int calculateWorkSize(SaveType reqtype);
    void aggregateRegionStatusBits();
    StateMachineEvent updateCheckIo();
    StateMachineEvent setInternalStateError(SaveState ss);
    StateMachineEvent setInternalStateNoTag();
    StateMachineEvent updateInternalStateNoTag();
    StateMachineEvent setInternalStateWaitForTagInactive();
    StateMachineEvent updateInternalStateWaitForTagInactive();
    StateMachineEvent setInternalStateReadTagHeader();
    StateMachineEvent updateInternalStateReadTagHeader();
    StateMachineEvent processTagHeader();
    StateMachineEvent setInternalStateReadRegionHeaders(bool start);
    StateMachineEvent updateInternalStateReadRegionHeaders();
    StateMachineEvent processRegionHeaders();
    StateMachineEvent processRegionHeader1();
    StateMachineEvent processRegionHeaderN();
    StateMachineEvent setInternalStateReadMagicMoments(bool start);
    StateMachineEvent updateInternalStateReadMagicMoments();
    StateMachineEvent processMagicMoments();
    StateMachineEvent setInternalStateReadRemainingData(bool start);
    StateMachineEvent updateInternalStateReadRemainingData();
    StateMachineEvent processRemainingData();
    StateMachineEvent setInternalStateVerifySecurity();
    StateMachineEvent updateInternalStateVerifySecurity();
    StateMachineEvent verifySecurity();
    StateMachineEvent setInternalStateReadRestOfTag();
    StateMachineEvent updateInternalStateReadRestOfTag();
    StateMachineEvent setInternalStateReadBlock(unsigned int aBlock);
    StateMachineEvent updateInternalStateReadBlock();
    StateMachineEvent updateInternalStateWrite();
    StateMachineEvent setInternalStateIdle();
    StateMachineEvent updateInternalStateIdle();
    StateMachineEvent resetArea(bool start);
    int writeZeroArea();
    int writeZeroBlock(unsigned int block);
    static unsigned int get16(const void* mem);
    static unsigned int get32(const void* mem);
    static bool set32(void* mem, unsigned int val);
    void do_vprint(const char* str, va_list args, bool important) const;
    static int getDataRegionCount();

  private:
    static tfbSpyroTag* _spyroTags[];
    static const DataRegionDef _dataRegionDefs[];
    static bool _spyroTagsInitialized;
    static Configuration _configuration;
    DataRegionStatus _dataRegionStatus[8];
    tfbRfidTag* _rfidTag;
    InternalState _internalState;
    InternalState _nextState;
    int _spyroTagIndex;
    SaveState _saveState;
    SaveType _saveType;
    void* _saveMemory;
    unsigned int _saveOffset;
    unsigned int _saveSize;
    void* workMemory;
    bool _isWrite;
    bool _ioActive;
    bool _sectorKeyBlockIo;
    unsigned int _checkMask;
    unsigned int _validMask;
    int _saveStage;
    int _ioErrors;
    unsigned int _ioReqBlockStart;
    unsigned int _ioReqBlockCount;
    unsigned int _ioReqOffset;
    unsigned int _ioReqSize;
    void* _ioReqMemory;
    int _ioRegion;
    int _ioArea;
    int _needsResetCount;
    int _readPriority;
    unsigned char _unreadable[8];
    unsigned char _forceZero[8];
    unsigned char _ioReqMask[8];
    TagDataValidator _validator;
};
