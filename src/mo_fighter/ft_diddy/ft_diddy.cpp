#define SO_CATCH_MODULE_CLING_SLOTS
#define FT_POOL_ROOT_NONPOLYMORPHIC
#define SO_GENERAL_WORK_BOUNDED_CLEAR
#define FT_SOUND_GENERATOR_DTOR_NOINLINE
#define SO_SOUND_3D_GENERATOR_ACCESSER_INLINE_DTOR // the popgun teardown expands the empty generator teardown
#define MT_VEC3F_CTOR_NOINLINE
#define MT_VEC3F_ASSIGN_NOINLINE
#define SO_ARRAY_SPLIT_VECTOR_CTOR
#define FT_DIDDY_ARTICLE_POOLS
#define WN_WEAPON_NO_COMMON_ENERGIES // the popgun has no kinetic module, so its weapon builder adds no energies
#define WN_ARTICLE_MANAGE_BUILDER_OUT_OF_LINE
#define FT_PARAM_ACCESSER_TYPED_DTOR
#define FT_TEAM_TYPED_INTERFACE
#define FT_KINETIC_IMPL_DTOR_INLINE
#define FT_MODULE_ACCESSER_BUILDER_BASE_BUILD_DATA // the builder takes the base build data: its slope limit literal (20.0) stays in the pool
#include <so/so_instance_manager.h>
class soAnimCmdControlUnit;
// BYTES: the control-unit manager's base teardown is a call (the map names the 0x40-byte copy at 0x3C4C
// soInstanceManagerFullProperty<soAnimCmdControlUnit>::~; the 11-unit manager destructor is 0x70 bytes) while both kinetic
// energy managers inline theirs (0x60 bytes, no copy). SO_INSTANCE_MANAGER_FULL_PROPERTY_DTOR_OUT_OF_LINE is unit-wide and
// MWCC rejects an explicit specialization of the destructor alone, so the base is specialized for this element type
// (same form as ft_purin.cpp).
template <>
class soInstanceManagerFullProperty<soAnimCmdControlUnit> : public soInstanceManager<soAnimCmdControlUnit>,
                                                            public soInstanceManagerPriorityPolicy<soAnimCmdControlUnit>,
                                                            public soInstanceManagerAttributePolicy<soAnimCmdControlUnit> {
public:
    ~soInstanceManagerFullProperty() __attribute__((never_inline)) { }
    virtual s32 add(soAnimCmdControlUnit& p1, s32 p2) { return add(p1, p2, soAttributeFlag(), -1); }
    virtual s32 add(soAnimCmdControlUnit&, s32, soAttributeFlag, s16) = 0;
    virtual u32 capacity() = 0;
    virtual soAnimCmdControlUnit& atIndexFast(s32 index) { return this->at(index); }
    virtual soInstanceUnitFullProperty<soAnimCmdControlUnit>& atUnitIndexFast(s32 index) = 0;
    virtual s32 getIndex(s32 index) const = 0;
};
#include <ft/builder/ft_dol_array_list.h>
#include <ft/ft_class_info_impl.h>
#include <ft/diddy/ft_diddy.h>
#include <so/so_module_hyp.h>
#include <ft/diddy/ft_diddy_extend_param_accesser.h>
#include <so/article/so_article_mediator.h>
#include <so/so_value_accesser.h>
#include <ft/diddy/ft_diddy_transactor.h>
#include <ft/ft_owner.h>
#include <so/catch/so_catch_module.h>
#include <so/link/so_link_event_throw.h>
#include <math.h>

#define FT_BC ftDiddyBuildConfig
#include <ft/builder/ft_builder_noinline.h>
#include <so/so_slow.h>

