#pragma once

#include <revolution/OS/OSError.h>
#include <ft/ft_common_data_accesser.h>
#include <sr/sr_common.h>
#include <types.h>
#include <wn/wn_article_build_info.h>
#include <wn/wn_class_info.h>

// HYPOTHESIS: the blaster class infos fetch their article data through g_ftCommonDataAccesser (the module
// map names the call targets getWeaponData6/13/48/49/53/54/56/57/66/68/74/81/85/89/91/101/109/121/135/144 family, plus 31/39/41/51/52/82/86/105/119/150 for the units below, all in a 151-entry overload family whose C++
// signature is not recoverable), so the accessers get referenced by their unmangled names.

// The article classes the dispatch below selects on; the instantiating unit includes its article
// header, which declares the class with this name (the layout is not needed here, only the pointer type).
class wnFoxBlasterBullet;
class wnWolfBlasterBullet;
class wnFoxBlaster;
class wnFalcoBlaster;
class wnFalcoBlasterBullet;
class wnWolfBlaster;
class wnLinkBowArrow;
class wnSamusCShot;
class wnPitBowArrow;
class wnToonLinkBowArrow;
class wnSZerosuitParalyzer;
class wnSheikNeedle;
class wnGameWatchSausage;
class wnYoshiTamago;
class wnKirbyPikmin;
class wnNessPKFlash;
class wnLucasPKFlash;
class wnDededeStarmissile;
class wnDiddyGun;
class wnMarioFireball;
class wnLuigiFireball;
class wnSZerosuitParalyzerBullet;
class wnFoxLandMasterShell;
class wnFoxLandMaster;
class wnPikachuThunderJolt2;
class wnPikachuThunderJolt;
class wnSheikNeedleHave;
class wnPopoIceShot;
class wnPokeFushigisouSeed;
class wnPokeZenigameWater;
class wnLucarioAuraBall;
class wnKoopaBreath;
struct wnKoopaBreathData;
class wnDummyFighter;
class wnPeachKinopio;
class wnLinkBow;
class wnToonLinkBow;
class wnPitBow;

