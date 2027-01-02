#define NW4R_G3D_RES_GEN_MODE // opt-in: ScnMdl::CopiedMatAccess::GetResGenModeEx and ResGenMode

#include <cstdio>
#include <ef/ef_screen.h>
#include <gf/gf_archive.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_task.h>
#include <gm/gm_global.h>
#include <gm/gm_stage_data.h>
#include <it/it_figure_manager.h>
#include <it/it_manager.h>
#include <mu/adv/mu_adv_game_over.h>
#include <mu/menu.h>
#include <mu/mu_msg.h>
#include <mu/mu_object.h>
#include <mu/mu_resource_loader.h>
#include <nw4r/g3d/g3d_obj.h>
#include <snd/snd_system.h>
#include <sr/sr_common.h>
#include <stdio.h>
#include <string.h>
#include <ty/ty_fig_listmng.h>
#include <ty/ty_seal_listmng.h>
#include <types.h>
#include <ut/ut_list.h>

muAdvGameOverTask* muAdvGameOverTask::create(const muAdvGameOverTaskParam* param) {
    return new (Heaps::MenuInstance) muAdvGameOverTask(param);
}

typedef adList<u32, Heaps::MenuInstance> muAdvGameOverList;

muAdvGameOverTask::muAdvGameOverTask(const muAdvGameOverTaskParam* param)
    : StandardMenu("muAdvGameOver", (u8)param->unk4, Heaps::MenuInstance), unk1AC(0), unk1B4(param->unk4), unk1C4(0),
      unk1F0(0), unk21C(0), unk22C(0), unk230(0), unk240(0), unk244(gfSceneRoot::Layer_Info), unk3D8(0), unk3DC(0),
      unk3E0(0), unk3EC(0), unk3F0(NULL), unk3F4(NULL) {
    // BYTES: the counters of the lists are declared up here (their registers).
    int off3;
    int lim1;
    int lim3;
    int i3;
    muAdvGameOverList* it3;
    m_cameraPath.m_str[0] = '\0';
    strcat(m_cameraPath.m_str, "/menu/defaultcamera/MenAdvOver");
    memset(unk234, 0, sizeof(unk234[0]));

    unk284 = NULL;
    for (int i = 0; i < 3; i++) {
        unk288[i] = NULL;
    }
    for (int i = 0; i < 10; i++) {
        unk294[i] = NULL;
    }
    for (int i = 0; i < 31; i++) {
        unk35C[i] = NULL;
    }
    for (int i = 0; i < 3; i++) {
        unk264[i] = NULL;
        unk270[i] = NULL;
    }

    unk280 = new (Heaps::MenuInstance) tySealListDataManager(true);
    itFigureManager* figures = static_cast<itFigureManager*>(itManager::getInstance()->m_figureManager);
    if (figures != NULL) {
        unk27C = figures->m_figList;
    }

    int n = 0;
    unk1B0 = param->unk0;
    unk234[n++] = 0;
    if (unk1B0) {
        unk234[n++] = 2;
    }
    unk234[n++] = 1;
    unk240 = n;

    fn_800B96E8(&m_controller, (u8)unk1B4);

    int i1;
    unk220 = param->unk14;
    muAdvGameOverList* it1 = param->unk8;
    unk224 = param->unk18;
    unk228 = param->unk1C;
    it1->reset();
    u32 c1 = it1->count();
    lim1 = 10;
    if (c1 < 10) {
        lim1 = c1;
    }
    i1 = 0;
    for (int off = 0; i1 < lim1; off += 4, i1++) {
        *(u32*)((u8*)unk1F4 + off) = it1->get();
        it1->next();
    }
    int off2;
    muAdvGameOverList* it2 = param->unkC;
    unk21C = lim1;
    it2->reset();
    u32 c2 = it2->count();
    int i2;
    int lim2;
    lim2 = 10;
    if (c2 < 10) {
        lim2 = c2;
    }
    i2 = 0;
    for (off2 = 0; i2 < lim2; off2 += 4, i2++) {
        *(u32*)((u8*)unk1C8 + off2) = it2->get();
        it2->next();
    }

    it3 = param->unk10;
    unk1F0 = lim2;
    it3->reset();
    u32 c3 = it3->count();
    lim3 = 3;
    if (c3 < 3) {
        lim3 = c3;
    }
    i3 = 0;
    for (off3 = 0; i3 < lim3; off3 += 4, i3++) {
        *(u32*)((u8*)unk1B8 + off3) = it3->get();
        it3->next();
    }
    unk1C4 = lim3;
}