// The status process instances of the status units (the unused status ranges repeat a placeholder instance).
extern soStatusUniqProcess g_ftDiddyStatusUniqProcessSpecialMonkeyFlip;
extern soStatusUniqProcess g_ftDiddyStatusUniqProcessSpecialMonkeyFlipStick;
extern soStatusUniqProcess g_ftDiddyStatusUniqProcessSpecialPopGun;
extern soStatusUniqProcess g_ftDiddyStatusUniqProcessSpecialBanana;
extern soStatusUniqProcess g_ftDiddyStatusUniqProcessSpecialBarrelJet;
extern soStatusUniqProcess g_ftDiddyStatusUniqProcessSpecialBarrelJetCharge;
extern soStatusUniqProcess g_ftDiddyStatusUniqProcessSpecialBarrelJetJump;
extern soStatusUniqProcess g_ftDiddyStatusUniqProcessSpecialBarrelJetDamage;
extern soStatusUniqProcess g_ftDiddyStatusUniqProcessSpecialSCling;
extern soStatusUniqProcess g_ftDiddyStatusUniqProcessSpecialSThrow;
extern soStatusUniqProcess g_ftDiddyStatusUniqProcessFinal;

ftDiddyExtendParamAccesser g_ftDiddyExtendParamAccesser;

ftClassInfoImpl<Fighter_Diddy, ftDiddy> g_ftClassInfoDiddy;

ftDiddy::ftDiddy(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftDiddyBuildConfig>(entryId,
                                         Fighter_Diddy,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_Diddy)) {
    // Register the status processes in action order.
    soStatusUniqProcess* processes[29] = {0};
    processes[0] = &g_ftDiddyStatusUniqProcessSpecialPopGun;
    processes[1] = &g_ftDiddyStatusUniqProcessSpecialMonkeyFlip;
    processes[2] = &g_ftDiddyStatusUniqProcessSpecialBarrelJet;
    processes[3] = &g_ftDiddyStatusUniqProcessSpecialBanana;
    processes[4] = &g_ftDiddyStatusUniqProcessFinal;
    processes[5] = &g_ftDiddyStatusUniqProcessSpecialPopGun;
    processes[6] = &g_ftDiddyStatusUniqProcessSpecialPopGun;
    processes[7] = &g_ftDiddyStatusUniqProcessSpecialPopGun;
    processes[8] = &g_ftDiddyStatusUniqProcessSpecialPopGun;
    processes[9] = &g_ftDiddyStatusUniqProcessSpecialMonkeyFlip;
    processes[10] = &g_ftDiddyStatusUniqProcessSpecialMonkeyFlipStick;
    processes[12] = &g_ftDiddyStatusUniqProcessSpecialSCling;
    processes[13] = &g_ftDiddyStatusUniqProcessSpecialSThrow;
    processes[14] = &g_ftDiddyStatusUniqProcessSpecialSThrow;
    processes[15] = &g_ftDiddyStatusUniqProcessSpecialSThrow;
    processes[16] = &g_ftDiddyStatusUniqProcessSpecialSThrow;
    processes[19] = &g_ftDiddyStatusUniqProcessSpecialBarrelJetCharge;
    processes[20] = &g_ftDiddyStatusUniqProcessSpecialBarrelJetDamage;
    processes[21] = &g_ftDiddyStatusUniqProcessSpecialBarrelJetJump;
    processes[22] = &g_ftDiddyStatusUniqProcessSpecialBarrelJetDamage;
    processes[23] = &g_ftDiddyStatusUniqProcessSpecialBarrelJet;
    processes[24] = &g_ftDiddyStatusUniqProcessSpecialBarrelJetJump;
    processes[25] = &g_ftDiddyStatusUniqProcessSpecialBanana;
    processes[26] = &g_ftDiddyStatusUniqProcessFinal;
    processes[27] = &g_ftDiddyStatusUniqProcessFinal;
    processes[28] = &g_ftDiddyStatusUniqProcessFinal;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 29);
    getPhysicsModule(m_moduleAccesser).unk54(0);
}

// Shared-class destructors and accessors that this module emits itself (same pattern as ft_marth.cpp).
#pragma dont_inline on
soResourceIdAccesser::~soResourceIdAccesser() { }
#pragma dont_inline off
ftKineticEnergyController::~ftKineticEnergyController() { }
#ifndef FT_REL_LINK_EXTERN // with FT_REL_LINK_EXTERN the queue destructor is the sora_melee function (ft_dol_instances.h)
template soArrayVector<s32, 8>::~soArrayVector();
#endif
soStatusModuleImpl::~soStatusModuleImpl() { }
#pragma dont_inline on
ftVirtualNodeMatrixPool::~ftVirtualNodeMatrixPool() { }
#pragma dont_inline off

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
#pragma dont_inline on
int soValueAccesser::getValueVariation() { return g_soValueVariation; }
#pragma dont_inline off