// Article-type dispatch so the template below picks the right family's accesser: kinds 0 (Mario fireball)
// and 149 (Luigi fireball) share wnMarioFireballData but their createArrays call different accessers,
// so the key is the article class. HYPOTHESIS: helper name; it is inline and leaves no symbol.
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnFoxBlasterBullet*) {
    return g_ftCommonDataAccesser.getWeaponData49(static_cast<ftKind>(subKind), resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnWolfBlasterBullet*) {
    return g_ftCommonDataAccesser.getWeaponData57(static_cast<ftKind>(subKind), resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnFoxBlaster*) {
    return g_ftCommonDataAccesser.getWeaponData48(static_cast<ftKind>(subKind), resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnFalcoBlaster*) {
    return g_ftCommonDataAccesser.getWeaponData53(static_cast<ftKind>(subKind), resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnFalcoBlasterBullet*) {
    return g_ftCommonDataAccesser.getWeaponData54(static_cast<ftKind>(subKind), resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnWolfBlaster*) {
    return g_ftCommonDataAccesser.getWeaponData56(static_cast<ftKind>(subKind), resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnLinkBowArrow*) {
    return g_ftCommonDataAccesser.getWeaponData<wnLinkBowArrowData>(subKind, resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnSamusCShot*) {
    return g_ftCommonDataAccesser.getWeaponData109(static_cast<ftKind>(subKind), resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnPitBowArrow*) {
    return g_ftCommonDataAccesser.getWeaponData101(static_cast<ftKind>(subKind), resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnToonLinkBowArrow*) {
    return g_ftCommonDataAccesser.getWeaponData<wnToonLinkBowArrowData>(subKind, resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnSZerosuitParalyzer*) {
    return g_ftCommonDataAccesser.getWeaponData<wnSZerosuitParalyzerData>(subKind, resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnSheikNeedle*) {
    return g_ftCommonDataAccesser.getWeaponData<wnSheikNeedleData>(subKind, resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnGameWatchSausage*) {
    return g_ftCommonDataAccesser.getWeaponData135(static_cast<ftKind>(subKind), resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnYoshiTamago*) {
    return g_ftCommonDataAccesser.getWeaponData<wnYoshiTamagoData>(subKind, resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnKirbyPikmin*) {
    return g_ftCommonDataAccesser.getWeaponData<wnKirbyPikminData>(subKind, resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnNessPKFlash*) {
    return g_ftCommonDataAccesser.getWeaponData121(static_cast<ftKind>(subKind), resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnLucasPKFlash*) {
    return g_ftCommonDataAccesser.getWeaponData91(static_cast<ftKind>(subKind), resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnDededeStarmissile*) {
    return g_ftCommonDataAccesser.getWeaponData66(static_cast<ftKind>(subKind), resourceGroup);
}

inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnDiddyGun*) {
    return g_ftCommonDataAccesser.getWeaponData68(static_cast<ftKind>(subKind), resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnMarioFireball*) {
    return g_ftCommonDataAccesser.getWeaponData7(static_cast<ftKind>(subKind), resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnLuigiFireball*) {
    return g_ftCommonDataAccesser.getWeaponData89(static_cast<ftKind>(subKind), resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnSZerosuitParalyzerBullet*) {
    return g_ftCommonDataAccesser.getWeaponData82(static_cast<ftKind>(subKind), resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnFoxLandMaster*) {
    return g_ftCommonDataAccesser.getWeaponData51(static_cast<ftKind>(subKind), resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnFoxLandMasterShell*) {
    return g_ftCommonDataAccesser.getWeaponData<wnFoxLandMasterShellData>(subKind, resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnPikachuThunderJolt2*) {
    return g_ftCommonDataAccesser.getWeaponData31(static_cast<ftKind>(subKind), resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnPikachuThunderJolt*) {
    return g_ftCommonDataAccesser.getWeaponData30(static_cast<ftKind>(subKind), resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnSheikNeedleHave*) {
    return g_ftCommonDataAccesser.getWeaponData86(static_cast<ftKind>(subKind), resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnPopoIceShot*) {
    return g_ftCommonDataAccesser.getWeaponData105(static_cast<ftKind>(subKind), resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnPokeFushigisouSeed*) {
    return g_ftCommonDataAccesser.getWeaponData<wnPokeFushigisouSeedData>(subKind, resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnPokeZenigameWater*) {
    return g_ftCommonDataAccesser.getWeaponData<wnPokeZenigameWaterData>(subKind, resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnLucarioAuraBall*) {
    return g_ftCommonDataAccesser.getWeaponData<wnLucarioAuraBallData>(subKind, resourceGroup);
}
#ifdef WN_POKE_LIZARDON_BREATH_BUILD
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnPokeLizardonBreath*) {
    return g_ftCommonDataAccesser.getWeaponData<wnPokeLizardonBreathData>(subKind, resourceGroup);
}
#endif
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnKoopaBreath*) {
    return g_ftCommonDataAccesser.getWeaponData<wnKoopaBreathData>(subKind, resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnDummyFighter*) {
    return g_ftCommonDataAccesser.getWeaponData<wnDummyFighterData>(subKind, resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnPeachKinopio*) {
    return g_ftCommonDataAccesser.getWeaponData98(static_cast<ftKind>(subKind), resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnLinkBow*) {
    return g_ftCommonDataAccesser.getWeaponData<wnLinkBowData>(subKind, resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnToonLinkBow*) {
    return g_ftCommonDataAccesser.getWeaponData<wnToonLinkBowData>(subKind, resourceGroup);
}
inline const void* wnFetchBlasterBulletData(s32 subKind, bool* resourceGroup, const wnPitBow*) {
    return g_ftCommonDataAccesser.getWeaponData100(static_cast<ftKind>(subKind), resourceGroup);
}

// Class info for one article kind: registers itself in the class info table during static initialization
// and builds the article array when the article manager asks for it.
//   K: article kind (30/31 Fox, 35/36 Falco, 38/39 Wolf; blaster first, bullet second; plus 5 Link,
//      83 Samus, 91 Pit, 140 Toon Link one-shot articles, 53/60/68/77/98/102/117/150 single-kind articles, 54 Diddy popgun, 149 Luigi fireball, 10 Pikachu thunder jolt 2, 64 Zerosuit paralyzer bullet, 69 Sheik held needle, 74/95 Pokemon seed and water gun, 99 Lucario aura ball, 109 Popo ice shot, 152 dummy fighter, 93 Peach Kinopio, 0 Mario fireball, 4 Link bow, 139 Toon Link bow, 90 Pit bow.
//   T: article class, D: the data type its constructor consumes.
// HYPOTHESIS: template spelling; the data strings prove the instantiation
// wnClassInfoImpl<31, wnFoxBlasterBullet, wnFoxBlasterBulletData>.
template <s32 K, class T, class D>
class wnClassInfoImpl : public wnClassInfo {
public:
    wnClassInfoImpl() {
        setClassInfo(K, this);
    }

    ~wnClassInfoImpl() {
        setClassInfo(K, &g_wnClassInfoNull);
    }

    virtual void createArray(s32 count, s32 heapType, s32 articleId, const wnArticleBuildInfo& info,
                             wnArticleList* list) const {
        bool found = false;
        const D* data = static_cast<const D*>(
            wnFetchBlasterBulletData(info.kindInfo->subKind, &found, static_cast<const T*>(nullptr)));
        for (s32 i = 0; i < count; i++) {
            // The Heaps::HeapType placement form passes sizeof(T) implicitly and returns null on failure.
            T* article = new ((Heaps::HeapType)heapType) T(articleId, info, data);
            if (article == nullptr) {
                OSReport("wnClassInfoImpl::createArray allocation fail\n");
            } else {
                soArticle* entry = static_cast<soArticle*>(article);
                list->insert(entry);
            }
        }
    }
};
