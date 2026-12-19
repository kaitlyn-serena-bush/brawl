#define FT_KIRBY_ARTICLE_POOLS // ftData::unk64, the pool of Kirby's simple-article data
#include <StaticAssert.h>
#include <ft/gamewatch/ft_gamewatch_transactor.h>
#include <ft/fighter.h>
#include <ft/ft_owner.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <mt/mt_prng.h>
#include <so/so_module_accesser.h>
#include <wn/gamewatch/wn_game_watch_sausage.h>
#include <wn/wn_simple_info.h>

// The simple article (wn/wn_simple.h needs the builder chain): the members this unit uses.
class wnSimple : public Weapon {
public:
    void activate(s32 founderTaskId, s32 resourceId, const wnSimpleData* data, bool unk0, bool unk1,
                  const Vec3f& position, s32 unk2, s32 unk3, s32 unk4, bool unk5, bool unk6, s32 unk7, s32 unk8,
                  bool unk9, s32 unk10, s32 unk11, bool unk12);
};

ftGameWatchTransactor::ftGameWatchTransactor() { }
ftGameWatchTransactor::~ftGameWatchTransactor() { }

// The sausage is article 0xd; Kirby's copy also draws simple article 0xe with entry 3 of Kirby's simple-article data.
bool ftGameWatchTransactor::activeArticle(soArticle* article, soModuleAccesser* acc) {
    u32 resId;
    int founderTaskId;
    switch (article->getArticleId()) {
    case 0xd: {
        wnGameWatchSausage* sausage = dynamic_cast<wnGameWatchSausage*>(article);
        return activeArticle(sausage, acc,
            dynamic_cast<ftResourceIdAccesserImpl&>(*acc->getResourceModule().getResourceIdAccesser()).getKirbyResId(Fighter_GameWatch));
    }
    case 0xe: {
        wnSimpleData** pool = g_ftCommonDataAccesser.getData(Fighter_Kirby)->unk64;
        Vec3f zero(0.0f, 0.0f, 0.0f);
        soResourceModule* resource = &acc->getResourceModule();
        founderTaskId = acc->getStageObject().m_taskId;
        resId = dynamic_cast<ftResourceIdAccesserImpl&>(*resource->getResourceIdAccesser()).getKirbyResId(Fighter_GameWatch);
        dynamic_cast<wnSimple&>(*article).activate(founderTaskId, resId, &(*pool)[3], false, false, zero,
            0xffff, 0xffff, 0, true, false, -1, 0, false, 2, 0, true);
        return true;
    }
    }
    return false;
}

// The chef's sausage: a pan item other than the last two thrown (work ints 0x10000040/41), a speed other than the
// last one (work int 0x10000042); the fighter's colour picks the frame (Kirby's copy draws frame 0 at another node).
// The work int is read through a helper with a local (the value is coloured as a temporary, before the module loads).
static inline int workInt2(soModuleAccesser* acc, int id) {
    int value = acc->getWorkManageModule().getInt(id);
    return value;
}

bool ftGameWatchTransactor::activeArticle(wnGameWatchSausage* weapon, soModuleAccesser* acc, u32 mdlResId) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    int last = acc->getWorkManageModule().getInt(0x10000040);
    int beforeLast = acc->getWorkManageModule().getInt(0x10000041);
    int i;
    int* candidates = (int*)__alloca(weapon->getParam()->m_speedNum * sizeof(int));
    int num = 0;
    for (i = 0; i < weapon->getParam()->m_speedNum; i++) {
        if (i != last && i != beforeLast) {
            candidates[num++] = i;
        }
    }
    int speedIndex = candidates[randi(num)];
    acc->getWorkManageModule().setInt(speedIndex, 0x10000040);
    acc->getWorkManageModule().setInt(last, 0x10000041);
    float frame = 0.0f;
    Vec3f offset(2.5f, 6.5f, 0.0f);
    int node;
    if (fighter.soGetSubKind() == Fighter_GameWatch) {
        node = 0x1d;
        frame = fighter.getOwner()->getFighterColor();
    } else {
        node = 0x1b1;
        offset.m_x = -3.0f;
        offset.m_y = 6.0f;
        offset.m_z = 0.0f;
    }
    Vec3f pos = acc->getModelModule().getNodeGlobalPosition(node, &offset, false, false);
    int lastVariation = acc->getWorkManageModule().getInt(0x10000042);
    int variation = randi(4);
    if (lastVariation == variation) {
        variation++;
    }
    if (variation >= 4) {
        variation = 0;
    }
    acc->getWorkManageModule().setInt(variation, 0x10000042);
    soPostureModule& posture = acc->getPostureModule();
    soTeamModule& team = acc->getTeamModule();
    int taskId = acc->getStageObject().getTaskId();
    int unk = workInt2(acc, 0x10000046);
    weapon->activate(taskId, mdlResId, variation, team.getTeam()->getNo(), pos, speedIndex, unk, posture.getLr(), frame);
    return false;
}
