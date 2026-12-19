#pragma once

#include <wn/wn_weapon_builder.h>

#if defined(WN_DIDDY_GUN_UNIT) || defined(WN_DIDDY_GUN_FIGHTER_TU)
// The article unit (WN_DIDDY_GUN_UNIT) and the fighter unit (WN_DIDDY_GUN_FIGHTER_TU, which owns a weak copy of the
// destructor) build the real class; every other unit sees the call-side view below.
#ifdef WN_DIDDY_GUN_UNIT
#include <wn/zelda/wn_zelda_lighting_bow.h>
#endif

// HYPOTHESIS: layout of the untouched part of the static article data (as the other articles' data blocks); the
// constructor reads only the resource group number.
struct wnDiddyGunData {
    s32 m_resGroupNo;
    u8 unk4[0x30];
};
struct wnArticleBuildInfo;

// The popgun in Diddy's hand: no kinetic, posture, ground, situation, collision or damage modules; a full visibility
// module, a color blend module, three motions and three statuses (template arguments from the link map names of the
// module getters the original builder constructor calls).
class wnDiddyGunModuleAccesserBuildConfig : public wnCommonBuildConfig {
public:
    typedef soInsideEventManageModuleBuildConfig<16, 32, 4, 2, 4, 4, 4, 5, 2, 4, 4, 4, 4, 4, 1, 1, 0, 0, 0,
                                                 wnInsideEventManageModuleTypes> InsideEventManageModuleBuildConfig;
    typedef soModelModuleBuildConfig<5, 0, soModelModuleImpl> ModelModuleBuildConfig;
    typedef soMotionModuleBuildConfig<3, soMotionModuleImpl, 0, 0, soTransitionModuleBuildConfig<wnMotionTransitionTypeList>,
                                      soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> > MotionModuleBuildConfig;
    typedef soPostureModuleBuildConfigNull PostureModuleBuildConfig;
    typedef soGroundModuleBuildConfigNull GroundModuleBuildConfig;
    typedef soSituationModuleBuildConfigNull SituationModuleBuildConfig;
    typedef soCollisionAttackModuleBuildConfigNull CollisionAttackModuleBuildConfig;
    typedef soCollisionHitModuleBuildConfigNull CollisionHitModuleBuildConfig;
    typedef soDamageModuleBuildConfigNull DamageModuleBuildConfig;
    typedef soVisibilityModuleBuildConfig<soVisibilityModuleImpl, 1> VisibilityModuleBuildConfig;
    typedef soLinkModuleBuildConfigCap<5, soLinkModuleImpl> LinkModuleBuildConfig;
    typedef wnStatusModuleBuildConfig<3, soGeneralWorkBuildConfig<2, 2, 1>, 3,
                                      soTransitionModuleBuildConfig<wnStatusTransitionTypeList> > StatusModuleBuildConfig;
    typedef soKineticModuleBuildConfigNull KineticModuleBuildConfig;
    typedef soColorBlendModuleBuildConfig<-1, 0, soColorBlendModuleImpl> ColorBlendModuleBuildConfig;
    typedef wnAnimCmdModuleSubBuildConfigDefault<1, 3, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0> AnimCmdModuleSubBuildConfig;
#ifdef WN_DIDDY_GUN_UNIT
    typedef soGenerateArticleManageModuleBuilder<soGenerateArticleManageModuleBuildConfigNull> GenerateArticleManageModuleBuilder;
#endif
};

#ifdef WN_DIDDY_GUN_UNIT
// The generic builder's member layout, spelled out so that the constructor can be defined by hand
// (wn_zelda_lighting_bow_builder_ctor.h).
template <>
class soModuleAccesserBuilder<wnDiddyGunModuleAccesserBuildConfig> : public utUnCopyable {
public:
    typedef wnDiddyGunModuleAccesserBuildConfig BC;
    WN_ZELDA_LIGHTING_BOW_BUILDER_MEMBERS

