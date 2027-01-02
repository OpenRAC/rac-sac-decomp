/* MoneyClipWeapon_Update__FP4Mobyf -- 820 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the money clip weapon: aims the reticle and fires on the button, then
 * throws the lure once the throw delay has passed.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct AimMatrix {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} AimMatrix;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC4 pos;                               /* 0x30 */
    char pad_40[0x45 - 0x40];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x54 - 0x46];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    char pad_5C[0x70 - 0x5C];
    float timer;                            /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                             /* 0x260 */
    unsigned int flags;                     /* 0x264 */
} PLAYER;

typedef struct Reticle {
    char unk_00[0x28];
} Reticle;

typedef struct MoneyClipState {
    PLAYER *owner;                          /* 0x00 */
    Moby *lure;                             /* 0x04 */
    Reticle reticle;                        /* 0x08 */
    VEC3 target;                            /* 0x30 */
    int cooldown;                           /* 0x3C */
} MoneyClipState;

typedef struct GadgetData {
    char pad_00[0x60];
    int ammo;                               /* 0x60 */
} GadgetData;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short altFire;                 /* 0x42 */
} GlobalVars;

typedef struct GlobalVarsRef {
    GlobalVars *vars;
} GlobalVarsRef;

typedef struct PlayerRef {
    PLAYER *player;
} PlayerRef;

typedef struct GloveConfig GloveConfig;
typedef struct SoundHandle SoundHandle;

extern GlobalVarsRef pGV;
extern PlayerRef g_pActivePlayer;
extern const GloveConfig G_moneyClipLureConfig;
extern const SoundHandle D_L01_003B08F0;
extern const char D_L01_002A8E10[];

extern Moby *MoneyClipLure_Create__FP4Moby(Moby *weapon);
extern void MoneyClipLure_Fire__FP4MobyPC4VEC3T1(Moby *lure, const void *from, const VEC3 *to);
extern void Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(Reticle *reticle, int locked, void *target, int type);
extern const AimMatrix *PLAYER_GetAimMatrix__FP6PLAYER(PLAYER *player);
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern int Glove_DrawReticleFirstPerson__FP4MobyPC7MATRIX4P4VEC3P7ReticlePC11GloveConfigUi(Moby *self, const AimMatrix *aim, VEC3 *target, Reticle *reticle, const GloveConfig *config, unsigned int flags);
extern int Glove_DrawReticleRegular__FP4MobyPC4VEC3P4VEC3P7ReticlePC11GloveConfigUi(Moby *self, const VEC3 *direction, VEC3 *target, Reticle *reticle, const GloveConfig *config, unsigned int flags);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound, float volume, float pitch, int b, float distance, unsigned char c, int d);
extern int HUDHELP_IsHelpShowing__Fv(void);
extern int rand(void);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void MoneyClipWeapon_PreRenderCallback__FPC18DRAW_RenderContextPv(const void *context, void *self);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(void (*callback)(const void *, void *), void *arg, unsigned int flags);

static __inline__ void Scale(VEC3 *out, const VEC4 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static __inline__ void AddScaled(VEC3 *out, const VEC4 *v, float s)
{
    out->x += v->x * s;
    out->y += v->y * s;
    out->z += v->z * s;
}

static __inline__ float RandomUnit(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

/* Puts the moby back in its first mode, unless it is in a reserved one. */
static __inline__ void ResetMode(Moby *moby)
{
    if (moby != 0) {
        if (moby->mode >= 4) {
            if (moby->mode < 0xFE) moby->mode = 0;
        }
    }
}

/* Now and then shows a help message, if none is on screen. */
#define SHOW_HELP_SOMETIMES(text, id, chance)                                       \
    do {                                                                            \
        if (!HUDHELP_IsHelpShowing__Fv() && RandomUnit() < (chance)) {              \
            HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0);               \
        }                                                                           \
    } while (0)

void MoneyClipWeapon_Update__FP4Mobyf(Moby *self, float dt)
{
    MoneyClipState *state = self->state;

    switch (self->mode) {
    case 0: {
        PLAYER *owner = state->owner;
        Reticle *reticle;
        const AimMatrix *aim;
        GadgetData *gadget;
        int aimed;

        if (state->cooldown > 0) {
            state->cooldown--;
            break;
        }
        if (state->lure == 0) {
            state->lure = MoneyClipLure_Create__FP4Moby(self);
            if (state->lure == 0) return;
        }
        reticle = &state->reticle;
        Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(reticle, 0, 0, 1);
        aim = PLAYER_GetAimMatrix__FP6PLAYER(owner);
        if (FIRSTPERSON_IsActive__FP6PLAYER(owner)) {
            aimed = Glove_DrawReticleFirstPerson__FP4MobyPC7MATRIX4P4VEC3P7ReticlePC11GloveConfigUi(self, aim, &state->target, reticle, &G_moneyClipLureConfig, 0);
        } else {
            VEC3 direction;

            Scale(&direction, &aim->up, 0.8660254f);
            AddScaled(&direction, &aim->forward, 0.5f);
            aimed = Glove_DrawReticleRegular__FP4MobyPC4VEC3P4VEC3P7ReticlePC11GloveConfigUi(self, &direction, &state->target, reticle, &G_moneyClipLureConfig, 0);
        }
        gadget = GADGET_GetData__FUi(0x12);
        if (gadget->ammo != 0 && aimed && (owner->flags & 0x20)) {
            if ((CONTROLLER_GetButtonsPressed__FUi(2) & 0x40)
                || (pGV.vars->altFire != 0 && (CONTROLLER_GetButtonsPressed__FUi(2) & 0x200))) {
                gadget->ammo--;
                self->mode = 0x16;
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(g_pActivePlayer.player->moby, &D_L01_003B08F0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                state->cooldown = 25;
                self->timer = 0.5f;
            }
        }
        break;
    }
    case 0x16:
        self->timer -= 1.0f / 25.0f;
        if (self->timer <= 0.0f) {
            MoneyClipLure_Fire__FP4MobyPC4VEC3T1(state->lure, &self->pos, &state->target);
            state->lure = 0;
            self->timer = 0.0f;
            SHOW_HELP_SOMETIMES(D_L01_002A8E10, -0x175, 0.15f);
            ResetMode(self);
        }
        break;
    }
    if (state->lure != 0) {
        DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(MoneyClipWeapon_PreRenderCallback__FPC18DRAW_RenderContextPv, self, 0);
    }
}