muAdvGameOverTask::~muAdvGameOverTask() {
    if (unk284 != NULL) {
        unk284->Destroy();
    }
    for (int i = 0; i < unk1C4; i++) {
        if (unk288[i] != NULL) {
            unk288[i]->Destroy();
        }
    }
    for (int i = 0; i < unk1F0; i++) {
        if (unk294[i] != NULL) {
            unk294[i]->Destroy();
        }
    }
    for (int i = 0; i < 31; i++) {
        if (unk35C[i] != NULL) {
            delete unk35C[i];
        }
    }
    for (int i = 0; i < 3; i++) {
        if (unk264[i] != NULL) {
            delete unk264[i];
        }
        if (unk270[i] != NULL) {
            delete unk270[i];
        }
    }
    if (unk280 != NULL) {
        delete unk280;
    }
    if (unk3F0 != NULL) {
        delete unk3F0;
        unk3F0 = NULL;
    }
    if (unk3F4 != NULL) {
        delete unk3F4;
        unk3F4 = NULL;
    }
    g_efScreen->reset();
}

// The lists of the stickers and of the trophies are loaded.
bool muAdvGameOverTask::preLoad() {
    bool loaded = false;
    if (unk280->isLoadFinish()) {
        if (unk27C->isLoadFinish()) {
            loaded = true;
        }
    }
    return loaded;
}

extern "C" void fn_1_3C68(scResourceLoader* loader, int heap, const char* path, gfArchive* archive, int size);

void muAdvGameOverTask::loadResource() {
    char path[24];
    unk3F0 = new (Heaps::MenuInstance) gfArchive;
    unk3F4 = new (Heaps::MenuInstance) scResourceLoader;
    const int archiveSize = 0x7D000;
    fn_1_3C68(unk3F4, Heaps::MenuInstance, "menu2/sc_adv_gameover.pac", unk3F0, archiveSize);
    for (int i = 0; i < 3U; i++) {
        if (i < unk1C4) {
            tyFigListData* data = unk27C->getFigDataId(unk1B8[i]);
            sprintf(path, "/toy/fig/%s.brres", data->name);
            unk2C0[i].request(path, Heaps::MenuResource, 0);
        } else {
            utility::Loader* loader = &unk2C0[i];
            loader->unlink();
        }
    }
    muMenu::loadMenuSound();
}

bool muAdvGameOverTask::checkLoadFinish() const {
    bool loaded = false;
    if (unk3F4->isLoaded()) {
        if (muMenu::isLoadFinishMenuSound()) {
            loaded = true;
        }
    }
    return loaded;
}

// muMenuController::getPadStatus(merge...): the pad status of the pads of the controller, merged (main.dol, no name).
extern "C" gfPadStatus fn_800B9F90(muMenuController* controller, int unk);

// What IfRewardListTask::create (main.dol, no name) makes the list of the rewards from (as in mu_adv_result.cpp).
struct muAdvGameOverListDesc {
    void* m_resFileMenu;                    // 0x00
    void* m_resFileSeal;                    // 0x04
    const char* m_name;                     // 0x08
    int m_priority;                         // 0x0C
    tyFigListDataManager* m_figMng;         // 0x10
    tySealListDataManager* m_sealMng;       // 0x14
    void* m_msgData;                        // 0x18
    int m_unk1C;                            // 0x1C
    u8 m_padNo;                             // 0x20
    void* m_texts[3];                       // 0x24
};
extern "C" IfRewardListTask* fn_800F7CCC(muAdvGameOverListDesc* desc, Heaps::HeapType heap, Heaps::HeapType resHeap);

// BYTES: the original copies these tables to its stack from .data (a local array initializer would be in .rodata).
template <int N>
struct muAdvGameOverWords {
    s32 m_words[N];
};


// A name that is put together from a text and numbers; each step works on a copy (as in mu_vc_trial.cpp).
template <int N>
struct muVCTrialName {
    char m_str[N];

    muVCTrialName(const char* str) {
        m_str[0] = '\0';
        strcat(m_str, str);
    }
    // The name with the separator before the number of an animation.
    muVCTrialName separated() const {
        muVCTrialName name = *this;
        strcat(name.m_str, "__");
        return name;
    }
    // The name with a number appended.
    friend muVCTrialName operator+(muVCTrialName name, const int& no) {
        sprintf(name.m_str + strlen(name.m_str), "%d", no);
        return name;
    }
};

// The name of the model of an object (from the resource of the model), which the names of its animations start with.
static inline const char* getMdlName(MuObject* object) {
    nw4r::g3d::ResMdl mdl = object->m_resMdl;
    const nw4r::g3d::ResMdlData& data = mdl.ref();
    return data.m_toName != 0 ? (const char*)&data + data.m_toName : NULL;
}

