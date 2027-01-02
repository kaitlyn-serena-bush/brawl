#define NW4R_G3D_RES_GEN_MODE // opt-in: ScnMdl::CopiedMatAccess::GetResGenModeEx and ResGenMode

#include <cstdio>
#include <ef/ef_screen.h>
#include <gf/gf_archive.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_task.h>
#include <gm/gm_global.h>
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
    fn_1_3C68(unk3F4, Heaps::MenuInstance, "menu2/sc_adv_gameover.pac", unk3F0, 0x7D000);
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

// What the dialog is made from (fn_33_2AE0 copies it).
struct muAdvSaveDialogParam {
    s32 m_padNo;                            // 0x00
    void* m_cameraRes;                      // 0x04
    void* m_resFile;                        // 0x08
    void* m_msgData;                        // 0x0C
    s32 m_msgs[3];                          // 0x10
    u8 m_unk1C;                             // 0x1C
};
extern "C" muAdvSaveDialogTask* fn_33_2AE0(const muAdvSaveDialogParam* param);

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
    // HYPOTHESIS: the two volumes of the game record that the game over screen turns up again.
    (*(float**)((u8*)g_GameGlobal + 0x44))[1] = 1.0f;
    (*(float**)((u8*)g_GameGlobal + 0x44))[2] = 1.0f;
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
    task->unk2BC.reset(fn_33_2AE0(&param));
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

static inline void playPitched(float volume) {
    s32 handle = g_sndSystem->playSE(static_cast<SndID>(0x228F), -1, 0, 0, -1);
    if (handle >= 0) {
        g_sndSystem->setVol(handle, volume, 0);
        g_sndSystem->setPitch(handle, 0.9f);
    }
}

