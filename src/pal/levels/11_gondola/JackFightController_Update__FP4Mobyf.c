/* JackFightController_Update__FP4Mobyf -- 1380 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the fight against Jack: starts it when the player enters the trigger, takes the
 * vacuum out once Jack is weak, waits for it to be in hand and hooks its animation,
 * lets Jack go on after the dialogue, then keeps the fight camera.
 */

struct Moby;
struct Trigger;

typedef void (*AnimCallback)(struct Moby *moby);

typedef struct MobyAnim {
    char pad_00[0xB0];
    AnimCallback callback;      /* 0xB0 */
} MobyAnim;

typedef struct MobyType {
    char pad_00[0x0C];
    struct Moby *mobys;         /* 0x0C */
    char pad_10[0x20];
    unsigned int id;            /* 0x30 */
    char pad_34[0x08];
    int numMobys;               /* 0x3C */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47;
    MobyAnim *anim;             /* 0x48 */
    char pad_4C[0x08];
    void *params;               /* 0x54 */
    char pad_58[0x0C];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x08];
    float timer;                /* 0x70 */
    char pad_74[0x0C];
} Moby;

typedef struct FightParams {
    const struct Trigger *trigger;  /* 0x00 */
    Moby *jack;                 /* 0x04 */
    char pad_08[0x10];
    Moby *door;                 /* 0x18 */
} FightParams;

typedef struct DoorParams {
    char pad_00[0x3F];
    unsigned char closed;       /* 0x3F */
} DoorParams;

typedef struct State { char pad_00[0x44]; } State;
typedef struct StateMachine { State *state; } StateMachine;

typedef struct PLAYER {
    char pad_000[0x34C];
    int quickSelect;            /* 0x34C */
    int lastWeapon;             /* 0x350 */
    char pad_354[0x60];
    Moby *weapon;               /* 0x3B4 */
    char pad_3B8[0x844];
    State weaponState;          /* 0xBFC */
    StateMachine weaponStates;  /* 0xC40 */
} PLAYER;

typedef struct ActivePlayer { PLAYER *player; } ActivePlayer;
extern ActivePlayer g_pActivePlayer;
typedef struct LevelId { int value; } LevelId;
extern LevelId G_levelId;
/* The callback the weapon had before. */
typedef struct SavedCallback { AnimCallback call; } SavedCallback;
extern SavedCallback D_L11_00284E3C;
extern const char D_L11_002C18F8[];
extern const char D_L11_002C1908[];

extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const struct Trigger *trigger);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void JackOfAllTrades_Activate__FP4Moby(Moby *jack);
extern int JackOfAllTrades_IsBelowHPPcnt__FP4Mobyf(Moby *jack, float percent);
extern void JackOfAllTrades_Pause__FP4Mobyb(Moby *jack, int paused);
extern void JackFightController_VacuumAnimCallback__FP4Moby(Moby *moby);
extern void PLAYER_SetAlwaysStrafe__FP6PLAYERb(PLAYER *player, int enabled);
extern void PLAYER_SetInvulnerbilityTimer__Ff(float time);
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern unsigned int GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(unsigned int gadget, int status, unsigned char announce);
extern void WEAPON_SetNextWeapon__FP6PLAYERUi(PLAYER *player, unsigned int weapon);
extern void WEAPON_Update__FP6PLAYERf(PLAYER *player, float dt);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern unsigned int GLOBAL_GetFlagBitU16__FUiUc(unsigned int flag, unsigned char bit);
extern void *VID_MovieRequest__FUibPFPv_vPviT1(unsigned int movie, unsigned char loop, void (*done)(void *), void *data, int priority, unsigned char skippable);
extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void MOBY_DestroyAllByType__FP8MobyType(MobyType *type);
extern void CAMDRIVER_SetTargetJoyInputs__Fff(float x, float y);
extern void CAMDRIVER_DisableCenterControl__Fv(void);
extern void CAMDRIVER_EnableControl__Fb(int enable);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time, int blend);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float lookUp, int camera, float time, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time, int blend);
extern void SCRNQUICKSEL_RefreshNoQuickSelect__FUi(unsigned int mode);
extern void SCRNMAP_EnableMapView__Fb(int enable);
extern int LevelMusic_IsVOPlayingOrQueued__Fv(void);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);

/* The levels share their movie sets by groups of three. */
static __inline__ int GetVideoLevel(int level)
{
    if (level != 0) {
        return (level - 1) / 3 + 1;
    }
    return 0;
}

static __inline__ void DestroyAll(unsigned int id)
{
    MobyType *type = MOBY_GetType__FUi(id);
    Moby *moby = type->mobys;
    Moby *end = moby + type->numMobys;

    for (; moby != end; moby++) {
        if (moby->flags & 1)
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    }
}

static __inline__ void GiveGadget(unsigned int gadget)
{
    GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(gadget, 1, GADGET_PlayerHasGadget__FUi(gadget) ^ 1);
}