// Each sets an animation of an object by its number: the name is the name of the model, the separator and the number.
static inline void setVisAnim(MuObject* object, int no) {
    object->changeVisAnimNIf((muVCTrialName<65>(getMdlName(object)).separated() + no).m_str);
}
static inline void setClrAnim(MuObject* object, int no) {
    object->changeClrAnimNIf((muVCTrialName<65>(getMdlName(object)).separated() + no).m_str);
}
static inline void setNodeAnim(MuObject* object, int no) {
    object->changeNodeAnimNIf((muVCTrialName<65>(getMdlName(object)).separated() + no).m_str);
}

extern muAdvSaveDialogParam lbl_33_data_A0;     // what openSaveDialog starts from
extern muAdvGameOverWords<3> lbl_33_data_C0;    // the color animation of the menu for each thing that an entry does

// Shows the entry that the cursor is on (the colors of the menu are its animations).
static inline void setCursorAnim(muAdvGameOverTask* task, int cursor) {
    MuObject* menu = task->unk25C.get();
    muAdvGameOverWords<3> anims = lbl_33_data_C0;
    setClrAnim(menu, anims.m_words[task->unk234[cursor]]);
}

void muAdvGameOverTask::createModel() {
    gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    unk248 = nw4r::g3d::ResFile(unk3F0->getData(0, static_cast<ARCNodeType>(1), 0, 0xFFFE));
    nw4r::g3d::ResFile::Init(&unk248);
    unk24C = nw4r::g3d::ResFile(unk3F0->getData(0, static_cast<ARCNodeType>(1), 1, 0xFFFE));
    nw4r::g3d::ResFile::Init(&unk24C);
    unk250 = unk3F0->getData(0, static_cast<ARCNodeType>(1), 2, 0xFFFE);
    unk254 = nw4r::g3d::ResFile(unk3F0->getData(0, static_cast<ARCNodeType>(1), 3, 0xFFFE));
    nw4r::g3d::ResFile::Init(&unk254);
    unk258 = nw4r::g3d::ResFile(unk3F0->getData(0, static_cast<ARCNodeType>(1), 4, 0xFFFE));
    nw4r::g3d::ResFile::Init(&unk258);
    unk25C.reset(MuObject::create(&unk248, "MenAdvOver0001_TopN", 10, NULL, Heaps::MenuInstance));
    g_gfSceneRoot->add(gfSceneRoot::Layer_Info, unk25C->m_sceneModel);
    setCursorAnim(this, 0);
    unk22C = 0;
    // The stage animations run at their normal speed again.
    g_GameGlobal->m_stageData->m_motionRatio = 1.0f;
    g_GameGlobal->m_stageData->m_motionSubRatio = 1.0f;
}

static inline MuObject* getModel(muAdvGameOverTask* task, u32 no) {
    return task->unk35C[no];
}

// Starts an animation of the scene; number 2 has no animation, the screen only fades to white.
static inline void setSceneAnim(muAdvGameOverTask* task, int no) {
    task->unk3DC = no;
    if (no == 2) {
        task->unk3E4 = 20.0f;
        GXColor white = { 0xFF, 0xFF, 0xFF, 0xFF };
        g_efScreen->requestFill(20.0f, 8, 0, &white);
    } else {
        MuObject* object = getModel(task, 0);
        char name[0x20];
        sprintf(name, "MenAdvOver0000_TopN__%d", no);
        object->changeAnimN(name);
        object->setFrame(0.0f);
        object->m_modelAnim->setUpdateRate(1.0f);
        task->unk3E0 = object->getNodeAnimLength() - 1;
    }
}

// The frame of the animation of the scene.
static inline int getSceneFrame(muAdvGameOverTask* task) {
    return task->unk35C[0]->m_modelAnim->m_anmObjChrRes->GetFrame();
}

static inline bool isSceneAnimEnd(muAdvGameOverTask* task) {
    if (task->unk3DC == 2) {
        task->unk3E4 -= g_GameGlobal->getGameFrameDelta();
        if (task->unk3E4 <= 0.0f) {
            return true;
        }
        return false;
    }
    int frame = getSceneFrame(task);
    return frame == task->unk3E0;
}

// Opens the dialog that asks if the game is saved.
static inline void openSaveDialog(muAdvGameOverTask* task, int msg) {
    muAdvSaveDialogParam param = lbl_33_data_A0;
    param.m_padNo = task->unk1B4;
    param.m_cameraRes = task->m_cameraRes.ptr();
    param.m_resFile = task->unk24C.ptr();
    param.m_msgData = task->unk250;
    param.m_msgs[0] = msg;
    task->unk2BC.reset(muAdvSaveDialogTask::create(&param));
}