    soModuleAccesserBuilder(StageObject* owner, const wnModuleAccesserBuildData& bd);
    // BYTES: the weapon builder destructors call this teardown out of line (the unit keeps one weak copy).
    ~soModuleAccesserBuilder() __attribute__((never_inline)) { }
    soModuleAccesser* getModuleAccesser(); // BYTES: defined in wn_zelda_lighting_bow_builder_ctor.h (emission order)
};
#endif

#ifdef WN_DIDDY_GUN_FIGHTER_TU
#include <ft/builder/ft_dol_instances.h>
// The three status-process slots are the sora_melee vector: the popgun teardown calls its destructor.
FT_DOL_ARRAY_VECTOR(soStatusUniqProcess*, 3);
// The popgun's three-status builder is followed by the empty null kinetic builder, so it ends without the tail word (what
// WN_STATUS_NO_TAIL selects for a whole unit; wn/snake/wn_snake_status_builder.h). Specialized for this config so
// ft_diddy.cpp keeps the tail word of the fighter's own status builder.
template <>
class soStatusModuleBuilder<wnDiddyGunModuleAccesserBuildConfig::StatusModuleBuildConfig> {
    soArrayContractibleTable<const soStatusData> m_statusTable;
    soGeneralWorkBuilder<soGeneralWorkBuildConfig<2, 2, 1> > m_generalWorkBuilder;
    soTransitionModuleBuilder<soTransitionModuleBuildConfig<wnStatusTransitionTypeList> > m_transitionBuilder;
    soArraySelectHolder<1, soArrayVector<soStatusUniqProcess*, 3>, soSingletonHolder<soArrayNull<soStatusUniqProcess*> > > m_uniqProcs;
    soArrayQueueImpl<soArrayVector<s32, 1> > m_changeRequests;
    soStatusModuleImpl m_module;
public:
    soStatusModuleBuilder(soModuleAccesser* acc, const soStatusData* statusData, void* preCheckData) :
        m_statusTable(statusData, 3), m_generalWorkBuilder(), m_transitionBuilder(), m_uniqProcs(), m_changeRequests(-1),
        m_module(acc, &m_statusTable, (soArray<soStatusUniqProcess*>*)m_uniqProcs.get(), m_generalWorkBuilder.getModule(),
                 m_transitionBuilder.getModule(), &m_changeRequests, preCheckData, 3, 1) { }
    soStatusModule* getModule() { return &m_module; }
};
#endif

class wnDiddyGun : public wnWeaponBuilder<wnDiddyGunModuleAccesserBuildConfig> {
public:
    wnDiddyGun(s32 articleId, const wnArticleBuildInfo& info, const wnDiddyGunData* data);
#ifdef WN_DIDDY_GUN_UNIT
    virtual ~wnDiddyGun();
#else
    virtual ~wnDiddyGun() { }
#endif
    void activate(int founderTaskId, int resourceId, bool constraint, int nodeId);
    virtual void notifyEventLink(soLinkEventArgs* event, soModuleAccesser* moduleAccesser, StageObject* sender, int selector);
};
#else
// HYPOTHESIS: the article data type the class info fetches for kind 54 (the map names the accesser
// getWeaponData68); only passed as a pointer, the layout is unreconstructed (mirror of the blaster family's
// data role).
struct wnDiddyGunData;
struct wnArticleBuildInfo;

// Extent known from the class info createArray allocation (0x1CB4); the internal layout and the builder
// chain stay blob-provided until the constructor is reconstructed.
class wnDiddyGun : public Weapon {
    u8 m_storage[0x1CB4 - sizeof(Weapon)];
public:
    // The body lives in the module blob; declared so the class info's createArray can construct articles.
    wnDiddyGun(s32 articleId, const wnArticleBuildInfo& info, const wnDiddyGunData* data);
    virtual ~wnDiddyGun();
    void activate(int founderTaskId, int resourceId, bool constraint, int nodeId);
    virtual void notifyEventLink(soLinkEventArgs* event, soModuleAccesser* moduleAccesser, StageObject* sender, int selector);
};
#endif
#ifndef WN_DIDDY_GUN_FIGHTER_TU
static_assert(sizeof(wnDiddyGun) == 0x1CB4, "Diddy popgun article extent");
#endif