ftDiddy::~ftDiddy() { }

// The barrel throw (event 8, request 0xd6) catches the target in the two jet statuses; the cling ends (0x24) or is cut (0xe) in
// the two cling statuses: Diddy keeps his rotation, drops the constraint and stops sending the cut event.
void ftDiddy::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4) {
    switch (eventInfo->m_eventKind) {
    case 8: {
        soLinkEventThrow* event = static_cast<soLinkEventThrow*>(eventInfo);
        if (event->unkC == 0xd6 &&
            (m_moduleAccesser->getStatusModule().getStatusKind() == 0x11b ||
             m_moduleAccesser->getStatusModule().getStatusKind() == 0x124)) {
            m_moduleAccesser->getStatusModule().changeStatusRequest(0x11e, m_moduleAccesser);
            event->_0x4 = true;
            event->unk1C = false;
            static_cast<soCatchModule*>(m_moduleAccesser->m_enumerationStart->m_catchModule)->setCatch(stageObj->m_taskId);
            return;
        }
        break;
    }
    case 0x24:
        if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x11f ||
            m_moduleAccesser->getStatusModule().getStatusKind() == 0x121) {
            Vec3f rot = m_moduleAccesser->getPostureModule().getRot(0);
            m_moduleAccesser->getLinkModule().adjustModelConstraintPosture(&Vec3f(0.0f, 0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
            m_moduleAccesser->getPostureModule().setRot(&rot, 0);
            m_moduleAccesser->getPostureModule().initRotYLr();
            m_moduleAccesser->getStageObject().updateNodeSRT();
            static_cast<soCatchModule*>(m_moduleAccesser->m_enumerationStart->m_catchModule)->setSendCutEvent(false);
            static_cast<soCatchModule*>(m_moduleAccesser->m_enumerationStart->m_catchModule)->clingCut(false);
            return;
        }
        break;
    case 0xe:
        if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x11f ||
            m_moduleAccesser->getStatusModule().getStatusKind() == 0x121) {
            Vec3f rot = m_moduleAccesser->getPostureModule().getRot(0);
            m_moduleAccesser->getLinkModule().adjustModelConstraintPosture(&Vec3f(0.0f, 0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
            m_moduleAccesser->getPostureModule().setRot(&rot, 0);
            m_moduleAccesser->getPostureModule().initRotYLr();
            m_moduleAccesser->getStageObject().updateNodeSRT();
            static_cast<soCatchModule*>(m_moduleAccesser->m_enumerationStart->m_catchModule)->setSendCutEvent(false);
            static_cast<soCatchModule*>(m_moduleAccesser->m_enumerationStart->m_catchModule)->clingCut(false);
            m_moduleAccesser->getStatusModule().changeStatusRequest(0xe, m_moduleAccesser);
        }
        break;
    }
    Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObj, unk4);
}

void ftDiddy::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    // Entering the two Peanut/Barrel-held states tells the linked articles about the change.
    switch (statusKind) {
    case 0x119: {
        ftDiddyLinkEvent event(0x838);
        moduleAccesser->getLinkModule().sendEventNodes(1, event, 0);
        break;
    }
    case 0x11a: {
        ftDiddyLinkEvent event(0x839);
        moduleAccesser->getLinkModule().sendEventNodes(1, event, 0);
        break;
    }
    }
    Fighter::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
}

// A motion with the flag 0x8 in its second byte turns the physics on.
void ftDiddy::notifyEventChangeMotion(int motionKind, int prevMotionKind, void* motionData, soModuleAccesser* moduleAccesser) {
    if (static_cast<u8*>(motionData)[1] & 0x8) {
        getPhysicsModule(m_moduleAccesser).unk4C(1);
    }
}