// BYTES: the flag is returned in a struct; as a plain bool it gets another register.
struct muAdvSaveDialogState {
    bool m_isOpen;
};
static inline muAdvSaveDialogState getSaveDialogState(muAdvGameOverTask* task) {
    muAdvSaveDialogState state;
    state.m_isOpen = false;
    if (task->unk2BC.get() != NULL && task->unk2BC->unk1AC == 0) {
        state.m_isOpen = true;
    }
    return state;
}

// What the save dialog holds in unk1AC and in unk1B4.
enum muAdvSaveDialogStep {
    muAdvSaveDialogStep_Open,
    muAdvSaveDialogStep_Done
};
enum muAdvSaveDialogEntry {
    muAdvSaveDialogEntry_Save,
    muAdvSaveDialogEntry_NoSave
};

// BYTES: the step that shows the list of the rewards gets the entry in a struct (as the flag above) and reads the two
// states of the dialog into enum locals. A struct temporary is given its register before the loads and an enum local
// after them; with getSelection() the entry (r0 in the original) and the two states (r3) swap their registers there.
// The other steps and getSelection() itself need the plain form.
struct muAdvGameOverSelection {
    s32 m_entry;
};

// The same entry as getSelection().
static inline muAdvGameOverSelection getSelectionEntry(const muAdvGameOverTask* task) {
    muAdvGameOverSelection selection;
    selection.m_entry = task->unk234[task->unk22C];
    if (selection.m_entry == 1) {
        if (!task->unk1B0) {
            selection.m_entry = 5;
        } else {
            muAdvSaveDialogTask* dialog = task->unk2BC.get();
            if (dialog != NULL) {
                muAdvSaveDialogStep step = static_cast<muAdvSaveDialogStep>(dialog->unk1AC);
                if (step == muAdvSaveDialogStep_Done) {
                    selection.m_entry = 5;
                    muAdvSaveDialogEntry entry = static_cast<muAdvSaveDialogEntry>(dialog->unk1B4);
                    if (entry == muAdvSaveDialogEntry_Save) {
                        selection.m_entry = 4;
                    }
                }
            }
        }
    }
    return selection;
}

// The list of the rewards is shown when the game can go on, an entry other than the first one was taken and there is
// something to show.
static inline void showRewardList(const muAdvGameOverTask* task) {
    if (task->unk1B0) {
        if (getSelectionEntry(task).m_entry != 0) {
            if (task->unk220->count() + task->unk224->count() + task->unk228->count() != 0) {
                task->unk260->show();
            }
        }
    }
}

void muAdvGameOverTask::update() {
    controllProc();
}

// HYPOTHESIS: the original is a coroutine whose states are source lines.
void muAdvGameOverTask::controllProc() {
    switch (unk3D8) {
    case 0:
        unk3D8 = 0x195;
    case 0x195:
        initRewardList();
        unk3D8 = 0x19A;
        break;
    case 0x19A:
        if (unk1F0 > 0 && !unk260->isLoadFinish()) {
            break;
        }
        mainStepDataSetInit();
        g_sndSystem->playBGM(0x2863, 0, true);
        unk3D8 = 0x1A7;
        break;
    case 0x1A7:
        if (!isSceneAnimEnd(this)) {
            updateDropFigure();
            break;
        }
        setVisAnim(unk25C.get(), 0);
        unk25C->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
        unk25C->setFrameVisible(static_cast<int>(unk240 == 2));
        setNodeAnim(unk25C.get(), 0);
        unk230 = unk25C->getNodeAnimLength();
        g_sndSystem->playSEwithFixEffect(static_cast<SndID>(0x1FFF), 1.0f, 1.0f);
        unk3D8 = 0x1B9;
        break;
    case 0x1B9:
        if (--unk230 > 0) {
            break;
        }
    select:
        unk3D8 = 0x1C0;
        break;
    case 0x1C0:
        if (!moveCursor()) {
            break;
        }
        unk3D8 = 0x1C6;
        break;
    case 0x1C6:
        if (getSaveDialogState(this).m_isOpen) {
            break;
        }
        if (unk2BC.get() != NULL && unk2BC->unk1B4 != 0) {
            unk2BC.reset(NULL);
            goto select;
        }
        unk2BC.reset(NULL);
        setNodeAnim(unk25C.get(), 1);
        unk230 = unk25C->getNodeAnimLength();
        unk3D8 = 0x1DA;
        break;
    case 0x1DA:
        if (--unk230 > 0) {
            break;
        }
        if (!unk260->isLoadFinish()) {
            break;
        }
        showRewardList(this);
        unk3D8 = 0x1ED;
        break;
    case 0x1ED:
        if (unk260->unk100) {
            break;
        }
        if (getSelection() == 0) {
            setSceneAnim(this, 1);
        } else if (getSelection() == 2) {
            setSceneAnim(this, 2);
        } else {
            setSceneAnim(this, 3);
            g_sndSystem->playBGM(0x2864, 0, true);
            unk3EC = 0;
        }
        unk3D8 = 0x208;
        break;
    case 0x208:
        if (!isSceneAnimEnd(this)) {
            if (++unk3EC == 0x78) {
                g_sndSystem->playSEwithFixEffect(static_cast<SndID>(0x2000), 1.0f, 1.0f);
            }
            if (getSelection() == 0 && getSceneFrame(this) == 0xD) {
                g_sndSystem->playSE(static_cast<SndID>(0x228F), -1, 0, 0, -1);
            }
            break;
        }
        if (getSelection() != 1) {
            goto end;
        }
        unk3EC = 0;
        unk3D8 = 0x225;
        break;
    case 0x225:
        if (++unk3EC < 0x3C) {
            break;
        }
        openSaveDialog(this, 0);
        unk3D8 = 0x22D;
        break;
    case 0x22D:
        if (getSaveDialogState(this).m_isOpen) {
            break;
        }
    end:
        unk3D8 = 0x236;
        break;
    case 0x236:
        if (unk3DC == 3 && isSceneAnimEnd(this)) {
            setSceneAnim(this, 4);
        }
        if (isSceneAnimEnd(this)) {
            unk1AC = 1;
        }
        break;
    }
}