// Plays the sounds of the figures of the fighters that fall to the ground and hit it twice.
void muAdvGameOverTask::updateDropFigure() {
    int frame = getSceneFrame(this);
    if (frame == 0x8A) {
        playPitched(0.75f);
    } else if (frame == 0x9E) {
        playPitched(0.65f);
    }
    if (unk1C4 >= 1) {
        if (frame == 0x96) {
            playPitched(0.75f);
        } else if (frame == 0xA9) {
            playPitched(0.65f);
        }
    }
    if (unk1C4 >= 2) {
        if (frame == 0xA0) {
            playPitched(0.75f);
        } else if (frame == 0xB5) {
            playPitched(0.65f);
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

// One kind of model of the scene: its name, the objects it is made for (all of them, or one for begin == end), and its
// draw priority.
struct muAdvGameOverModel {
    const char* name;
    u8 begin;
    u8 end;
    u8 kind;
};

// TODO: clean up, give variables real names
namespace jj_24E4 {
typedef unsigned char u8;

typedef muAdvGameOverModel Entry;

struct Owner {
    char pad[0x35c];
    void* objs[1];
};

extern "C" {
void* create__8MuObjectFPQ34nw4r3g3d7ResFilePCciPQ34nw4r3g3d7ResFileQ25Heaps8HeapType(void*, const char*, int, void*, int);
void changeAnimN__8MuObjectFPCc(void*, const char*);
void setUpdateRate__16gfModelAnimationFf(void*, float);
char* strcpy(char*, const char*);
char* strcat(char*, const char*);
}

extern "C" void fn_33_24E4(void* self, const Entry* entries, int count, void* resFile) {
    char buf[64];
    int n;
    const Entry* entry = entries;
    void* obj;
    int i;
    int j;

    for (i = 0; i < count; i++, entry++) {
        n = 1;
        if (entry->begin < entry->end) {
            n = entry->end - entry->begin;
        }
        for (j = 0; j < n; j++) {
            obj = create__8MuObjectFPQ34nw4r3g3d7ResFilePCciPQ34nw4r3g3d7ResFileQ25Heaps8HeapType(
                resFile, entry->name, entry->kind, 0, 0x2a);
            const char* name = entry->name;
            ((Owner*)self)->objs[entry->begin + j] = obj;
            strcpy(buf, name);
            strcat(buf, "__0");
            changeAnimN__8MuObjectFPCc(obj, buf);
            if (*(void**)((char*)obj + 0x14) != 0) {
                setUpdateRate__16gfModelAnimationFf(*(void**)((char*)obj + 0x14), 0.0f);
            }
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
    static const muAdvGameOverModel models[4] = {
        { "MenAdvOver0000_TopN", 0, 0, 8 },
        { "MenAdvOver0010_TopN", 1, 11, 9 },
        { "MenAdvOver0011_TopN", 11, 21, 9 },
        { "MenAdvOver0012_TopN", 21, 31, 9 },
    };
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    jj_24E4::fn_33_24E4(this, models, 4, &unk248);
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
        Vec3f scale(0.1f * tex.ref().m_width, 0.1f * tex.ref().m_height, 1.0f);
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

// TODO: clean up, give variables real names
namespace jj_2AE0 {
extern "C" void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
extern "C" void* fn_33_2B24(void* obj, const void* self);

extern "C" void fn_33_2AE0(void* self) {
    void* p = __nw__FUlQ25Heaps8HeapType(0x1dc, 0x2a);
    if (p) {
        fn_33_2B24(p, self);
    }
}
}

extern "C" {
extern u8 lbl_33_data_3E8[]; // "muAdvSave"
extern u8 lbl_33_data_420[]; // the vtable of muAdvSaveDialogTask
void __ct__Q27utility12StandardMenuFPCciQ25Heaps8HeapType(void* self, const char* name, int pads, int heap);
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

// The constructor of muAdvSaveDialogTask (still a plain function: its vtable has no name here).
extern "C" void* fn_33_2B24(muAdvSaveDialogTask* self, const muAdvSaveDialogParam* param) {
    __ct__Q27utility12StandardMenuFPCciQ25Heaps8HeapType(self, (const char*)lbl_33_data_3E8, (u8)param->m_padNo, 0x2B);
    *(u8**)((u8*)self + 0x3C) = lbl_33_data_420;
    self->unk1AC = 0;
    self->unk1B0 = (u8)param->m_padNo;
    self->unk1B4 = 1;
    self->unk1C4 = param->m_unk1C;
    self->unk1C8 = nw4r::g3d::ResFile(param->m_resFile);
    self->unk1CC = param->m_msgData;
    *(void**)&self->unk1D0 = NULL;
    *(void**)&self->unk1D4 = NULL;
    self->unk1D8 = 0;
    setResFile(self->m_cameraRes, nw4r::g3d::ResFile(param->m_cameraRes));
    self->m_unk42_7 = 0;
    copyWords(self->unk1B8, param->m_msgs, 3);
    return self;
}

// TODO: clean up, give variables real names
namespace jj_2C08 {
typedef unsigned char u8;

class Obj {
    char pad[0x5C];
public:
    virtual void m(int);
};

extern "C" {
extern u8 lbl_33_data_420[];
void detachMuObject__5MuMsgFP8MuObject(void*, void*);
void __dt__5MuMsgFv(void*, int);
void __dt__Q27utility12StandardTaskFv(void*, int);
void __dl__FPv(void*);

void* fn_33_2C08(u8* object, int deleting)
{
    if (object) {
        *reinterpret_cast<void**>(object + 0x3C) = lbl_33_data_420;
        detachMuObject__5MuMsgFP8MuObject(*reinterpret_cast<void**>(object + 0x1D4), *reinterpret_cast<void**>(object + 0x1D0));
        if (object + 0x1D4) {
            __dt__5MuMsgFv(*reinterpret_cast<void**>(object + 0x1D4), 1);
        }
        if (object + 0x1D0) {
            Obj* t = *reinterpret_cast<Obj**>(object + 0x1D0);
            if (t) {
                t->m(1);
            }
        }
        if (object) {
            __dt__Q27utility12StandardTaskFv(object, 0);
        }
        if (deleting > 0) {
            __dl__FPv(object);
        }
    }
    return object;
}
}
}

// TODO: clean up, give variables real names
namespace jj_2CC0 {
extern "C" void fn_33_2CC0(void) {}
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

extern "C" void fn_33_2CC4(muAdvSaveDialogTask* self) {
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

// TODO: clean up, give variables real names
namespace jj_31CC {
extern "C" void fn_33_31D0(void);

extern "C" void fn_33_31CC(void) {
    fn_33_31D0();
}
}

// TODO: clean up, give variables real names
namespace jj_31D0 {

extern "C" {
int isNodeAnimFinished__8MuObjectFv(void*);
void DetachFromParent__Q34nw4r3g3d6G3dObjFv(void*);
extern char lbl_33_data_3E0[];
extern char lbl_33_data_3E4[];
}

struct Name { char s[65]; };
struct Self {
    char pad0[0x110];
    int input;
    char pad114[0x1ac-0x114];
    int done;
    int pad;
    int selection;
    char pad1b8[0x1d0-0x1b8];
    MuObject* obj;
    char pad1d4[4];
    int state;
};

extern "C" void fn_33_31D0(Self* self) {
    switch (self->state) {
    case 0:
        self->state = 0xc9;
    case 0xc9:
        if (isNodeAnimFinished__8MuObjectFv(self->obj)) self->state = 0xcf;
        break;
    case 0xcf:
        self->state = 0xd0;
        break;
    case 0xd0: {
        int input = self->input;
        int selection = self->selection;
        if ((input & 1) && selection != 0) selection = 0;
        if ((input & 2) && selection < 1) selection = 1;
        if (selection != *(int*)((char*)self + 0x1b4)) {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            self->obj->setFrameMatCol((float)(int)(selection != 0));
            self->selection = selection;
        }
        gfPadStatus status;
        g_gfPadSystem->getSysPadStatus(self->pad, &status);
        if (status.m_buttonsPressedThisFrame.bits & 0x100) {
            g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
        } else if (status.m_buttonsPressedThisFrame.bits & 0x200) {
            self->selection = 1;
            g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
        } else {
            return;
        }
        MuObject* obj = self->obj;
        char* mdl = *(char**)((char*)obj + 8);
        int off = *(int*)(mdl + 0x3c);
        const char* src = off ? mdl + off : 0;
        Name n1;
        Name n2;
        Name n3;
        Name n4;
        n1.s[0] = 0;
        strcat(n1.s, src);
        n2 = n1;
        strcat(n2.s, lbl_33_data_3E4);
        n3 = n2;
        sprintf(n3.s + strlen(n3.s), lbl_33_data_3E0, 1);
        n4 = n3;
        obj->changeNodeAnimNIf(n4.s);
        self->state = 0x102;
        break;
    }
    case 0x102:
        if (isNodeAnimFinished__8MuObjectFv(self->obj)) {
            self->done = 1;
            DetachFromParent__Q34nw4r3g3d6G3dObjFv(self->obj->m_sceneModel);
            self->state = 0x10b;
        }
        break;
    case 0x10b:
        break;
    }
}
}

// TODO: clean up, give variables real names
namespace jj_34B8 {
extern "C" s32 checkLoadFinish__13muVCTrialTaskCFv(void) {
    return 0x1;
}
}

// TODO: clean up, give variables real names
namespace jj_34C0 {
extern "C" s32 fn_33_34C0(void) {
    return 0x1;
}
}
