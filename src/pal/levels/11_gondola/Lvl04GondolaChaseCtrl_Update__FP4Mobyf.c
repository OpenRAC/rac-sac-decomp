/* Lvl04GondolaChaseCtrl_Update__FP4Mobyf -- 1984 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Drives the gondola chase step by step: the henchmen, the helicopter's
 * arrival and attacks, the chasing gondolas, the exit, and the fade that
 * moves the player to the end point. Also awards the chase's skill point.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 fwd;                       /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x45 - 0x40];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x54 - 0x47];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x64 - 0x5C];
    int flags;                      /* 0x64 */
    char pad_68[0x70 - 0x68];
    float timer;                    /* 0x70 */
} Moby;

typedef struct PLAYER {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x230 - 0x40];
    Moby *groundMoby;               /* 0x230 */
} PLAYER;

typedef struct EmitterParams {
    char pad_00[0x25];
    unsigned char enabled;          /* 0x25 */
} EmitterParams;

typedef struct GroupParams {
    Moby *members[1];               /* 0x00, as many as the group's mode says */
} GroupParams;

typedef struct ChaseParams {
    int unk_00;                     /* 0x00 */
    Moby *henchmen;                 /* 0x04 */
    Moby *helicopter;               /* 0x08 */
    Moby *targets;                  /* 0x0C */
    void *firstCurves[5];           /* 0x10 */
    Moby *platform;                 /* 0x24 */
    void *lastCurves[2];            /* 0x28 */
    Moby *chasers;                  /* 0x30 */
    Moby *exit;                     /* 0x34 */
    Moby *barrier;                  /* 0x38 */
    Moby *emitter_3C;               /* 0x3C */
    Moby *emitter_40;               /* 0x40 */
    int unk_44;                     /* 0x44 */
    Moby *platforms;                /* 0x48 */
    int unk_4C;                     /* 0x4C */
    Moby *emitter_50;               /* 0x50 */
    void *trigger;                  /* 0x54 */
    Moby *lookTarget;               /* 0x58 */
} ChaseParams;

typedef struct ChaseState {
    float time;                     /* 0x00 */
    int targetIndex;                /* 0x04 */
    unsigned char spawned;          /* 0x08 */
} ChaseState;

typedef struct ChaseProgress {
    unsigned int gondolaCount;      /* 0x00 */
    int unk_04;                     /* 0x04 */
    int stage;                      /* 0x08 */
} ChaseProgress;

typedef struct SkillPointTempData {
    char pad_00[8];
    unsigned char gondolas;         /* 0x08 */
    char pad_09[3];
    unsigned char progress;         /* 0x0C */
} SkillPointTempData;

extern PLAYER *g_pActivePlayer;
extern SkillPointTempData g_skillPointTempData;
extern ChaseProgress D_L11_002852E0;

extern void Lvl04GondolaChaseCtrl_SpeckEmitterUpdate__FP4Moby(Moby *self);
extern Moby *Lvl04GondolaChaseCtrl_CleanupAfterComplete__FP4Moby(Moby *self);
extern Moby *Lvl04ChaseGondola_Spawn__FP4MobyT0P5Curvef(Moby *self, Moby *helicopter, void *curve, float t);
extern void HellaCopter_Start__FP4Moby(Moby *self);
extern int HellaCopter_IsStopped__FP4Moby(Moby *self);
extern void HellaCopter_ForceShootNow__FP4MobyT0(Moby *self, Moby *target);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int GLOBALVARS_IsInHardcoreMode__Fv(void);
extern float CAMERA_GetFov__Fv(void);
extern void CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(const VEC3 *target, float weight, float fov, int snap);
extern void CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(VEC3 *d, int a, float f, int blend);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);
extern unsigned char CLANK_IsOnGround__FP6PLAYER(PLAYER *player);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const void *matrix);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char alpha, unsigned char layer, unsigned char frames, int force);
extern int FADEOVERLAY_IsAtFinalUpAlpha__Fv(void);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);

