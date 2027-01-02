/* LightningUmbrella_Update__FP4Mobyf -- 1068 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the lightning umbrella: charges while fire is held, calls the storm once it is fully
 * charged, and on release strikes, plays the sounds and pays for the charge in ammo.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MobyType MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    char pad_76[0xA];
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct PlayerFlags {
    unsigned int word;              /* 0x00 */
    char pad_04[0xC];
} PlayerFlags;

typedef struct GadgetData {
    char pad_00[0x60];
    unsigned int ammo;              /* 0x60 */
} GadgetData;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short altFire;         /* 0x42 */
} GlobalVars;

typedef struct GlobalVarsRef {
    GlobalVars *vars;               /* 0x00 */
} GlobalVarsRef;

typedef struct ActivePlayerRef {
    PLAYER *player;                 /* 0x00 */
} ActivePlayerRef;

typedef struct SoundHandle {
    unsigned int bank;              /* 0x00 */
    unsigned int id;                /* 0x04 */
} SoundHandle;

typedef struct AudioEventConfig {
    float unk_00;                   /* 0x00 */
    float unk_04;                   /* 0x04 */
    float unk_08;                   /* 0x08 */
    float unk_0C;                   /* 0x0C */
    unsigned int unk_10;            /* 0x10 */
    unsigned char unk_14;           /* 0x14 */
} AudioEventConfig;

typedef struct LightningStormConfig LightningStormConfig;

typedef struct UmbrellaState {
    PLAYER *player;                 /* 0x00 */
    int unk_04;                     /* 0x04 */
    int usesAmmo;                   /* 0x08 */
    int cooldown;                   /* 0x0C */
    int unk_10;                     /* 0x10 */
    unsigned int charge;            /* 0x14 */
    int unk_18;                     /* 0x18 */
    int unk_1C;                     /* 0x1C */
    char pad_20[0x1C];
    int sound;                      /* 0x3C */
} UmbrellaState;

#define GADGET_LIGHTNING_UMBRELLA 0x10
#define MOD_LIGHTNING_STORM 0x1D
#define MODE_CHARGING 0x10
#define BUTTON_FIRE 0x40
#define BUTTON_ALT_FIRE 0x200

extern ActivePlayerRef g_pActivePlayer;
extern GlobalVarsRef pGV;
extern SoundHandle g_lightningUmbrella_SoundHandles[4];
extern SoundHandle D_L01_003B0770;
extern SoundHandle D_L01_003B0778;
extern SoundHandle D_L01_003B0788;
extern LightningStormConfig D_L01_0026C4B8;
extern AudioEventConfig D_L01_002AC700;
extern PlayerFlags PLAYER_GetFlags__FP6PLAYER(PLAYER *player);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int CLANK_IsDisguised__FP6PLAYER(PLAYER *player);
extern int CONTROLLER_GetButtonsDown__FUi(unsigned int controller);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a,
                                               int b, float start);
extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern void LightningStorm_Spawn__FP4MobyPC20LightningStormConfig(
    Moby *owner, const LightningStormConfig *config);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby,
                                                                 const SoundHandle *handle,
                                                                 float volume, float pitch, int a,
                                                                 float distance, unsigned char b,
                                                                 int c);
extern void MOBY_StopSound__FUi(unsigned int sound);
extern int WEAPON_GetCurrWeapAmmo__FPC6PLAYER(PLAYER *player);
struct AudioEvent;
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC3 *pos,
                                               unsigned int e, unsigned char f);

static __inline__ const unsigned int *Min(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

#define IsFireDown(buttons) \
    (((buttons) & BUTTON_FIRE) || (pGV.vars->altFire && ((buttons) & BUTTON_ALT_FIRE)))

static __inline__ void SetMode(Moby *moby, int mode)
{
    moby->mode = mode;
}

/* Back to the idle mode, unless the moby is in one of the basic or final modes. */
static __inline__ void ResetMode(Moby *moby)
{
    if (moby != 0 && moby->mode >= 4 && moby->mode < 0xFE)
        moby->mode = 0;
}

void LightningUmbrella_Update__FP4Mobyf(Moby *self, float dt)
{
    UmbrellaState *state = self->state;
    PLAYER *player = state->player;
    PlayerFlags flags = PLAYER_GetFlags__FP6PLAYER(player);
    GadgetData *gadget = GADGET_GetData__FUi(GADGET_LIGHTNING_UMBRELLA);
    int buttons;

    if (CLANK_IsDisguised__FP6PLAYER(g_pActivePlayer.player))
        self->flags |= 0x20;
    else
        self->flags &= ~0x20;
    buttons = CONTROLLER_GetButtonsDown__FUi(2);
    if (self->mode == MODE_CHARGING) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1) && MOBY_GetMobyAnim__FPC4Moby(self) == 5)
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 4, 0.125f, 0, 1, 0.0f);
        self->timer += 1.0f;
        if (self->timer >= 25.0f) {
            self->timer -= 25.0f;
            if (state->charge < 5) {
                state->charge++;
                if (state->charge == 5
                    && GADGET_IsModInstalled__FUiUi(GADGET_LIGHTNING_UMBRELLA,
                                                    MOD_LIGHTNING_STORM))
                    LightningStorm_Spawn__FP4MobyPC20LightningStormConfig(player->moby,
                                                                          &D_L01_0026C4B8);
            }
            if (MOBY_GetMobyAnim__FPC4Moby(self) != 5 && MOBY_GetMobyAnim__FPC4Moby(self) != 4) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 5, 0.125f, 0, 1, 0.0f);
                state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
                    self, g_lightningUmbrella_SoundHandles, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            }
        }
        if (!IsFireDown(buttons) || !WEAPON_GetCurrWeapAmmo__FPC6PLAYER(player)) {
            MOBY_StopSound__FUi(state->sound);
            ResetMode(self);
            state->unk_1C = 10;
            if (MOBY_GetMobyAnim__FPC4Moby(self) == 5 || MOBY_GetMobyAnim__FPC4Moby(self) == 4)
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 2, 0.125f, 0, 1, 0.0f);
            if (state->charge)
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L01_003B0778, 1.0f,
                                                                      1.0f, 1, 1.0f, 0, 0);
            else
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L01_003B0770, 1.0f,
                                                                      1.0f, 1, 1.0f, 0, 0);
            AudioEvent_Create__FffffPC4VEC3Uib(D_L01_002AC700.unk_00, D_L01_002AC700.unk_04,
                                               D_L01_002AC700.unk_08, D_L01_002AC700.unk_0C,
                                               &self->pos, D_L01_002AC700.unk_10,
                                               D_L01_002AC700.unk_14);
            if (state->usesAmmo) {
                if (state->charge) {
                    unsigned int cost = state->charge / 2 + 1;

                    gadget->ammo -= *Min(&cost, &gadget->ammo);
                } else {
                    gadget->ammo--;
                }
            }
        }
    } else {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1))
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 3, 0.125f, 0, 1, 0.0f);
        if (state->cooldown) {
            state->cooldown--;
        } else if ((flags.word & 0x20) && IsFireDown(buttons)) {
            state->cooldown = 50;
            if (!WEAPON_GetCurrWeapAmmo__FPC6PLAYER(player)) {
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L01_003B0788, 1.0f,
                                                                      1.0f, 1, 1.0f, 0, 0);
            } else {
                SetMode(self, MODE_CHARGING);
                state->unk_10 = 0;
                state->charge = 0;
                state->unk_1C = 0;
                self->timer = 0.0f;
            }
        }
    }
}
