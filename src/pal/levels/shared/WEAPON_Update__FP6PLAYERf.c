/* WEAPON_Update__FP6PLAYERf -- 1428 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the gadget in the hands of the player for one frame. While the player is hidden, only the gadget is hidden too.
 * Otherwise puts away the old gadget and creates the next one when a change was asked for, plays the animation that
 * brings it out, gives it to the player when that is done, updates it, shows the parts of its model that belong to it
 * and refreshes the ammunition counter.
 *
 * The retail code also tests the wanted gadget for zero a second time when it remembers the last two, and compares the
 * inverted 16-bit group mask of both gadgets with zero, which it never is.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MATRIX4 MATRIX4;
struct Moby;
struct PLAYER;

typedef struct MobyType {
    char pad_00[0x1C];
    void (*update)(struct Moby *moby, float dt); /* 0x1C */
} MobyType;

typedef struct MobyMesh {
    char pad_00[0x118];
    unsigned int hiddenGroups;              /* 0x118 */
} MobyMesh;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[4];
    MobyType *type;                         /* 0x40 */
    char pad_44;
    unsigned char state;                    /* 0x45 */
    char pad_46[6];
    MobyMesh *mesh;                         /* 0x4C */
    char pad_50[0x14];
    int flags;                              /* 0x64 */
    char pad_68[0xC];
    unsigned short groupMask;               /* 0x74 */
} Moby;

typedef struct GadgetState {
    char pad_00[0x38];
    void (*beforeChange)(struct PLAYER *player); /* 0x38 */
    char pad_3C[8];
    int playerIndex;                        /* 0x44 */
} GadgetState;

typedef struct PLAYER {
    char pad_000[0x264];
    unsigned int flags;                     /* 0x264 */
    char pad_268[0xD0];
    int field_338;                          /* 0x338 */
    int field_33C;                          /* 0x33C */
    char pad_340[4];
    unsigned int currentWeapon;             /* 0x344 */
    unsigned int nextWeapon;                /* 0x348 */
    unsigned int recentWeapons[2];          /* 0x34C */
    char pad_354[4];
    int field_358;                          /* 0x358 */
    int field_35C;                          /* 0x35C */
    unsigned int weaponInHand;              /* 0x360 */
    int field_364;                          /* 0x364 */
    unsigned int weaponState;                        /* 0x368 */
    float field_36C;                        /* 0x36C */
    unsigned char field_370;                /* 0x370 */
    unsigned char gadgetInHand;             /* 0x371 */
    char pad_372;
    unsigned char field_373;                /* 0x373 */
    char pad_374[0x34];
    VEC3 field_3A8;                         /* 0x3A8 */
    Moby *weapon;                           /* 0x3B4 */
    Moby *secondWeapon;                     /* 0x3B8 */
    char pad_3BC[0x1B8];
    GadgetState *gadgets;                   /* 0x574 */
} PLAYER;

typedef struct GadgetDef {
    unsigned int id;                        /* 0x00 */
    unsigned int uid;                       /* 0x04 */
    float field_08;                         /* 0x08 */
    unsigned char field_0C;                 /* 0x0C */
    char pad_0D[0x33];
    int maxAmmo;                            /* 0x40 */
} GadgetDef;

typedef struct GadgetData {
    char pad_00[0x60];
    int ammo;                               /* 0x60 */
} GadgetData;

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
extern PLAYER *g_pActivePlayer;
extern const MATRIX4 g_identityMatrix;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern GadgetDef *GADGET_GetDataDef__FUi(unsigned int gadget);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void *GADGET_IsWeapon__FUi(unsigned int gadget);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int id, unsigned int uid, const MATRIX4 *matrix, unsigned char flags);
extern void MOBY_DestroyMobyCompletely__FP4Mobyb(Moby *moby, int final);
extern int MOBY_GetNumMobyAnimations__FPC4Moby(const Moby *moby);
extern int CLANK_IsDisguised__FP6PLAYER(PLAYER *player);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int id, float blend, unsigned char restart,
    unsigned char loop, float time);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int id, float time);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const void *pos, float volume,
    float pitch, int flag, float near, float far, float f4);
extern void MOBY_SetOwner__FP4MobyP6PLAYER(Moby *moby, PLAYER *player);
extern void PLAYER_SetGunMeshGroupVisibility__FP6PLAYERUs(PLAYER *player, int groups);
extern void HUD_SetAmmoCounterAmmount__Fi(int value);
extern void HUD_SetAmmoCounterMaxAmmo__Fi(int value);
extern void HUD_ShowAmmoCounter__Fi(int frames);

static __inline__ int IsSecondPlayer(const PLAYER *player)
{
    return player->gadgets->playerIndex == 1;
}

typedef struct Bool {
    unsigned char value;
} Bool;

/* The gadget appears without its animation when the second player is disguised. */
static __inline__ Bool ShowsAnimation(PLAYER *player)
{
    Bool shows;

    shows.value = !IsSecondPlayer(player) || !CLANK_IsDisguised__FP6PLAYER(player);
    return shows;
}

/* The mask is extended before it is inverted, so the test always succeeds. */
static __inline__ void HideOtherGroups(Moby *moby)
{
    if (moby->mesh != 0) {
        unsigned int groups = ~moby->groupMask;

        if (groups != 0) {
            moby->mesh->hiddenGroups = groups;
        }
    }
}