#define ENABLE_EMITTER(emitter, on) (((EmitterParams *)(emitter)->params)->enabled = (on))

/* Shows a help text of this chase until something else replaces it. */
#define SHOW_HELP(text, id)                                                \
    do {                                                                   \
        HUDHELP_showHelp__FPCciUibT3((text), (id), 0xFFFFFFFF, 1, 0);      \
    } while (0)

static __inline__ int IsGroupFinished(Moby *group)
{
    return group->mode >= 2;
}

static __inline__ void CopyVec3(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void CopyMatrix(MATRIX4 *dst, const MATRIX4 *src)
{
    dst->fwd.x = src->fwd.x;
    dst->fwd.y = src->fwd.y;
    dst->fwd.z = src->fwd.z;
    dst->fwd.w = src->fwd.w;
    dst->right.x = src->right.x;
    dst->right.y = src->right.y;
    dst->right.z = src->right.z;
    dst->right.w = src->right.w;
    dst->up.x = src->up.x;
    dst->up.y = src->up.y;
    dst->up.z = src->up.z;
    dst->up.w = src->up.w;
    dst->pos.x = src->pos.x;
    dst->pos.y = src->pos.y;
    dst->pos.z = src->pos.z;
    dst->pos.w = src->pos.w;
}

/* Puts the player on the end point, with the camera looking along it. */
static __inline__ void MovePlayerTo(Moby *point)
{
    MATRIX4 m;

    CopyMatrix(&m, &g_pActivePlayer->matrix);
    CopyVec3((VEC3 *)&m.pos, (VEC3 *)&point->matrix.pos);
    PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, &m);
    CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend((VEC3 *)&point->matrix.fwd, 10, 1.0f, 3);
}

