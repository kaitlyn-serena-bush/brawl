#pragma once
// Local BrawlHeaders shadow: one item collection per player (the original has room for four) and its add function.

#include <StaticAssert.h>
#include <revolution/OS/OSError.h>
#include <types.h>

struct gmStageData {
    // The trophies and stickers that a player picked up in the stage.
    struct ItemCollection {
        u16 m_num;
        short m_variations[256];
        u8 m_kinds[256];

        // HYPOTHESIS: the name; the fighter loader, Break the Targets and the Home-Run Contest share the code and its text.
        void add(int kind, int variation) {
            if (m_num < 0x100) {
                m_kinds[m_num] = kind;
                m_variations[m_num] = variation;
                OSReport("collection[%d] add Kind %d Variation %d\n", m_num, kind, variation);
                m_num++;
            }
        }
    };

    short m_exSetting;
    char _2[2];
    float m_motionRatio;
    float m_motionSubRatio;
    ItemCollection m_itemCollections[4];
};
static_assert(sizeof(gmStageData) == 3092, "Class is wrong size!");