void ftDiddy::notifyEventOnDamage(soDamage* damage, bool isDamage, soModuleAccesser* moduleAccesser) {
    if (isDamage) {
        // Taking a hit outside the two Diddy-specific statuses clears the work flags of the gun and barrel states.
        if (moduleAccesser->getStatusModule().getStatusKind() != 0x125 &&
            moduleAccesser->getStatusModule().getStatusKind() != 0x127) {
            m_moduleAccesser->getWorkManageModule().offFlag(0x1200003d);
            m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000040);
        }
        m_moduleAccesser->getWorkManageModule().offFlag(0x1200003e);
        m_moduleAccesser->getWorkManageModule().offFlag(0x1200003f);
    }
    Fighter::notifyEventOnDamage(damage, isDamage, moduleAccesser);
}

// The popgun starts through the transactor of the fighter with the effect resource of the fighter.
// BYTES: the native function addresses the local static's guard, object and destructor registration separately
// instead of from one pooled BSS base. The setting is per function: unit-wide it breaks the pooled constructor and
// __sinit, and an in-class inline definition makes the static weak and moves it to the end of .bss.
#pragma pool_data off
bool ftDiddy::activeArticle(wnDiddyGun* weapon, soModuleAccesser* acc) {
    static ftDiddyTransactor instance;
    return instance.activeArticle(weapon, acc, acc->getResourceModule().getResourceIdAccesser()->getEtcResId());
}
#pragma pool_data reset

// The explosion starts at the origin of the fighter moved by the offsets of the parameters (the second one follows the facing).
bool ftDiddy::activeArticle3(wnDiddyExplosion* weapon, soModuleAccesser* acc) {
    Vec3f offset;
    offset.m_x = 0.0f;
    offset.m_y = soValueAccesser::getConstantFloat(acc, 0xfd4, 0);
    offset.m_z = soValueAccesser::getConstantFloat(acc, 0xfd3, 0) * acc->getPostureModule().getLr();
    Vec3f pos = acc->getModelModule().getNodeGlobalPosition(0, &offset, true, false);
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, acc->getTeamModule().getTeam()->getNo(), 0.0f, &pos);
    return false;
}

// HYPOTHESIS: the work variable 0x20000002 says how the barrel is thrown: 0 along the angle 0x21000005 of the work, 1 with the
// speed of Diddy's kinetic energy (scaled by parameter 0xfb4); any other value drops it (flag). It starts at the "JikuN" node.
bool ftDiddy::activeArticle1(wnDiddyBarrel* weapon, soModuleAccesser* acc) {
    float rot = 0.0f;
    Vec2f speed;
    speed.m_x = 0.0f;
    speed.m_y = 0.0f;
    Vec3f pos(0.0f, 0.0f, 0.0f);
    float lr = acc->getPostureModule().getLr();
    const char* nodeName = "JikuN";
    soModelModule* model = &acc->getModelModule();
    pos = model->getNodeGlobalPosition(model->getNodeId(nodeName), false);
    pos.m_z = acc->getGroundModule().getZ();
    bool unk5;
    int mode = acc->getWorkManageModule().getInt(0x20000002);
    if (mode == 0) {
        unk5 = false;
        float angle = 0.017453292f * acc->getWorkManageModule().getFloat(0x21000005);
        float cosine = cosf(angle);
        speed.m_x = lr * (cosine * soValueAccesser::getConstantFloat(acc, 0xfaf, 0));
        float sine = sinf(angle);
        speed.m_y = sine * soValueAccesser::getConstantFloat(acc, 0xfaf, 0);
        rot = acc->getWorkManageModule().getInt(0x20000000);
    } else if (mode == 1) {
        Vec2f kinetic = acc->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1));
        speed.m_x = kinetic.m_x * soValueAccesser::getConstantFloat(acc, 0xfb4, 0);
        speed.m_y = kinetic.m_y * soValueAccesser::getConstantFloat(acc, 0xfb4, 0);
        rot = acc->getWorkManageModule().getInt(0x20000000);
        unk5 = false;
    } else {
        unk5 = true;
    }
    weapon->activate(acc->getStageObject().getTaskId(), acc->getResourceModule().getResourceIdAccesser()->getEtcResId(),
                     acc->getTeamModule().getTeam()->getNo(), lr, &pos, &speed, rot, unk5);
    return false;
}

