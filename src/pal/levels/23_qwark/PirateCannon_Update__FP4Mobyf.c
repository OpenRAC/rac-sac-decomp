/* PirateCannon_Update__FP4Mobyf -- 1356 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs a pirate cannon: it blows up when its gunner is gone, idles or fires at
 * the player while a gunner mans it, and lets the player climb in and fire.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct ANIM_Mixer {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} ANIM_Mixer;

typedef struct Moby {
    VEC4 row[3];                    /* 0x00 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47;
    ANIM_Mixer *mixer;              /* 0x48 */
    char pad_4C[8];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct PirateCannonParams {
    void *trigger;                  /* 0x00 */
    Moby *gunner;                   /* 0x04 */
    Moby *playerTarget;             /* 0x08 */
    Moby *playerExit;               /* 0x0C */
} PirateCannonParams;

typedef struct PirateCannonState {
    char pad_00[0x70];
    unsigned int target;            /* 0x70 */
    char pad_74[0x18];
    VEC3 aim;                       /* 0x8C */
    char pad_98[8];
    unsigned char aimed;            /* 0xA0 */
    unsigned char prompted;         /* 0xA1 */
} PirateCannonState;

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    char pad_08[0x60];
    State cannon;                   /* 0x68 */
    char pad_74[0x68];
    State enterCannon;              /* 0xDC */
} StateMachine;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    unsigned int abilities;         /* 0x264 */
    char pad_268[0x154];
    int anim;                       /* 0x3BC */
    char pad_3C0[0x6F8];
    StateMachine states;            /* 0xAB8 */
} PLAYER;

/* The player in control. */
typedef struct ActivePlayer {
    PLAYER *player;                 /* 0x00 */
} ActivePlayer;

typedef struct FloatRange {
    float min;                      /* 0x00 */
    float max;                      /* 0x04 */
} FloatRange;

extern ActivePlayer g_pActivePlayer;
extern FloatRange D_L23_00244318;

extern void KudzuHelp_AlertCannonDestroyed__Fv(void);
extern void PirateCannonShot_Fire__FPC4VEC3T0P4Moby(const VEC3 *from, const VEC3 *to, Moby *owner);
extern void ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const MATRIX4 *matrix, unsigned int id);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id,
    const VEC3 *pos, float volume, float pitch, int flag, float f2, float f3, float f4);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int rand(void);
extern void PirateCannon_GetIdleTargetPos__FP4MobyP4VEC3(Moby *self, VEC3 *pos);
extern int ENEMYTARGET_CheckInsideTrigger__FUiPC7Trigger(unsigned int target, const void *trigger);
extern const VEC3 *GAMETARGET_GetTargetPos__Fv(void);
extern void GAMETARGET_GetTargetPos__FP4VEC3(VEC3 *pos);
extern char *GetStr__Fi(int id);
extern void HUD_PromptShow__FiPcN21i(int slot, char *text, char *text2, char *text3, int flags);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int context);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                                int flag1, int flag2, float start);
extern void PirateCannon_Fire__FP4Mobyb(Moby *self, int byPlayer);
extern void PirateCannon_GetGunnerMat__FP4MobyP7MATRIX4(Moby *self, MATRIX4 *matrix);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern void *CAMERA_GetSystemUpdate__F14CameraSystemID(int system);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMDRIVER_Reset__Fv(void);
extern void CAMDRIVER_EnableControl__Fb(int enable);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);

static __inline__ void CopyVec(VEC3 *a, const VEC3 *b)
{
    a->x = b->x;
    a->y = b->y;
    a->z = b->z;
}

static __inline__ float RandomFloat(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * ((float)rand() * 4.656612873077392578125e-10f);
}

static __inline__ float HorizontalDistSq(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;

    return x * x + z * z;
}