// The rewards are named in a list (IfRewardListTask) that is shown when the player goes on.
// BYTES: the three kinds have their names in the data behind the vtables (Shift JIS).
extern "C" {
extern char lbl_33_data_3C8[];
extern char lbl_33_data_3D4[];
extern char lbl_33_data_3DC[];
}

void muAdvGameOverTask::initRewardList() {
    muAdvGameOverListDesc desc = { NULL, NULL, "InfShooter", 0xC8, NULL, NULL, NULL, 2, 0, { NULL, NULL, NULL } };
    desc.m_resFileMenu = unk248.ptr();
    desc.m_resFileSeal = unk254.ptr();
    desc.m_figMng = unk27C;
    desc.m_sealMng = unk280;
    desc.m_msgData = unk250;

    gmAdvData::PadInfo none;
    gmAdvData::PadInfo info;
    gmAdvData::PadInfo pad;
    if (g_GameGlobal->m_advData) {
        info = g_GameGlobal->m_advData->m_padInfo[0];
    } else {
        none.m_flag.m_isSet = false;
        none.m_padNo = -1;
        info = none;
    }
    pad = info;
    desc.m_padNo = pad.m_padNo;
    desc.m_texts[0] = unk3F0->getData(0, static_cast<ARCNodeType>(1), 5, 0xFFFE);
    desc.m_texts[1] = unk3F0->getData(0, static_cast<ARCNodeType>(1), 6, 0xFFFE);
    desc.m_texts[2] = unk3F0->getData(0, static_cast<ARCNodeType>(1), 7, 0xFFFE);
    unk260.reset(fn_800F7CCC(&desc, Heaps::MenuInstance, Heaps::MenuResource));

    if (unk220 != NULL) {
        for (int i = 0; i < (int)unk220->count(); i++, unk220->next()) {
            u32 id = unk220->get();
            unk260->add(id, 1, unk260->unk3A4, 0x400, &unk260->unk13A4, lbl_33_data_3C8);
        }
    }
    if (unk224 != NULL) {
        for (int i = 0; i < (int)unk224->count(); i++, unk224->next()) {
            u32 id = unk224->get();
            unk260->add(id, 1, unk260->unk13A6, 0x400, &unk260->unk23A6, lbl_33_data_3D4);
        }
    }
    if (unk228 != NULL) {
        for (int i = 0; i < (int)unk228->count(); i++, unk228->next()) {
            u32 id = unk228->get();
            unk260->add(id, 1, unk260->unk23A8, 0x100, &unk260->unk27A8, lbl_33_data_3DC);
        }
    }
}

static inline void playPitched(float volume, float pitch) {
    s32 handle = g_sndSystem->playSE(static_cast<SndID>(0x228F), -1, 0, 0, -1);
    if (handle >= 0) {
        g_sndSystem->setVol(handle, volume, 0);
        g_sndSystem->setPitch(handle, pitch);
    }
}