// Shooting a held barrel uses the same throw, started from the weapon itself.
bool ftDiddy::shootArticle(wnDiddyBarrel* weapon, soModuleAccesser* acc) {
    Vec2f speed;
    speed.m_x = 0.0f;
    speed.m_y = 0.0f;
    float rot = 0.0f;
    float angle = 0.0f;
    Vec3f pos(0.0f, 0.0f, 0.0f);
    const char* nodeName = "JikuN";
    soModelModule* model = &acc->getModelModule();
    pos = model->getNodeGlobalPosition(model->getNodeId(nodeName), false);
    pos.m_z = acc->getGroundModule().getZ();
    bool unk5;
    int mode = acc->getWorkManageModule().getInt(0x20000002);
    if (mode == 0) {
        unk5 = false;
        speed.m_x = 0.0f;
        speed.m_y = soValueAccesser::getConstantFloat(acc, 0xfaf, 0);
        rot = acc->getWorkManageModule().getInt(0x20000000);
        angle = 90.0f;
    } else if (mode == 1) {
        acc->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1));
        speed.m_x *= soValueAccesser::getConstantFloat(acc, 0xfb4, 0);
        speed.m_y *= soValueAccesser::getConstantFloat(acc, 0xfb4, 0);
        rot = acc->getWorkManageModule().getInt(0x20000000);
        unk5 = false;
    } else {
        unk5 = true;
    }
    weapon->shoot(&pos, &speed, acc->getPostureModule().getLr(), rot, angle, unk5);
    return false;
}

// The peanuts fly out of Diddy's hand (link 4 of the model) with a speed rotated by the work angle.
bool ftDiddy::activeArticle2(wnDiddyPeanuts* weapon, soModuleAccesser* acc) {
    float lr = acc->getPostureModule().getLr();
    Vec2f speed(0.0f, soValueAccesser::getConstantFloat(acc, 0xfcd, 0));
    Vec2f offset;
    if (acc->getWorkManageModule().isFlag(0x22000010)) {
        offset.m_x = lr * soValueAccesser::getConstantFloat(acc, 0xfcf, 0);
        offset.m_y = soValueAccesser::getConstantFloat(acc, 0xfd0, 0);
        acc->getWorkManageModule().offFlag(0x22000010);
    } else if (acc->getWorkManageModule().isFlag(0x22000011)) {
        offset.m_x = lr * soValueAccesser::getConstantFloat(acc, 0xfd1, 0);
        offset.m_y = soValueAccesser::getConstantFloat(acc, 0xfd2, 0);
        acc->getWorkManageModule().offFlag(0x22000011);
    }
    Vec3f direction(0.0f, offset.m_y, offset.m_x);
    Vec3f pos = acc->getModelModule().getNodeGlobalPosition(4, &direction, true, false);
    pos.m_z = acc->getGroundModule().getZ();
    float angle = acc->getWorkManageModule().getFloat(0x21000007);
    speed.rot(0.017453292f * (360.0f - angle), &speed);
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getEtcResId(), acc->getTeamModule().getTeam()->getNo(), lr, &pos, &speed);
    return false;
}

// ---- the article holders --------------------------------------------------------------------------------------------
// What the constructor of one of the articles is given: the kind record of the owner (kind 0, sub kind Diddy, copied into the
// descriptor), the heap module and the data block of the fighter kind.
// HYPOTHESIS: the original builds these in the holder constructor itself.
struct ftDiddyArticleDataTag {
    bool m_unused;
    bool m_resourceGroup;
    ftDiddyArticleDataTag() : m_unused(false), m_resourceGroup(false) { }
    ftDiddyArticleDataTag& get() { return *this; }
};

struct ftDiddyArticleKind : wnArticleKindInfo {
    ftDiddyArticleKind() {
        kind = 0;
        subKind = Fighter_Diddy;
    }
    s32 getSubKind() const { return subKind; } // HYPOTHESIS: accessor spelling (the lookup reads the kind through a call, as in ft_fox.cpp)
};

