/* GLOBALVARS_SelectNextWeaponWithAmmo__FUii -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the next weapon of the quick select slots after the slot that holds a gadget
 * that can still be fired: one that needs no ammunition or has some left. Returns 0
 * when there is none.
 *
 * The retail code starts over one slot too late: after the last of the eight slots it
 * also reads the word behind them, the experience of the hero, as a gadget.
 */

typedef struct PlayerInfo {
    char pad_00[0x44];
    int slot;                               /* 0x44 */
} PlayerInfo;

typedef struct PLAYER {
    char pad_00[0x574];
    PlayerInfo *info;                       /* 0x574 */
} PLAYER;

typedef struct HeroProfile {
    int unk_00[3];                          /* 0x00 */
    unsigned int quickSelect[8];            /* 0x0C */
    int experience;                         /* 0x2C */
    char unk_30[4];                         /* 0x30 */
} HeroProfile;

typedef struct GlobalVars {
    char pad_00[0x198D0];
    HeroProfile profiles[2];                /* 0x198D0 */
} GlobalVars;

typedef struct GadgetData {
    char pad_00[0x60];
    int ammo;                               /* 0x60 */
} GadgetData;

extern GlobalVars *pGV;
extern PLAYER *g_pActivePlayer;
extern int GLOBALVARS_FindWhichSlotGadgetIsIn__FUi(unsigned int gadget);
struct GadgetInfo;
extern struct GadgetInfo *GADGET_IsWeapon__FUi(unsigned int gadget);
extern int GADGET_WeaponUsesAmmo__FUi(unsigned int gadget);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);

static __inline__ unsigned int GetQuickSelect(int slot)
{
    return pGV->profiles[g_pActivePlayer->info->slot].quickSelect[slot];
}

unsigned int GLOBALVARS_SelectNextWeaponWithAmmo__FUii(unsigned int gadget, int unused)
{
    int slot = GLOBALVARS_FindWhichSlotGadgetIsIn__FUi(gadget);
    int start;
    unsigned int i;

    /* The search starts at the slot after it, or at the first one when no slot holds it. */
    if (slot >= 0) {
        start = slot;
        start++;
    } else {
        start = 0;
    }
    for (i = 0, slot = start; i < 8; i++, slot++) {
        unsigned int next;

        slot = slot > 8 ? 0 : slot;
        next = GetQuickSelect(slot);
        if (GADGET_IsWeapon__FUi(next)) {
            if (!GADGET_WeaponUsesAmmo__FUi(next))
                return next;
            if (GADGET_GetData__FUi(next)->ammo != 0)
                return next;
        }
    }
    return 0;
}
