/* BeeMineGlove_Update__FP4Mobyf -- 628 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the timers of the glove, draws the aiming reticle while the player aims
 * and starts a throw, or plays the empty sound when there is no ammo.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];                  /* 0x00 */
} MATRIX4;

typedef struct RATCHET {
    char pad_00[0x94];
    int buttons;                    /* 0x94 */
} RATCHET;

typedef struct PlayerFlags {
    int flags;                      /* 0x00 */
    int unk_04[3];                  /* 0x04 */
} PlayerFlags;

typedef struct Reticle {
    char pad_00[0x28];
} Reticle;

typedef struct GloveState {
    RATCHET *owner;                 /* 0x00 */
    VEC3 target;                    /* 0x04 */
    int animation;                  /* 0x10 */
    float delay;                    /* 0x14 */
    float throwTime;                /* 0x18 */
    Reticle reticle;                /* 0x1C */
    char pad_44;
    unsigned char hasTarget;        /* 0x45 */
} GloveState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    GloveState *state;              /* 0x58 */
} Moby;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short unk_42;          /* 0x42 */
} GlobalVars;

typedef struct GlobalVarsRef {
    GlobalVars *vars;               /* 0x00 */
} GlobalVarsRef;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int unk_00;            /* 0x00 */
    unsigned int unk_04;            /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct GloveConfig GloveConfig;

extern GloveConfig D_L03_003D8868[];
extern SOUND_ASSET_HANDLE D_L03_003D8890[];
extern GlobalVarsRef pGV;
extern unsigned char *GADGET_GetData__FUi(unsigned int gadget);
extern PlayerFlags PLAYER_GetFlags__FP6PLAYER(RATCHET *player);
extern void RATCHET_SetWeaponHandVisibility__FP7RATCHETb(RATCHET *player, int enable);
extern int RATCHET_GetState__FP7RATCHET(RATCHET *player);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern int WEAPON_GetCurrWeapAmmo__FPC6PLAYER(const RATCHET *player);
extern const MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(RATCHET *player);
extern int FIRSTPERSON_IsActive__FP6PLAYER(RATCHET *player);
extern unsigned char Glove_DrawReticle__FP4MobyPC7MATRIX4bP4VEC3P7ReticlePC11GloveConfigUi(
    Moby *moby, const MATRIX4 *aim, int firstPerson, VEC3 *target, Reticle *reticle,
    const GloveConfig *config, unsigned int flags);
extern void BeeMineGlove_StartThrow__FP4MobyPC4VEC3(Moby *moby, const VEC3 *target);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int loop, float range,
    unsigned char priority, int flag);

typedef struct Bool {
    unsigned char value;            /* 0x00 */
} Bool;

static __inline__ int IsOtherState(int state, int other)
{
    return state != other;
}

/* The throw may be cut short near its end while the player aims, except in two states. */
static __inline__ Bool CanAimAgain(const PlayerFlags *flags, int playerState,
                                            const GloveState *state)
{
    Bool result;

    result.value = (flags->flags & 0x20) && IsOtherState(playerState, 28) &&
                   IsOtherState(playerState, 1) && state->throwTime <= 42.0f * (1.0f / 50.0f) - 36.0f * (1.0f / 50.0f);
    return result;
}

void BeeMineGlove_Update__FP4Mobyf(Moby *self, float dt)
{
    GloveState *state = self->state;
    RATCHET *owner = state->owner;
    PlayerFlags flags;

    GADGET_GetData__FUi(4);
    flags = PLAYER_GetFlags__FP6PLAYER(owner);
    RATCHET_SetWeaponHandVisibility__FP7RATCHETb(owner, 0);
    if (state->throwTime != 0.0f) {
        int playerState;

        state->throwTime -= dt;
        playerState = RATCHET_GetState__FP7RATCHET(owner);
        if (state->throwTime <= 0.0f || CanAimAgain(&flags, playerState, state).value) {
            state->throwTime = 0.0f;
            self->phase = 1;
        }
    }
    state->delay -= dt;
    if (state->delay < 0.0f)
        state->delay = 0.0f;
    if (state->animation == 3) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1))
            self->mode = 0;
    }
    if (state->delay == 0.0f && (flags.flags & 0x20)) {
        if (WEAPON_GetCurrWeapAmmo__FPC6PLAYER(owner)) {
            VEC3 *target = &state->target;
            const MATRIX4 *aim = PLAYER_GetAimMatrix__FP6PLAYER(owner);

            state->hasTarget = Glove_DrawReticle__FP4MobyPC7MATRIX4bP4VEC3P7ReticlePC11GloveConfigUi(
                self, aim, FIRSTPERSON_IsActive__FP6PLAYER(owner), target, &state->reticle,
                D_L03_003D8868, 0);
            if (state->hasTarget && (self->mode == 0 || self->mode == 5)) {
                if ((owner->buttons & 0x40) || (pGV.vars->unk_42 && (owner->buttons & 0x200)))
                    BeeMineGlove_StartThrow__FP4MobyPC4VEC3(self, target);
            }
        } else if (owner->buttons & 0x40) {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, D_L03_003D8890, 1.0f, 1.0f, 1,
                                                                  1.0f, 0, 0);
            state->delay = 360.0f * (1.0f / 50.0f);
        }
    }
}