// The descriptor keeps the address of the kind temporary of the caller (as in ft_fox.cpp).
struct ftDiddyArticleBuildInfo : wnArticleBuildInfo {
    ftDiddyArticleBuildInfo(const wnArticleKindInfo& kindArg, soHeapModule* heap) {
        kindInfo = &kindArg;
        heapModule = heap;
    }
};

// The data blocks of the articles come from the common data accessor of sora_melee (only declared here).
extern "C" void* fn_27_1489B8(const ftCommonDataAccesser* accesser, s32 subKind, bool* resourceGroup);

// Every article of the fighter is built from the data of the fighter kind; the data lookup is called in the argument
// list, after the descriptor (as in ft_fox.cpp). The Explosion holder is spliced into the article manage builder.
#define FT_DIDDY_ARTICLE_HOLDER(SPEC, W, ID, DATA_LOOKUP) \
    template <> SPEC wnArticleHolder<W>::wnArticleHolder(soModuleAccesser* acc) : soInstancePoolRoot(acc), \
        m_instance(ID, ftDiddyArticleBuildInfo(ftDiddyArticleKind(), static_cast<soHeapModule*>(acc->m_enumerationStart->m_heapModule)), \
                   DATA_LOOKUP(ftDiddyArticleKind().getSubKind(), &ftDiddyArticleDataTag().get().m_resourceGroup)) { }

#define FT_DIDDY_GUN_DATA(kind, group) static_cast<const wnDiddyGunData*>(fn_27_1489B8(&g_ftCommonDataAccesser, kind, group))
#define FT_DIDDY_BARREL_DATA(kind, group) g_ftCommonDataAccesser.getWeaponData<wnDiddyBarrelData>(kind, group)
#define FT_DIDDY_PEANUTS_DATA(kind, group) g_ftCommonDataAccesser.getWeaponData<wnDiddyPeanutsData>(kind, group)
#define FT_DIDDY_EXPLOSION_DATA(kind, group) g_ftCommonDataAccesser.getWeaponData<wnDiddyExplosionData>(kind, group)

FT_DIDDY_ARTICLE_HOLDER(, wnDiddyGun, 0, FT_DIDDY_GUN_DATA)
FT_DIDDY_ARTICLE_HOLDER(, wnDiddyBarrel, 1, FT_DIDDY_BARREL_DATA)
FT_DIDDY_ARTICLE_HOLDER(, wnDiddyPeanuts, 2, FT_DIDDY_PEANUTS_DATA)
FT_DIDDY_ARTICLE_HOLDER(inline, wnDiddyExplosion, 3, FT_DIDDY_EXPLOSION_DATA)

// ---- the articles and their mediator --------------------------------------------------------------------------------

// The native ownership chain calls these destructors out of line.
#pragma dont_inline on
template <class W>
wnArticleHolder<W>::~wnArticleHolder() { }
template <class W, int N>
wnArticleSubPool<W, N>::~wnArticleSubPool() { }
template wnArticleHolder<wnDiddyGun>::~wnArticleHolder();
template wnArticleHolder<wnDiddyBarrel>::~wnArticleHolder();
template wnArticleHolder<wnDiddyPeanuts>::~wnArticleHolder();
template wnArticleHolder<wnDiddyExplosion>::~wnArticleHolder();
template <class Mediator>
wnSelectedArticleMediator<Mediator>::~wnSelectedArticleMediator() { }
template <class Mediator, int N>
wnArticleManageModuleBuilder<Mediator, N>::~wnArticleManageModuleBuilder() { }
template <class Mediator, int N>
wnArticleManageModuleBuilder<Mediator, N>::wnArticleManageModuleBuilder(soModuleAccesser* acc) :
    m_articles(), m_observers(N, 0), m_mediator(acc), m_module(acc, &m_articles, m_mediator.getMediator(), &m_observers) { }
template wnSelectedArticleMediator<ftDiddyArticleMediator>::~wnSelectedArticleMediator();
template wnArticleManageModuleBuilder<ftDiddyArticleMediator, 15>::~wnArticleManageModuleBuilder();
template wnArticleManageModuleBuilder<ftDiddyArticleMediator, 15>::wnArticleManageModuleBuilder(soModuleAccesser*);
ftDiddyArticleMediator::~ftDiddyArticleMediator() { }
#pragma dont_inline off

