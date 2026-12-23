/* WEAPON_Init__FP6PLAYER -- 396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the player's weapon data: the weapon to start with, the recent ones from
 * the saved game data or the defaults, and the sound of switching.
 */

typedef struct GadgetState {
    char pad_00[0x44];
    int playerIndex;                        /* 0x44 */
} GadgetState;

typedef struct WeaponTimer {
    int field_00;                           /* 0x00 */
    int field_04;                           /* 0x04 */
    int field_08;                           /* 0x08 */
} WeaponTimer;

typedef struct WeaponState {
    int field_00;                           /* 0x00 */
    int field_04;                           /* 0x04 */
    char pad_08[4];
    unsigned int current;                   /* 0x0C */
    unsigned int field_10;                  /* 0x10 */
    unsigned int recent[2];                 /* 0x14 */
    char pad_1C[4];
    int field_20;                           /* 0x20 */
    int field_24;                           /* 0x24 */
    char pad_28[4];
    unsigned int next;                      /* 0x2C */
    int state;                              /* 0x30 */
    float field_34;                         /* 0x34 */
    unsigned char field_38;                 /* 0x38 */
    unsigned char field_39;                 /* 0x39 */
    int field_3C;                           /* 0x3C */
    int field_40;                           /* 0x40 */
    char pad_44[0xC];
    float field_50;                         /* 0x50 */
    char pad_54[0x1C];
    WeaponTimer field_70;                   /* 0x70 */
} WeaponState;

typedef struct PLAYER {
    char pad_000[0x338];
    WeaponState weapon;                     /* 0x338 */
    char pad_3B4[0x1C0];
    GadgetState *gadgets;                   /* 0x574 */
} PLAYER;

/* Names a loaded sound; copied as unaligned bytes. */
typedef struct SOUND_ASSET_HANDLE {
    unsigned char data[8];                  /* 0x00 */
} SOUND_ASSET_HANDLE;

/* The weapons remembered for one player. */
typedef struct SavedWeapons {
    unsigned int current;                   /* 0x00 */
    unsigned int recent[2];                 /* 0x04 */
    char pad_0C[0x28];
} SavedWeapons;

typedef struct GlobalVars {
    char pad_00000[0x198D0];
    SavedWeapons weapons[2];                /* 0x198D0 */
} GlobalVars;

typedef struct GlobalVarsRef {
    GlobalVars *vars;                       /* 0x00 */
} GlobalVarsRef;

extern GlobalVarsRef pGV;
extern unsigned int g_weaponDefaultGadget[];
extern unsigned int g_weaponStartGadget[];
extern SOUND_ASSET_HANDLE D_L01_002D7BA0;
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

static __inline__ void ResetTimer(WeaponTimer *timer)
{
    timer->field_00 = 0;
    timer->field_04 = 0;
    timer->field_08 = 0;
}

void WEAPON_Init__FP6PLAYER(PLAYER *player)
{
    WeaponState *weapon = &player->weapon;
    int index = player->gadgets->playerIndex;

    if (pGV.vars->weapons[index].current != 0) {
        weapon->field_10 = pGV.vars->weapons[index].current;
    } else {
        weapon->field_10 = 0;
    }
    if (pGV.vars->weapons[index].recent[0] != 0) {
        weapon->recent[0] = pGV.vars->weapons[index].recent[0];
    } else if (GADGET_PlayerHasGadget__FUi(g_weaponDefaultGadget[index])) {
        weapon->recent[0] = g_weaponDefaultGadget[index];
    } else {
        weapon->recent[0] = 0;
    }
    if (pGV.vars->weapons[index].recent[1] != 0) {
        weapon->recent[1] = pGV.vars->weapons[index].recent[1];
    } else {
        weapon->recent[1] = 0;
    }
    weapon->current = g_weaponStartGadget[index];
    weapon->field_34 = 1.0f;
    weapon->next = 0;
    weapon->field_20 = 0;
    weapon->field_24 = 0;
    weapon->field_38 = 0;
    weapon->field_3C = 1;
    weapon->field_40 = 1;
    weapon->field_00 = 0;
    weapon->field_39 = 1;
    weapon->field_50 = 1.0f;
    weapon->field_04 = 0;
    ResetTimer(&weapon->field_70);
    LoadSound(&D_L01_002D7BA0, 0xAA2CD93E, 0x8FCE367C);
}