void PirateCannon_Update__FP4Mobyf(Moby *self, float dt)
{
    PirateCannonState *state = self->state;
    PirateCannonParams *params = self->params;

    state->prompted = 0;
    if (params->gunner != 0 && (params->gunner->flags & 9) != 1) {
        if (params->playerExit == 0) {
            VEC3 pos;

            KudzuHelp_AlertCannonDestroyed__Fv();
            CopyVec(&pos, &self->pos);
            pos.y += 0.1f;
            PirateCannonShot_Fire__FPC4VEC3T0P4Moby(&pos, (VEC3 *)&self->pos.y, self);
            ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui((MATRIX4 *)self, 0x2E2D3D32);
            SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0xC61AA31E, &self->pos, 1.0f,
                                                          1.0f, 1, 1.0f, 1.0f, 1.0f);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
        params->gunner = 0;
    }

    if (self->mode == 0) {
        if (params->gunner != 0) {
            self->flags &= ~0x400;
            self->timer -= 1.0f / 25.0f;
            if (self->timer <= 0.0f) {
                self->timer = RandomFloat(D_L23_00244318.min, D_L23_00244318.max);
                PirateCannon_GetIdleTargetPos__FP4MobyP4VEC3(self, &state->aim);
            }
            if (ENEMYTARGET_CheckInsideTrigger__FUiPC7Trigger(state->target, params->trigger)) {
                self->mode = 1;
                self->timer = 0.0f;
                return;
            }
            PirateCannon_GetGunnerMat__FP4MobyP7MATRIX4(self, (MATRIX4 *)params->gunner);
            MOBY_Moved__FP4Moby(self);
        } else {
            PLAYER *player = g_pActivePlayer.player;

            self->flags |= 0x400;
            if (params->playerTarget != 0
                && HorizontalDistSq(&self->pos, GAMETARGET_GetTargetPos__Fv()) <= 36.0f) {
                StateMachine *states = &player->states;

                if (states->current != &states->cannon) {
                    state->prompted = 1;
                    HUD_PromptShow__FiPcN21i(0, GetStr__Fi(0x7AD), 0, 0, 0);
                    if (CONTROLLER_GetButtonsPressed__FUi(2) & 0x10) {
                        CONTROLLER_SetActiveContext__FUi(0x200);
                        CopyVec(&state->aim, &params->playerTarget->pos);
                        SetActiveState__12StateMachineP5State(states, &states->enterCannon);
                        MOBY_BlendMobyAnim__FP4MobyUifbT3f(g_pActivePlayer.player->moby, 0, 0.125f, 0, 1, 0.0f);
                        g_pActivePlayer.player->anim = 0;
                        self->mode = 2;
                        self->phase = 0;
                    }
                }
            }
        }
    } else if (self->mode == 1) {
        self->flags &= ~0x400;
        if (params->gunner == 0
            || !ENEMYTARGET_CheckInsideTrigger__FUiPC7Trigger(state->target, params->trigger)) {
            self->mode = 0;
            self->timer = 0.0f;
            return;
        }
        GAMETARGET_GetTargetPos__FP4VEC3(&state->aim);
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 2.0f) {
            PirateCannon_Fire__FP4Mobyb(self, 0);
            self->timer = 0.0f;
        }
        PirateCannon_GetGunnerMat__FP4MobyP7MATRIX4(self, (MATRIX4 *)params->gunner);
        MOBY_Moved__FP4Moby(self);
    } else if (self->mode == 2) {
        MATRIX4 matrix;

        g_pActivePlayer.player->abilities |= 0x800000;
        if (CAMERA_GetSystemUpdate__F14CameraSystemID(0) == CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv) {
            CAMDRIVER_Reset__Fv();
            CAMDRIVER_EnableControl__Fb(0);
        }
        PirateCannon_GetGunnerMat__FP4MobyP7MATRIX4(self, &matrix);
        PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer.player, &matrix);
        if (self->phase == 0) {
            CopyVec(&state->aim, &params->playerTarget->pos);
            if (state->aimed) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(g_pActivePlayer.player->moby, 6, 0.125f, 0, 1, 0.0f);
                g_pActivePlayer.player->anim = 6;
                g_pActivePlayer.player->moby->mixer->speed = 1.0f;
                self->timer = 0.0f;
                self->phase = 1;
            }
        }
        if (self->phase == 1) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(g_pActivePlayer.player->moby) >= 0.33333334f) {
                self->phase = 2;
                self->timer = 0.0f;
                PirateCannon_Fire__FP4Mobyb(self, 1);
            }
        }
        if (self->phase == 2) {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 4.0f) {
                CONTROLLER_SetActiveContext__FUi(2);
                PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer.player, (MATRIX4 *)params->playerExit);
                SetActiveState__12StateMachineP5State(&g_pActivePlayer.player->states, 0);
                self->mode = 0;
                self->timer = 0.0f;
            }
        }
    }
}