s32 ftDiddyArticleMediator::getMediateNum() { return 4; }
void ftDiddyArticleMediator::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 Gun, 1 Barrel, 2 Peanuts, 3 Explosion (the rest are unused).

#define FT_DIDDY_POOL_GUN_BASE static_cast<wnArticlePool<wnDiddyGun, 2, ftDiddyBarrelPool>&>(m_pools)
#define FT_DIDDY_POOL_GUN FT_DIDDY_POOL_GUN_BASE.getSub()
#define FT_DIDDY_POOL_BARREL_BASE static_cast<wnArticlePool<wnDiddyBarrel, 2, ftDiddyPeanutsPool>&>(m_pools)
#define FT_DIDDY_POOL_BARREL FT_DIDDY_POOL_BARREL_BASE.getSub()
#define FT_DIDDY_POOL_PEANUTS_BASE static_cast<wnArticlePool<wnDiddyPeanuts, 10, ftDiddyExplosionPool>&>(m_pools)
#define FT_DIDDY_POOL_PEANUTS FT_DIDDY_POOL_PEANUTS_BASE.getSub()
#define FT_DIDDY_POOL_EXPLOSION_BASE static_cast<wnArticlePool<wnDiddyExplosion, 1, soInstancePoolRoot>&>(m_pools)
#define FT_DIDDY_POOL_EXPLOSION FT_DIDDY_POOL_EXPLOSION_BASE.getSub()

#define FT_DIDDY_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(4, value) WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) \
    WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) \
    WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) \
    WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) \
    WN_ARTICLE_UNUSED_SLOT(16, value)