// Plays the sounds of the figures of the fighters that fall to the ground and hit it twice.
void muAdvGameOverTask::updateDropFigure() {
    const float pitch = 0.9f;
    const float firstHitVolume = 0.75f;
    const float secondHitVolume = 0.65f;
    int frame = getSceneFrame(this);
    if (frame == 0x8A) {
        playPitched(firstHitVolume, pitch);
    } else if (frame == 0x9E) {
        playPitched(secondHitVolume, pitch);
    }
    if (unk1C4 >= 1) {
        if (frame == 0x96) {
            playPitched(firstHitVolume, pitch);
        } else if (frame == 0xA9) {
            playPitched(secondHitVolume, pitch);
        }
    }
    if (unk1C4 >= 2) {
        if (frame == 0xA0) {
            playPitched(firstHitVolume, pitch);
        } else if (frame == 0xB5) {
            playPitched(secondHitVolume, pitch);
        }
    }
}

muAdvSaveDialogParam lbl_33_data_A0 = { 0, NULL, NULL, NULL, { 0, 1, 2 }, 0 };
muAdvGameOverWords<3> lbl_33_data_C0 = { { 2, 4, 3 } };
static char lbl_33_data_CC[] = "%s"; // BYTES: the text stands here in .data, in front of those of its only user below.

// Moves the cursor; true once the player has decided.
int muAdvGameOverTask::moveCursor() {
    int input = m_controller.m_trigger;
    int old = unk22C;
    int cursor = old;
    if ((input & 8) && old > 0) {
        cursor = old - 1;
    }
    if ((input & 4) && cursor < unk240 - 1) {
        cursor++;
    }
    if (cursor != old) {
        g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
        setCursorAnim(this, cursor);
        unk22C = cursor;
    }
    const gfPadStatus& pad = fn_800B9F90(&m_controller, 0);
    if (pad.m_buttonsPressedThisFrame.bits & 0x100) {
        if (getSelection() == 0) {
            g_sndSystem->playSE(static_cast<SndID>(0x13), -1, 0, 0, -1);
        } else {
            g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
        }
        if (unk234[unk22C] == 1) {
            openSaveDialog(this, 4);
        }
        for (int i = 0; i < unk21C; i++) {
            unk284->Remove(getModel(this, i + 1)->m_sceneModel);
        }
        return 1;
    }
    return 0;
}

// What the screen was left with: the entry the cursor was on (the quit entry counts as 4 or 5: with or without saving).
s32 muAdvGameOverTask::getSelection() const {
    s32 selection = unk234[unk22C];
    if (selection == 1) {
        if (!unk1B0) {
            selection = 5;
        } else {
            muAdvSaveDialogTask* dialog = unk2BC.get();
            if (dialog != NULL) {
                if (dialog->unk1AC == 1) {
                    selection = 5;
                    if (dialog->unk1B4 == 0) {
                        selection = 4;
                    }
                }
            }
        }
    }
    return selection;
}


// Makes the objects of each kind of model and stops their animations at the first frame.
// HYPOTHESIS: the name.
void muAdvGameOverTask::createObjects(const muAdvGameOverModel* models, int count, nw4r::g3d::ResFile* file) {
    char name[64];
    int n;
    const muAdvGameOverModel* model = models;
    MuObject* object;
    int i;
    int j;

    for (i = 0; i < count; i++, model++) {
        n = 1;
        if (model->begin < model->end) {
            n = model->end - model->begin;
        }
        for (j = 0; j < n; j++) {
            object = MuObject::create(file, model->name, model->kind, NULL, Heaps::MenuInstance);
            const char* modelName = model->name;
            unk35C[model->begin + j] = object;
            strcpy(name, modelName);
            strcat(name, "__0");
            object->changeAnimN(name);
            if (object->m_modelAnim != NULL) {
                object->m_modelAnim->setUpdateRate(0.0f);
            }
        }
    }
}

// Puts a texture of a file on a material of an object.
static inline void setMaterialTex(MuObject* object, const char* material, const char* name, nw4r::g3d::ResFile* file) {
    object->changeMaterialTex(object->m_resMdl.GetResMat(material).ref().m_id, name, file);
}

static inline nw4r::g3d::ScnMdl* getScnMdl(MuObject* object) {
    return object->m_scnMdl;
}