void Lvl04GondolaChaseCtrl_Update__FP4Mobyf(Moby *self, float dt)
{
    ChaseParams *params = self->params;
    ChaseState *state = self->state;
    PLAYER *player;
    Moby *target;
    Moby *platform;
    Moby *endPoint;
    unsigned int i;
    unsigned int j;
    int targetCount;
    unsigned int count;

    Lvl04GondolaChaseCtrl_SpeckEmitterUpdate__FP4Moby(self);

    switch (self->mode) {
    case 0:
        SHOW_HELP("ht_rio_henchmen", -0x34);
        if (params->henchmen->flags & 6) {
            self->mode = 1;
            MOBY_DestroyMoby__FP4MobybN21(params->barrier, 1, 1, 1);
            D_L11_002852E0.stage = 1;
            if (!GLOBALVARS_IsInHardcoreMode__Fv()) {
                HUD_oneLiner__FPCcUi(0, 0x769);
            }
            SHOW_HELP("ht_rio_hellacopter_intro", -0x35);
            HellaCopter_Start__FP4Moby(params->helicopter);
            ENABLE_EMITTER(params->emitter_3C, 0);
            ENABLE_EMITTER(params->emitter_50, 0);
            ENABLE_EMITTER(params->emitter_40, 0);
            self->timer = 0.0f;
        }
        break;

    case 1:
        params->lookTarget->phase = 1;
        CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb((VEC3 *)&params->helicopter->matrix.pos, 1.0f, -CAMERA_GetFov__Fv(), 0);
        if (HellaCopter_IsStopped__FP4Moby(params->helicopter)) {
            self->timer += 1.0f;
            if (self->timer >= 30.0f) {
                self->timer = 0.0f;
                ENABLE_EMITTER(params->emitter_3C, 1);
                ENABLE_EMITTER(params->emitter_40, 1);
                HellaCopter_Start__FP4Moby(params->helicopter);
                self->mode = 2;
            }
        }
        break;

    case 2:
        params->lookTarget->phase = 1;
        self->timer += 1.0f;
        if (self->timer >= 90.0f) {
            self->timer = 0.0f;
            targetCount = params->targets->mode;
            target = ((GroupParams *)params->targets->params)->members[state->targetIndex];
            state->targetIndex++;
            if (state->targetIndex == targetCount) {
                self->mode = 3;
                params->platform->flags &= ~0x20;
                params->platform->flags &= ~0x10;
                SHOW_HELP("ht_rio_hellacopter_instruct", -0x36);
                HellaCopter_Start__FP4Moby(params->helicopter);
            }
            HellaCopter_ForceShootNow__FP4MobyT0(params->helicopter, target);
        }
        state->time += dt;
        if (!state->spawned && state->time > 1.5f) {
            for (i = 0; i < 5; i++) {
                Lvl04ChaseGondola_Spawn__FP4MobyT0P5Curvef(self, params->helicopter, params->firstCurves[i], 0.1f);
            }
            state->spawned = 1;
        }
        break;

    case 3:
        params->lookTarget->phase = 1;
        player = g_pActivePlayer;
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &player->matrix.pos)) {
            ENABLE_EMITTER(params->emitter_3C, 0);
            ENABLE_EMITTER(params->emitter_50, 1);
        }
        if (HellaCopter_IsStopped__FP4Moby(params->helicopter) && CLANK_IsOnGround__FP6PLAYER(player)
            && player->groundMoby == params->platform) {
            HellaCopter_Start__FP4Moby(params->helicopter);
            HellaCopter_ForceShootNow__FP4MobyT0(params->helicopter, params->platform);
            for (i = 0; i < 2; i++) {
                Lvl04ChaseGondola_Spawn__FP4MobyT0P5Curvef(self, params->helicopter, params->lastCurves[i], 0.1f);
            }
            count = params->platforms->mode;
            for (j = 0; j < count; j++) {
                platform = ((GroupParams *)params->platforms->params)->members[j];
                platform->flags &= ~0x20;
                platform->flags &= ~0x10;
            }
            self->mode = 4;
        }
        break;

    case 4:
        params->lookTarget->phase = 1;
        if (IsGroupFinished(params->chasers)) {
            D_L11_002852E0.stage = 2;
            if (!GLOBALVARS_IsInHardcoreMode__Fv()) {
                HUD_oneLiner__FPCcUi(0, 0x769);
            }
            SHOW_HELP("ht_rio_hellacopter_exit", -0x37);
            MOBY_DestroyMoby__FP4MobybN21(params->emitter_50, 1, 1, 1);
            self->timer = 0.0f;
            self->mode = 5;
        }
        break;

    case 5:
        self->timer += dt;
        if (self->timer < 5.0f) {
            params->lookTarget->phase = 1;
        }
        if (params->exit->flags & 6) {
            self->timer = 0.0f;
            self->mode = 6;
        }
        break;

    case 6:
        FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 0x20, 0x20, 2, 0);
        if (FADEOVERLAY_IsAtFinalUpAlpha__Fv()) {
            self->mode = 7;
            state->time = 0.0f;
            endPoint = Lvl04GondolaChaseCtrl_CleanupAfterComplete__FP4Moby(self);
            D_L11_002852E0.stage = 3;
            MovePlayerTo(endPoint);
        }
        break;

    case 7:
        state->time += dt;
        if (state->time > 1.5f) {
            self->mode = 8;
        }
        break;

    case 8:
        FADEOVERLAY_Refresh__FUiUcUcUcb(0, 0x20, 0x20, 2, 0);
        if (FADEOVERLAY_IsAtFinalUpAlpha__Fv()) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;

    case 9:
        MovePlayerTo(Lvl04GondolaChaseCtrl_CleanupAfterComplete__FP4Moby(self));
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }

    if (g_skillPointTempData.progress > 0 && g_skillPointTempData.progress < 0x40) {
        if (g_skillPointTempData.gondolas >= D_L11_002852E0.gondolaCount) {
            HUD_oneLiner__FPCcUi(0, 0x765);
            GLOBAL_SetFlagBit__FUiUcUc(0x1A, 0xFF, 6);
            g_skillPointTempData.progress = 0x40;
        }
    }
}