void ftDiddyArticleMediator::deactivate() {
    for (s32 i = 0; i < 2; ++i) {
        wnDiddyGun* weapon = FT_DIDDY_POOL_GUN.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
    for (s32 i = 0; i < 2; ++i) {
        wnDiddyBarrel* weapon = FT_DIDDY_POOL_BARREL.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
    for (s32 i = 0; i < 10; ++i) {
        wnDiddyPeanuts* weapon = FT_DIDDY_POOL_PEANUTS.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
    for (s32 i = 0; i < 1; ++i) {
        wnDiddyExplosion* weapon = FT_DIDDY_POOL_EXPLOSION.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
}

s32 ftDiddyArticleMediator::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(2, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(2, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerateMaxNum(10, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_DIDDY_UNUSED_SLOTS(0)
    default: return 0;
    }
}

// The counter is a plain aggregate here; the original counts with a functor whose methods MWCC inlines.
struct ftDiddyActiveCounter {
    bool (*m_isActive)(soArticle*);
    s32 m_activeNum;
    s32 m_inactiveNum;
};

s32 ftDiddyArticleMediator::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotActiveNum<wnArticlePool<wnDiddyGun, 2, ftDiddyBarrelPool>, ftDiddyActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotActiveNum<wnArticlePool<wnDiddyBarrel, 2, ftDiddyPeanutsPool>, ftDiddyActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotActiveNum<wnArticlePool<wnDiddyPeanuts, 10, ftDiddyExplosionPool>, ftDiddyActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotActiveNum<wnArticlePool<wnDiddyExplosion, 1, soInstancePoolRoot>, ftDiddyActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    FT_DIDDY_UNUSED_SLOTS(0)
    default: return 0;
    }
}

bool ftDiddyArticleMediator::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotIsGeneratable<wnArticlePool<wnDiddyGun, 2, ftDiddyBarrelPool> >(this, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotIsGeneratable<wnArticlePool<wnDiddyBarrel, 2, ftDiddyPeanutsPool> >(this, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotIsGeneratable<wnArticlePool<wnDiddyPeanuts, 10, ftDiddyExplosionPool> >(this, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotIsGeneratable<wnArticlePool<wnDiddyExplosion, 1, soInstancePoolRoot> >(this, WN_ARTICLE_SLOT_TAGS);
    FT_DIDDY_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class W> struct ftDiddyArticleActivator;
template <> struct ftDiddyArticleActivator<wnDiddyGun> {
    static bool activate(wnDiddyGun* weapon, soModuleAccesser* acc) { return ftDiddy::activeArticle(weapon, acc); }
};
template <> struct ftDiddyArticleActivator<wnDiddyBarrel> {
    static bool activate(wnDiddyBarrel* weapon, soModuleAccesser* acc) { return ftDiddy::activeArticle1(weapon, acc); }
};
template <> struct ftDiddyArticleActivator<wnDiddyPeanuts> {
    static bool activate(wnDiddyPeanuts* weapon, soModuleAccesser* acc) { return ftDiddy::activeArticle2(weapon, acc); }
};
template <> struct ftDiddyArticleActivator<wnDiddyExplosion> {
    static bool activate(wnDiddyExplosion* weapon, soModuleAccesser* acc) { return ftDiddy::activeArticle3(weapon, acc); }
};

soArticle* ftDiddyArticleMediator::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftDiddyArticleActivator<wnDiddyGun> >(static_cast<wnArticlePool<wnDiddyGun, 2, ftDiddyBarrelPool>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftDiddyArticleActivator<wnDiddyBarrel> >(static_cast<wnArticlePool<wnDiddyBarrel, 2, ftDiddyPeanutsPool>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerate<ftDiddyArticleActivator<wnDiddyPeanuts> >(static_cast<wnArticlePool<wnDiddyPeanuts, 10, ftDiddyExplosionPool>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerate<ftDiddyArticleActivator<wnDiddyExplosion> >(static_cast<wnArticlePool<wnDiddyExplosion, 1, soInstancePoolRoot>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_DIDDY_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <int S, int L>
inline bool ftDiddyShootSlot1(soModuleAccesser* acc, soArticle* article, const soIntToType<S>&, const soIntToType<L>&) {
    return ftDiddy::shootArticle(&dynamic_cast<wnDiddyBarrel&>(*article), acc);
}

bool ftDiddyArticleMediator::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return wnArticleSlotShoot<wnDiddyGun>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return ftDiddyShootSlot1(acc, article, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotShoot<wnDiddyPeanuts>(article, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotShoot<wnDiddyExplosion>(article, WN_ARTICLE_SLOT_TAGS);
    FT_DIDDY_UNUSED_SLOTS(true)
    default: return false;
    }
}


// The fighter unit owns these base destructors (as in ft_captain.cpp).
#pragma dont_inline on
soTeam::~soTeam() { }
#pragma dont_inline off
soArticleMediator::~soArticleMediator() { }

void ftDiddy::processFixPosition() {
    Fighter::processFixPosition();
    if (m_moduleAccesser->getSituationModule().getKind() != 2 &&
        m_moduleAccesser->getSituationModule().getKind() != 5) {
        m_moduleAccesser->getWorkManageModule().offFlag(0x1200003e);
        m_moduleAccesser->getWorkManageModule().offFlag(0x1200003f);
    }
}

void ftDiddy::onStart(int entryId) {
    m_moduleAccesser->getWorkManageModule().offFlag(0x1200003d);
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000040);
    m_moduleAccesser->getWorkManageModule().offFlag(0x1200003e);
    m_moduleAccesser->getWorkManageModule().offFlag(0x1200003f);
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x20000002);
    Fighter::onStart(entryId);
}

void ftDiddy::processUpdate() {
    if (soSlow::getInstance()->isEstimate() == true &&
        m_moduleAccesser->getStopModule().isStop() == 0 &&
        m_moduleAccesser->getWorkManageModule().isFlag(0x1200003d)) {
        m_moduleAccesser->getWorkManageModule().addInt(1, 0x10000040);
        if (m_moduleAccesser->getWorkManageModule().getInt(0x10000040) >=
            soValueAccesser::getConstantInt(m_moduleAccesser, 0x5dc1, 0)) {
            m_moduleAccesser->getWorkManageModule().offFlag(0x1200003d);
            m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000040);
        }
    }
    Fighter::processUpdate();
}