void muAdvGameOverTask::mainStepDataSetInit() {
    const float figureScale = 0.1f;
    const int modelCount = 4;
    static const muAdvGameOverModel models[modelCount] = {
        { "MenAdvOver0000_TopN", 0, 0, 8 },
        { "MenAdvOver0010_TopN", 1, 11, 9 },
        { "MenAdvOver0011_TopN", 11, 21, 9 },
        { "MenAdvOver0012_TopN", 21, 31, 9 },
    };
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    createObjects(models, modelCount, &unk248);
    unk284 = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, 30, unk35C[0]->m_sceneModel);
    g_gfSceneRoot->add(gfSceneRoot::Layer_Info, (nw4r::g3d::ScnMdl*)unk284);

    char node[0xC];
    char file[0x40];
    char name[0x40];
    // BYTES: declared out here, these two of the second loop get the registers of the original.
    nw4r::g3d::ScnMdl* model;
    MuObject* figure;
    for (int i = 0; i < unk21C; i++) {
        const char* const& material = "Seal_Dammy_Mat";
        sprintf(node, "pos%02d", i + 10);
        unk284->PushBack(unk35C[i + 1]->m_sceneModel, node);
        strcpy(name, ((const char**)unk280->getSealDataId(unk1F4[i]))[2]);
        name[strlen(name) - 6] = '\0';
        sprintf(file, lbl_33_data_CC, ((const char**)unk280->getSealDataId(unk1F4[i]))[2]);
        strcpy(name, file);
        name[strlen(name) - 6] = '\0';
        setMaterialTex(unk35C[i + 1], material, name, &unk254);
        nw4r::g3d::ScnMdl* sealModel = getScnMdl(unk35C[i + 1]);
        nw4r::g3d::ResMdl resMdl = sealModel->GetResMdl();
        u32 count = resMdl.GetResMatNumEntries();
        for (u32 j = 0; j < count; j++) {
            nw4r::g3d::ScnMdl::CopiedMatAccess access(sealModel, resMdl.GetResMat(j).ref().m_id);
            nw4r::g3d::ResGenMode genMode = access.GetResGenModeEx();
            genMode.GXSetCullMode(GX_CULL_NONE);
        }
    }
    for (int i = 0; i < unk1F0; i++) {
        const char* const& material = "a_Figure_Dammy_Mat";
        unk294[i] = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, 1, unk35C[i + 11]->m_sceneModel);
        unk294[i]->PushBack(unk35C[i + 21]->m_sceneModel, "stand2");
        sprintf(node, "pos%02d", i + 20);
        unk284->PushBack(unk294[i], node);
        unk27C->getBilTexNameFigId(unk1C8[i], name);
        nw4r::g3d::ResFile resFile = unk260->unk14C[unk1C8[i] / 10];
        nw4r::g3d::ResFile::Init(&resFile);
        resFile.Bind(resFile);
        nw4r::g3d::ResTex tex = resFile.GetResTex(name);
        Vec3f scale(figureScale * tex.ref().m_width, figureScale * tex.ref().m_height, 1.0f);
        unk35C[i + 21]->setObjScale(&scale);
        figure = unk35C[i + 21];
        figure->changeMaterialTex(figure->m_resMdl.GetResMat(material).ref().m_id, name, &resFile);
        model = getScnMdl(unk35C[i + 21]);
        nw4r::g3d::ResMdl resMdl = model->GetResMdl();
        u32 count = resMdl.GetResMatNumEntries();
        for (u32 j = 0; j < count; j++) {
            nw4r::g3d::ScnMdl::CopiedMatAccess access(model, resMdl.GetResMat(j).ref().m_id);
            nw4r::g3d::ResGenMode genMode = access.GetResGenModeEx();
            genMode.GXSetCullMode(GX_CULL_NONE);
        }
    }
    for (int i = 0; i < unk1C4; i++) {
        unk264[i] = MuObject::create(&unk2C0[i], 9, NULL, 0, Heaps::MenuInstance);
        unk270[i] = MuObject::create(&unk258, 9, NULL, 0, Heaps::MenuInstance);
        unk288[i] = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, 1, unk270[i]->m_sceneModel);
        unk288[i]->PushBack(unk264[i]->m_sceneModel, "StandN");
        sprintf(node, "pos%02d", i);
        unk284->PushBack(unk288[i], node);
    }
    setSceneAnim(this, 0);
}

// HYPOTHESIS: two statics of one 8-byte type that a constructor fills (0xFF, 0 and 0xFF, 1).
struct muAdvGameOverStatic {
    s32 m_first;
    s32 m_second;
    muAdvGameOverStatic(s32 first, s32 second) : m_first(first), m_second(second) { }
};
static muAdvGameOverStatic sStaticA(0xFF, 0);
static muAdvGameOverStatic sStaticB(0xFF, 1);

inline muAdvSaveDialogTask* muAdvSaveDialogTask::create(const muAdvSaveDialogParam* param) {
    return new (Heaps::MenuInstance) muAdvSaveDialogTask(param);
}

// Gives a resource holder a file that belongs to somebody else.
static inline void setResFile(utility::AutoResFile& holder, nw4r::g3d::ResFile file) {
    holder.m_file.clear();
    static_cast<nw4r::g3d::ResFile&>(holder) = file;
    holder.m_isInit = false;
}