static __inline__ void Clear(VEC3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

/* Gives the gadget to the player when it has come out, then updates and shows it. */
static __inline__ void UpdateGadget(PLAYER *player, int done, float dt)
{
    Moby *weapon;

    if (done) {
        if (player->weapon == 0) {
            return;
        }
        player->weaponState = 0;
        player->gadgetInHand = 1;
        player->weapon->state = 0;
        if (MOBY_GetNumMobyAnimations__FPC4Moby(player->weapon)) {
            MOBY_SnapMobyAnim__FP4MobyUif(player->weapon, 0, 0.0f);
        }
    }
    weapon = player->weapon;
    if (weapon != 0 && !(weapon->flags & 0x20)) {
        if (weapon->type != 0 && weapon->type->update != 0 && player->gadgetInHand) {
            weapon->type->update(weapon, dt);
        }
        HideOtherGroups(weapon);
    }
}

void WEAPON_Update__FP6PLAYERf(PLAYER *player, float dt)
{
    int done;

    if (player->flags & 0x2000000) {
        if (player->weapon != 0) {
            player->weapon->flags |= 0x20;
        }
        return;
    }
    if (player->weapon != 0) {
        player->weapon->flags &= ~0x20;
    }
    if (player->gadgetInHand) {
        player->weaponInHand = player->currentWeapon;
    }
    done = 0;
    switch (player->weaponState) {
    case 0:
        if (player->gadgets->beforeChange != 0) {
            player->gadgets->beforeChange(player);
        }
        if (player->nextWeapon != 0) {
            player->weaponState = 2;
            if (player->field_358 == 0 && player->field_35C == 0 && player->currentWeapon != 1 && player->nextWeapon != 1
                && player->currentWeapon != 0 && player->nextWeapon != 0) {
                player->recentWeapons[1] = player->currentWeapon;
                player->recentWeapons[0] = player->nextWeapon;
            } else if (player->currentWeapon < 2 && player->recentWeapons[0] != player->nextWeapon
                && player->nextWeapon != player->currentWeapon) {
                player->recentWeapons[1] = player->recentWeapons[0];
                player->recentWeapons[0] = player->nextWeapon;
            }
            player->currentWeapon = player->nextWeapon;
            player->nextWeapon = 0;
            player->gadgetInHand = 0;
            pGV.vars->weapons[player->gadgets->playerIndex].current = player->currentWeapon;
            pGV.vars->weapons[player->gadgets->playerIndex].recent[0] = player->recentWeapons[0];
            pGV.vars->weapons[player->gadgets->playerIndex].recent[1] = player->recentWeapons[1];
        }
        break;
    case 1:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->weapon, 1)) {
            player->weaponState = 2;
        }
        break;
    case 2: {
        GadgetDef *def = GADGET_GetDataDef__FUi(player->currentWeapon);

        if (def != 0) {
            Moby *moby;

            player->field_33C = 0;
            player->field_338 = 0;
            moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(def->id, def->uid, &g_identityMatrix, 0);
            if (moby == 0) {
                done = 1;
                pGV.vars->weapons[player->gadgets->playerIndex].current = player->currentWeapon;
                break;
            }
            if (player->weapon != 0) {
                MOBY_DestroyMobyCompletely__FP4Mobyb(player->weapon, 1);
            }
            player->weapon = moby;
            moby->flags |= 0x10;
            player->field_36C = def->field_08;
            player->field_370 = def->field_0C;
            if (player->currentWeapon != 1 && player->weapon != 0) {
                if (MOBY_GetNumMobyAnimations__FPC4Moby(player->weapon) >= 2u && ShowsAnimation(player).value) {
                    player->weaponState = 3;
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->weapon, 1, 0.1f, 0, 1, 0.0f);
                    player->weapon->state = 3;
                } else {
                    player->weaponState = 0xFD;
                    player->weapon->state = 0xFD;
                }
                if (g_pActivePlayer->gadgets->playerIndex == 0) {
                    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x36919224, 0x556EA0EC, &player->weapon->pos, 1.0f, 1.0f, 1,
                        1.0f, 1.0f, 1.0f);
                }
            } else {
                done = 1;
            }
            MOBY_SetOwner__FP4MobyP6PLAYER(moby, player);
            if (player->weapon != 0) {
                PLAYER_SetGunMeshGroupVisibility__FP6PLAYERUs(player, player->weapon->groupMask);
            }
        }
        break;
    }
    case 3:
        if ((player->weapon != 0 && MOBY_CheckMobyAnimDone__FPC4Mobyb(player->weapon, 1)) || player->field_364 == 1) {
            done = 1;
        }
        break;
    case 0xFD:
        done = 1;
        break;
    case 0x19:
        /* Nothing to do; the retail code tests for this state too. */
        break;
    }
    UpdateGadget(player, done, dt);
    if (player->secondWeapon != 0 && !(player->secondWeapon->flags & 0x20)) {
        HideOtherGroups(player->secondWeapon);
    }
    if (GADGET_IsWeapon__FUi(player->currentWeapon)) {
        GadgetData *data = GADGET_GetData__FUi(player->currentWeapon);
        GadgetDef *def = GADGET_GetDataDef__FUi(player->currentWeapon);

        if (data != 0 && def != 0 && def->maxAmmo != 0) {
            HUD_SetAmmoCounterAmmount__Fi(data->ammo);
            HUD_SetAmmoCounterMaxAmmo__Fi(def->maxAmmo);
            HUD_ShowAmmoCounter__Fi(0x4B);
        }
    } else {
        HUD_SetAmmoCounterMaxAmmo__Fi(0);
        HUD_ShowAmmoCounter__Fi(0x4B);
    }
    player->field_373 = 0;
    Clear(&player->field_3A8);
}
