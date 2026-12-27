#pragma once
// Local BrawlHeaders shadow: adds the stLoaderPlayer constructor that stLoaderSandBag calls (sora_melee 0x23B4F4).
// The rest of the class is unchanged.

#include <StaticAssert.h>
#include <st/loader/st_loader.h>
#include <types.h>

class stLoaderPlayer : public stLoader {
public:
    enum Mode {
        Mode_Entry = 0x1,
        Mode_Appear = 0x2,
        Mode_Result = 0x6,
    };

    u32 m_playerId;
    int m_entryId;
    int m_slotId;
    char _0x54;
    u8 m_55; // HYPOTHESIS: the fighter number of the last entry (removeEntity stores the same value here and in m_56)
    u8 m_56; // the fighter number that addSlot loads (a Pokemon Trainer has several)
    u8 m_mode; // a Mode; a plain byte: the native code reads it with lbz
    u8 m_adventureUnitKind; // 0x58: handed to ftOwner::setAdventureUnitKind
    char _0x59;
    u8 m_characterKind; // a gmCharacterKind; a plain byte: the native code reads it with lbz
    u8 m_colorFileNo; // 0x5B: the colour file that was loaded (0x80: spy cloak)
    u8 m_entryColorFileNo; // 0x5C: the colour file the entry was made with
    // 0x5D. HYPOTHESIS: the meanings, from the loader's own use.
    bool m_5d_7 : 1; // the stickers of the player count
    bool m_5d_6 : 1; // the items that the fighter collected are recorded when it is removed; off for other consoles' players
    bool m_5d_5 : 1; // processBegin does nothing
    bool m_5d_4 : 1; // the Pokemon Trainer's Pokemon need no slot of their own
    bool m_5d_3 : 1; // there is no fighter to load: isLoad and isEntry are true at once
    bool m_5d_2 : 1; // set and cleared opposite to m_5d_3
    bool m_5d_1 : 1;
    bool m_5d_0 : 1;
    char _0x5e[2];

    // HYPOTHESIS: the player id type follows m_playerId.
    stLoaderPlayer(u32 playerId);
    void entryEntityResult();

    virtual void processBegin();
    virtual ~stLoaderPlayer();
    virtual void entryEntity();
    virtual void removeEntity();
    virtual bool isLoad();
    virtual bool isEmpty();
    virtual void setSuddenDeath();
    virtual void entryInfoBefore();
    virtual void entryInfo(bool);
    virtual void removeInfo();
    virtual void entryEntitySuddenDeath();
    virtual void entryEntityRebirth();
    virtual void entryEntityRebirthAdventure(u8);
    virtual void lockEntity();
    virtual void unlockEntity();
    virtual bool isEntry();
    virtual gmPlayerInitData* getWatchPlayerInitData();

    // The names are the map's, except for fn_27_23BB10.
    void descEntry(); // makes the ftManager entry and sets up its owner
    void removeInfoEntity();
    void removeEntityResult();
    void reloadSuddendeathFigther(); // the original's spelling
    bool isLoadOnAll();
    static float calcFighterLR(gmGlobalModeMelee* melee, u32 playerId);
    void fn_27_23BB10(); // placeholder name: reloads the fighter if the player picked another one
    bool requestResetNoContinueFigther(); // true for a Pokemon Trainer, whose first Pokemon comes back
    bool isSubLoaded();                   // the loader is at work
};
static_assert(sizeof(stLoaderPlayer) == 0x60, "Class is wrong size!");
