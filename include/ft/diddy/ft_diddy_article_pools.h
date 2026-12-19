#pragma once

// The articles Diddy owns and the mediator that hands them out. The pools are chained base first (see
// include/wn/wn_article_pool.h).
// HYPOTHESIS: all class names that are not in the module map.

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

class Vec3f;
struct wnDiddyGunData;
struct wnDiddyBarrelData;
struct wnDiddyPeanutsData;
struct wnDiddyExplosionData;

// The peanut popgun (the class is in sora_melee): the full type, so that the fighter owns the weak copy of its destructor.
#define WN_WEAPON_BUILDER
#define WN_DIDDY_GUN_FIGHTER_TU
#include <wn/wn_module_accesser_builder.h>
// The popgun's teardown calls sora_melee's event unit teardown for these observer lists out of line (the same declarations
// as ft/koopa/ft_koopa_event_units.h and ft_donkey_article_pools.h).
#include <ft/koopa/ft_koopa_event_units.h>
template <> class soEventUnitWithWorkArea<soModelEventObserver, 5> : public soEventUnitImpl<soModelEventObserver> {
    soInstanceManagerFullPropertyVector<soModelEventObserver*, 5> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soModelEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
#include <wn/diddy/wn_diddy_gun.h>

// The barrel rocket (the class is in the REL, wn_diddy_barrel). Opaque shell for the same reason.
class wnDiddyBarrel : public Weapon {
    u8 m_unreconstructed[0x25F0 - sizeof(Weapon)];
public:
    wnDiddyBarrel(s32 articleId, const wnArticleBuildInfo& info, const wnDiddyBarrelData* data);
    virtual ~wnDiddyBarrel();
    void activate(int founderTaskId, int resourceId, int team, float lr, Vec3f* pos, Vec2f* speed, float rot, bool unk5);
    void shoot(Vec3f* pos, Vec2f* speed, float lr, float rot, float angle, bool unk5);
};
static_assert(sizeof(wnDiddyBarrel) == 0x25F0, "wnDiddyBarrel layout is wrong!");

// The peanuts (the class is in sora_melee). Opaque shell for the same reason.
class wnDiddyPeanuts : public Weapon {
    u8 m_unreconstructed[0x1FB4 - sizeof(Weapon)];
public:
    wnDiddyPeanuts(s32 articleId, const wnArticleBuildInfo& info, const wnDiddyPeanutsData* data);
    virtual ~wnDiddyPeanuts();
    void activate(int founderTaskId, int resourceId, int team, float lr, Vec3f* pos, Vec2f* speed);
};
static_assert(sizeof(wnDiddyPeanuts) == 0x1FB4, "wnDiddyPeanuts layout is wrong!");

// The explosion of the peanut (the class is in the REL). Opaque shell for the same reason.
class wnDiddyExplosion : public Weapon {
    u8 m_unreconstructed[0x1F98 - sizeof(Weapon)];
public:
    wnDiddyExplosion(s32 articleId, const wnArticleBuildInfo& info, const wnDiddyExplosionData* data);
    virtual ~wnDiddyExplosion();
    void activate(int founderTaskId, int team, float lr, Vec3f* position);
};
static_assert(sizeof(wnDiddyExplosion) == 0x1F98, "wnDiddyExplosion layout is wrong!");

typedef wnArticleHierarchy<wnDiddyExplosion, 1, soInstancePoolRoot> ftDiddyExplosionPool;
typedef wnArticleHierarchy<wnDiddyPeanuts, 10, ftDiddyExplosionPool> ftDiddyPeanutsPool;
typedef wnArticleHierarchy<wnDiddyBarrel, 2, ftDiddyPeanutsPool> ftDiddyBarrelPool;
typedef wnArticleHierarchy<wnDiddyGun, 2, ftDiddyBarrelPool> ftDiddyGunPool;

class ftDiddyArticleMediator : public soArticleMediator {
    ftDiddyGunPool m_pools;
    u8 m_autoRecycle;
    // The slot members (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain.
    WN_ARTICLE_SLOT_FRIENDS
public:
    ftDiddyArticleMediator(soModuleAccesser* acc) : soArticleMediator(acc), m_pools(acc), m_autoRecycle(false) { }
    virtual ~ftDiddyArticleMediator();
    virtual soArticle* generate(s32 articleId, soModuleAccesser* acc);
    virtual bool shoot(soModuleAccesser* acc, soArticle* article);
    virtual s32 getMediateNum();
    virtual void setAutoRecycle(bool enabled);
    virtual void deactivate();
    virtual s32 getGenerateMaxNum(s32 articleId);
    virtual s32 getActiveNum(soModuleAccesser* acc, s32 articleId);
    virtual bool isGeneratable(soModuleAccesser* acc, s32 articleId);
};

// The lists of the module live in sora_melee (only declared here).
FT_DOL_ARRAY_VECTOR(soArticle*, 15);

typedef wnArticleManageModuleBuilder<ftDiddyArticleMediator, 15> ftDiddyArticleManageModuleBuilder;
static_assert(sizeof(ftDiddyArticleManageModuleBuilder) == 0x1E400, "Diddy article manage builder layout is wrong!");
