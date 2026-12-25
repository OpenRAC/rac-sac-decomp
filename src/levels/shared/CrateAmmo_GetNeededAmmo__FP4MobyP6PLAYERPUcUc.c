/* CrateAmmo_GetNeededAmmo__FP4MobyP6PLAYERPUcUc -- 692 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks at random an ammo type the player needs and that is not in the excluded list:
 * first among owned weapons that are not full (type 0x11 left out), then among all owned
 * weapons, then among all types that drop ammo. Returns 0 when there is none.
 */

typedef struct GadgetState {
    char pad_00[0x44];
    int mode;                   /* 0x44 */
} GadgetState;

typedef struct PLAYER {
    char pad_00[0x574];
    GadgetState *gadgets;       /* 0x574 */
} PLAYER;

typedef struct GadgetDef {
    char pad_00[0x40];
    int maxAmmo;                /* 0x40 */
} GadgetDef;

typedef struct GadgetData {
    char pad_00[0x60];
    int ammo;                   /* 0x60 */
} GadgetData;

struct Moby;

extern PLAYER *g_pActivePlayer;

extern int WEAPON_PlayerHasWeapon__FP6PLAYERUi(PLAYER *player, unsigned int id);
extern int GADGET_DropsAmmo__FUi(unsigned int id);
extern GadgetDef *GADGET_GetDataDef__FUi(unsigned int id);
extern GadgetData *GADGET_GetData__FUi(unsigned int id);
extern int GADGET_PlayerHasButItIsHidden__FUi(unsigned int id);
extern int rand(void);

/* Whether a gadget mode is the given one. */
static __inline__ int IsMode(int mode, int wanted)
{
    return mode == wanted;
}

/* First ammo type of the active player's gadget set. */
static __inline__ int GetFirstAmmo(void)
{
    int mode = g_pActivePlayer->gadgets->mode;

    if (IsMode(mode, 1)) {
        return 0xB;
    }
    if (IsMode(mode, 0)) {
        return 1;
    }
    return 0x13;
}

/* Last ammo type of the active player's gadget set. */
static __inline__ int GetLastAmmo(void)
{
    int mode = g_pActivePlayer->gadgets->mode;

    if (IsMode(mode, 1)) {
        return 0x12;
    }
    if (IsMode(mode, 0)) {
        return 0xA;
    }
    return 0x15;
}

unsigned char CrateAmmo_GetNeededAmmo__FP4MobyP6PLAYERPUcUc(struct Moby *self, PLAYER *player, unsigned char *excluded, unsigned char excludedCount)
{
    unsigned int found[24];
    unsigned int first = GetFirstAmmo();
    unsigned int last = GetLastAmmo();
    int count = 0;

    {
        unsigned char id;

        for (id = first; id <= last; id++) {
            if (WEAPON_PlayerHasWeapon__FP6PLAYERUi(player, id) && GADGET_DropsAmmo__FUi(id)) {
                GadgetDef *def = GADGET_GetDataDef__FUi(id);

                if (def->maxAmmo != GADGET_GetData__FUi(id)->ammo && !GADGET_PlayerHasButItIsHidden__FUi(id) && id != 0x11) {
                    unsigned char i;

                    for (i = 0; i < excludedCount; i++) {
                        if (excluded[i] == id) {
                            goto next1;
                        }
                    }
                    found[count++] = id;
                }
            }
        next1:;
        }
    }
    if (count != 0) {
        return found[rand() % count];
    }
    {
        unsigned char id;

        for (id = first; id <= last; id++) {
            if (WEAPON_PlayerHasWeapon__FP6PLAYERUi(player, id) && GADGET_DropsAmmo__FUi(id) && !GADGET_PlayerHasButItIsHidden__FUi(id)) {
                unsigned char i;

                for (i = 0; i < excludedCount; i++) {
                    if (excluded[i] == id) {
                        goto next2;
                    }
                }
                found[count++] = id;
            }
        next2:;
        }
    }
    if (count != 0) {
        return found[rand() % count];
    }
    {
        unsigned char id;

        for (id = first; id <= last; id++) {
            if (GADGET_DropsAmmo__FUi(id)) {
                unsigned char i;

                for (i = 0; i < excludedCount; i++) {
                    if (excluded[i] == id) {
                        goto next3;
                    }
                }
                found[count++] = id;
            }
        next3:;
        }
    }
    if (count == 0) {
        return 0;
    }
    return found[rand() % count];
}