#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); \
    } while (0)

/* Holds the camera behind the player for the fight. */
static __inline__ void SetFightCamera(const float *level, const float *time)
{
    CAMDRIVER_SetTargetJoyInputs__Fff(*level, *level);
    CAMDRIVER_DisableCenterControl__Fv();
    CAMDRIVER_EnableControl__Fb(0);
    CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(14.0f, 15, *time, 2);
    CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(*level, 15, *time, 2);
    CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(3.8f, 15, *time, 2);
}

void JackFightController_Update__FP4Mobyf(Moby *self, float dt)
{
    FightParams *params = self->params;

    if (self->mode == 0) {
        if (GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->trigger)) {
            PLAYER *player;

            SHOW_HELP(D_L11_002C18F8, -0x11E);
            JackOfAllTrades_Activate__FP4Moby(params->jack);
            self->mode = 1;
            player = g_pActivePlayer.player;
            PLAYER_SetAlwaysStrafe__FP6PLAYERb(player, 1);
            GiveGadget(0x13);
            WEAPON_SetNextWeapon__FP6PLAYERUi(player, 0x13);
            player->lastWeapon = 0;
            if (!GLOBAL_GetFlagBitU16__FUiUc((GetVideoLevel(G_levelId.value) - 1) * 2, 2))
                VID_MovieRequest__FUibPFPv_vPviT1(2, 0, 0, 0, 0, 1);
            if (G_levelId.value == 12)
                DestroyAll(0x0C9A56A3);
            ((DoorParams *)params->door->params)->closed = 1;
            DestroyAll(0xDF4130FC);
        }
    } else if (self->mode == 1) {
        const float level = 0.0f, time = 1.0f;
        Moby *jack;

        SetFightCamera(&level, &time);
        g_pActivePlayer.player->quickSelect = 0x13;
        SCRNQUICKSEL_RefreshNoQuickSelect__FUi(20);
        SCRNMAP_EnableMapView__Fb(0);
        jack = params->jack;
        if (JackOfAllTrades_IsBelowHPPcnt__FP4Mobyf(jack, 0.55f) && !LevelMusic_IsVOPlayingOrQueued__Fv()) {
            self->mode = 2;
            self->timer = 50.0f;
            PLAYER_SetAlwaysStrafe__FP6PLAYERb(g_pActivePlayer.player, 0);
            SHOW_HELP(D_L11_002C1908, -0xE5);
            CONTROLLER_SetActiveContext__FUi(0x200);
            JackOfAllTrades_Pause__FP4Mobyb(jack, 1);
            MOBY_DestroyAllByType__FP8MobyType(MOBY_GetType__FUi(0x11B8E6F4));
            MOBY_DestroyAllByType__FP8MobyType(MOBY_GetType__FUi(0x0E3225A4));
            MOBY_DestroyAllByType__FP8MobyType(MOBY_GetType__FUi(0x28130DD7));
            MOBY_DestroyAllByType__FP8MobyType(MOBY_GetType__FUi(0x9829C460));
        }
    } else if (self->mode == 2) {
        PLAYER_SetInvulnerbilityTimer__Ff(25.0f);
        self->timer -= 1.0f;
        if (self->timer <= 0.0f) {
            PLAYER *player;

            GiveGadget(0x14);
            player = g_pActivePlayer.player;
            WEAPON_SetNextWeapon__FP6PLAYERUi(player, 0x14);
            player->lastWeapon = 0;
            WEAPON_Update__FP6PLAYERf(player, 0.0f);
            WEAPON_Update__FP6PLAYERf(player, 0.0f);
            SetActiveState__12StateMachineP5State(&player->weaponStates, &player->weaponState);
            self->mode = 3;
        }
    } else if (self->mode == 3) {
        PLAYER *player;

        PLAYER_SetInvulnerbilityTimer__Ff(25.0f);
        player = g_pActivePlayer.player;
        if (player->weapon != 0 && player->weapon->type->id == 0x22F1B404) {
            D_L11_00284E3C.call = player->weapon->anim->callback;
            player->weapon->anim->callback = JackFightController_VacuumAnimCallback__FP4Moby;
            self->mode = 4;
        }
    } else if (self->mode == 4) {
        PLAYER_SetInvulnerbilityTimer__Ff(25.0f);
        if (!LevelMusic_IsVOPlayingOrQueued__Fv()) {
            CONTROLLER_SetActiveContext__FUi(2);
            JackOfAllTrades_Pause__FP4Mobyb(params->jack, 0);
            self->mode = 5;
        }
    } else if (self->mode == 5) {
        const float level = 0.0f, time = 1.0f;
        PLAYER *player = g_pActivePlayer.player;

        SetFightCamera(&level, &time);
        SCRNQUICKSEL_RefreshNoQuickSelect__FUi(20);
        player->lastWeapon = 0;
    }
}
