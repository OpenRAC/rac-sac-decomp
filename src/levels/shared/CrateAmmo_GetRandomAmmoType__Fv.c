/* CrateAmmo_GetRandomAmmoType__Fv -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a random ammo type from the range of the active player's gadget set. The last
 * type of the range is never picked.
 */

typedef struct GadgetState {
    char pad_00[0x44];
    int mode;                   /* 0x44 */
} GadgetState;

typedef struct PLAYER {
    char pad_00[0x574];
    GadgetState *gadgets;       /* 0x574 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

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
        return 2;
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

unsigned char CrateAmmo_GetRandomAmmoType__Fv(void)
{
    unsigned int first = GetFirstAmmo();
    unsigned int last = GetLastAmmo();

    return rand() % (last - first) + first;
}