// BYTES: the messages are copied word by word in this kind of loop (an indexed one is scheduled in another way).
static inline void copyWords(s32* dst, const s32* src, int count) {
    while (count-- > 0) {
        *dst++ = *src++;
    }
}

inline muAdvSaveDialogTask::muAdvSaveDialogTask(const muAdvSaveDialogParam* param)
    : StandardMenu("muAdvSave", (u8)param->m_padNo, Heaps::MenuResource), unk1AC(0), unk1B0((u8)param->m_padNo), unk1B4(1),
      unk1C4(param->m_unk1C), unk1C8(param->m_resFile), unk1CC(param->m_msgData), unk1D8(0) {
    setResFile(m_cameraRes, nw4r::g3d::ResFile(param->m_cameraRes));
    m_unk42_7 = 0;
    copyWords(unk1B8, param->m_msgs, 3);
}

inline muAdvSaveDialogTask::~muAdvSaveDialogTask() {
    unk1D4->detachMuObject(unk1D0.get());
}

extern muAdvGameOverWords<3> lbl_33_data_408;   // { 0, 1, 2 }
extern muAdvGameOverWords<3> lbl_33_data_414;   // { 0, 2, 3 }

static inline void setCursor(muAdvSaveDialogTask* self, int cursor) {
    self->unk1D0->setFrameMatCol(static_cast<int>(cursor != 0));
    self->unk1B4 = cursor;
}

static inline void attachLines(muAdvSaveDialogTask* self, const s32* lines, const s32* nodes) {
    for (int i = 0; i < 3; i++) {
        self->unk1D4->attachScnMdlSimple(lines[i], self->unk1D0->m_sceneModel, nodes[i], 0.0625f);
        self->unk1D4->setAlignMode(lines[i], MuMsg::Align_Center);
        self->unk1D4->setFontColor(lines[i], 0, 0, 0, 0xFF);
    }
}

static inline void printLines(muAdvSaveDialogTask* self) {
    for (int i = 0; i < 3; i++) {
        self->unk1D4->printIndex(i, self->unk1B8[i], NULL);
    }
}

inline void muAdvSaveDialogTask::createModel() {
    muAdvSaveDialogTask* self = this;
    const char* modelName = "MenAdvCmn0000_TopN";
    if (self->unk1C8.GetResMdl(modelName).ptr() == NULL) {
        return;
    }
    self->unk1D0.reset(MuObject::create(&self->unk1C8, modelName, 0x10, NULL, Heaps::MenuInstance));
    g_gfSceneRoot->add(gfSceneRoot::Layer_Info, self->unk1D0->m_sceneModel);
    setNodeAnim(self->unk1D0.get(), 0);
    setVisAnim(self->unk1D0.get(), 0);
    setClrAnim(self->unk1D0.get(), 0);
    self->unk1D0->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
    setCursor(self, self->unk1B4);
    self->unk1D4.reset(MuMsg::create(1, Heaps::MenuInstance, Heaps::MenuResource));
    self->unk1D4->allocMsgBuf(0x100, 3);
    self->unk1D4->setMsgData(self->unk1CC);
    muAdvGameOverWords<3> nodes;
    muAdvGameOverWords<3> lines;
    lines = lbl_33_data_408;
    nodes = lbl_33_data_414;
    attachLines(self, lines.m_words, nodes.m_words);
    printLines(self);
}

inline void muAdvSaveDialogTask::controllProc() {
    switch (unk1D8) {
    case 0:
        unk1D8 = 0xC9;
    case 0xC9:
        if (unk1D0->isNodeAnimFinished()) {
            unk1D8 = 0xCF;
        }
        break;
    case 0xCF:
        unk1D8 = 0xD0;
        break;
    case 0xD0: {
        int input = m_controller.m_trigger;
        int cursor = getCursor();
        if ((input & 1) && cursor != 0) {
            cursor = 0;
        }
        if ((input & 2) && cursor < 1) {
            cursor = 1;
        }
        if (cursor != unk1B4) {
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            setCursor(this, cursor);
        }
        gfPadStatus status;
        g_gfPadSystem->getSysPadStatus(unk1B0, &status);
        if (status.m_buttonsPressedThisFrame.bits & 0x100) {
            g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
        } else if (status.m_buttonsPressedThisFrame.bits & 0x200) {
            unk1B4 = 1;
            g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
        } else {
            return;
        }
        setNodeAnim(unk1D0.get(), 1);
        unk1D8 = 0x102;
        break;
    }
    case 0x102:
        if (unk1D0->isNodeAnimFinished()) {
            unk1AC = 1;
            unk1D0->m_sceneModel->DetachFromParent();
            unk1D8 = 0x10B;
        }
        break;
    case 0x10B:
        break;
    }
}
