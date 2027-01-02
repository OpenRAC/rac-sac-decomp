/* ZillaBot_UpdateTransition__FP4Moby -- 2164 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the change between two buildings: the giant robot rises and walks up to the
 * player, carries him to the start of a path, then both drop along the path until they
 * land on the next building and the fight goes on.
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

typedef struct SpringParams SpringParams;
typedef struct SparkConfig SparkConfig;
typedef struct BlendToCameraContext BlendToCameraContext;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int value;             /* 0x00 */
} SOUND_ASSET_HANDLE;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x46 - 0x3C];
    unsigned char phase;            /* 0x46 */
    char pad_47[0x54 - 0x47];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x70 - 0x5C];
    float timer;                    /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x260 - 0x3C];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x3B4 - 0x264];
    Moby *weapon;                   /* 0x3B4 */
} PLAYER;

typedef struct GlobalVars {
    char pad_00[0x42];
    short field_42;                 /* 0x42 */
} GlobalVars;

typedef struct DropPath {
    char pad_00[4];
    VEC4 *points;                   /* 0x04 */
} DropPath;

typedef struct ZillaBotParams {
    char pad_00[0xC];
    DropPath *dropPath;             /* 0x0C */
} ZillaBotParams;

typedef struct ZillaBotState {
    char pad_000[0x11C];
    float turnSpeed;                /* 0x11C */
    float heading;                  /* 0x120 */
    char pad_124[0x134 - 0x124];
    VEC3 playerOffset;              /* 0x134 */
    char pad_140[0x148 - 0x140];
    float dropLength;               /* 0x148 */
    unsigned int flags;             /* 0x14C */
    char pad_150[0x190 - 0x150];
    int dropSound;                  /* 0x190 */
    char pad_194[0x19C - 0x194];
    unsigned char location;         /* 0x19C */
    char pad_19D;
    unsigned char field_19E;        /* 0x19E */
} ZillaBotState;

typedef struct SPARK_SphereSectionEmitter {
    VEC3 pos;                       /* 0x00 */
    float radius;                   /* 0x0C */
    float field_10;                 /* 0x10 */
    float minHeight;                /* 0x14 */
    float maxHeight;                /* 0x18 */
    float field_1C;                 /* 0x1C */
    const SparkConfig *config;      /* 0x20 */
} SPARK_SphereSectionEmitter;

extern PLAYER *g_pActivePlayer;
extern GlobalVars *pGV;
extern unsigned int g_frameCount;
extern int G_invalidSoundHandle;
extern int D_L05_00203558;                      /* spark particle system */
extern unsigned char D_L05_00203560;
extern unsigned char D_L05_0020362C;
extern float D_L05_00238E38[];                  /* height of each building */
extern SpringParams D_L05_00238E40;
extern SparkConfig D_L05_00238F40;
extern BlendToCameraContext D_L05_00336BF8;
extern float D_L05_00336C68;
extern SOUND_ASSET_HANDLE D_L05_00336C98;
extern MATRIX4 D_L05_00337510;
extern MATRIX4 D_L05_00337550;

extern float sqrtf(float x);
extern void HUD_ForceHideAllMainGameHuds__FUi(unsigned int reason);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned anim, float blend, int a, int b, float start);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound,
    float volume, float pitch, int a, float distance, unsigned char b, int c);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
    int system, void (*update)(void), void *data, const MATRIX4 *matrix, float rate, BlendToCameraContext *context);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(MATRIX4 *m, float *speed, float *target,
    unsigned flags, const SpringParams *spring);
extern void EmitParticles__FiPC26SPARK_SphereSectionEmitteriff(int system, const SPARK_SphereSectionEmitter *emitter,
    int count, float first, float step);
extern void PLAYER_SetPosition__FPC4VEC3(const VEC3 *position);
extern int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(float amount, int type, int strength,
    const VEC4 *pos, const VEC4 *dir, Moby *attacker, int force);
extern void GCP_StartCodeControlled__FP6PLAYER(PLAYER *player);
extern void GCP_EndCodeControlled__FP6PLAYER(PLAYER *player);
extern void GCP_HideWeapon__FP6PLAYER(PLAYER *player);
extern void GiantQwarkBlaster_FireNormal__FP4Moby(Moby *blaster);
extern void ZillaBot_UpdateOverShoulderCam__FP4Moby(Moby *self);
extern void ZillaBot_DamageBuildingsNearPoint__FPC4VEC4(const VEC4 *point);
extern void func_L05_0D1C00(Moby *self, int mode);

static __inline__ float Lerp(float from, float to, float t)
{
    return t * (to - from) + from;
}

static __inline__ float SmoothStep(float from, const float *to, float t)
{
    float tt;

    if (t <= 0.0001f)
        return from;
    if (t >= 0.999f)
        return *to;
    tt = t * t;
    return (*to - from) * (-2.0f * tt * t + 3.0f * tt) + from;
}

static __inline__ void AdvanceTimer(float *timer, float step)
{
    *timer += step;
    if (*timer > 1.0f)
        *timer = 1.0f;
}

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void VEC_Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void VEC_Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void VEC_Scale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void VEC_AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void VEC_AddScaledXZ(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->z = a->z + b->z * scale;
}

/* Normalizes the vector and returns the length it had. */
static __inline__ float VEC_Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;

    if (square < 9.5367431640625e-07f)
        return 0.0f;
    length = sqrtf(square);
    VEC_Scale(v, 1.0f / length);
    return length;
}

static __inline__ float VEC_Distance(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return sqrtf(x * x + y * y + z * z);
}

static __inline__ float VEC_DistanceSquaredXZ(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;

    return x * x + z * z;
}

void ZillaBot_UpdateTransition__FP4Moby(Moby *self)
{
    PLAYER *player = g_pActivePlayer;
    ZillaBotParams *params = self->params;
    ZillaBotState *state = self->state;
    VEC3 delta;

    HUD_ForceHideAllMainGameHuds__FUi(5);
    if (self->phase == 0) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            ZillaBot_UpdateOverShoulderCam__FP4Moby(self);
            CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
                0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, &D_L05_00337550, &D_L05_00337510,
                -1.0f / 25.0f / 1.5f, &D_L05_00336BF8);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 7, 0.125f, 0, 1, 0.0f);
            self->timer = 0.0f;
            self->phase = 1;
        }
    } else if (self->phase == 1) {
        float step;

        ZillaBot_DamageBuildingsNearPoint__FPC4VEC4((VEC4 *)&self->pos);
        AdvanceTimer(&self->timer, 1.0f / (3.0f * 25.0f));
        self->pos.y = SmoothStep(D_L05_00238E38[state->location] + 7.5f, &D_L05_00336C68, self->timer);
        step = Lerp(0.0f, 40.0f * (1.0f / 25.0f), self->timer);
        VEC_AddScaledXZ(&self->pos, &self->pos, (VEC3 *)&self->forward, step);
        GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams((MATRIX4 *)self, &state->turnSpeed, &state->heading,
            0, &D_L05_00238E40);
        if ((g_frameCount & 7) == 0 && player->weapon != 0)
            GiantQwarkBlaster_FireNormal__FP4Moby(player->weapon);
        if (VEC_DistanceSquaredXZ(&player->pos, &self->pos) <= 144.0f) {
            GCP_StartCodeControlled__FP6PLAYER(player);
            GCP_HideWeapon__FP6PLAYER(player);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0x1D, 0.125f, 0, 1, 0.0f);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0, 0.125f, 0, 1, 0.0f);
            self->phase = 2;
            VEC_Sub(&state->playerOffset, &self->pos, &player->pos);
        }
    } else if (self->phase == 2) {
        DropPath *path;
        VEC3 target;
        float distance;
        float step;
        int arrived;

        ZillaBot_UpdateOverShoulderCam__FP4Moby(self);
        path = params->dropPath;
        VEC_Copy(&target, (VEC3 *)&path->points[0]);
        target.y += -2.0f;
        VEC_Sub(&delta, &target, &player->moby->pos);
        distance = VEC_Normalize(&delta);
        step = 40.0f * (1.0f / 25.0f);
        arrived = 0;
        if (distance < step) {
            step = distance;
            arrived = 1;
        }
        {
            VEC4 position = { 0.0f, 0.0f, 0.0f, 1.0f };

            VEC_AddScaled((VEC3 *)&position, &player->moby->pos, &delta, step);
            PLAYER_SetPosition__FPC4VEC3((VEC3 *)&position);
        }
        VEC_Add(&self->pos, &player->moby->pos, &state->playerOffset);
        if (arrived) {
            state->dropSound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L05_00336C98, 1.0f, 1.0f,
                1, 1.0f, 0, 0);
            self->phase = 3;
            state->dropLength = VEC_Distance((VEC3 *)&path->points[0], (VEC3 *)&path->points[1]);
            state->location++;
        }
    } else if (self->phase == 3) {
        DropPath *path;
        VEC3 *position;

        ZillaBot_UpdateOverShoulderCam__FP4Moby(self);
        path = params->dropPath;
        VEC_Sub(&delta, (VEC3 *)&path->points[1], (VEC3 *)&path->points[0]);
        VEC_Scale(&delta, 1.0f / state->dropLength);
        position = &player->moby->pos;
        VEC_AddScaled(position, position, &delta, 40.0f * (1.0f / 25.0f));
        PLAYER_SetPosition__FPC4VEC3(position);
        if (position->y >= path->points[1].y) {
            SPARK_SphereSectionEmitter sparks;

            sparks.config = &D_L05_00238F40;
            VEC_Copy(&sparks.pos, position);
            sparks.pos.y += -2.0f;
            sparks.radius = 0.0f;
            sparks.minHeight = -0.1f;
            sparks.maxHeight = 0.1f;
            sparks.field_10 = 0.0f;
            sparks.field_1C = 0.0f;
            EmitParticles__FiPC26SPARK_SphereSectionEmitteriff(D_L05_00203558, &sparks, 5, 0.0f, 0.0f);
        }
        if (position->y <= D_L05_00238E38[state->location]) {
            if (SOUND_IsHandleValid__FUi(state->dropSound)) {
                SOUND_StopPositionalSound__FUib(state->dropSound, 0);
                state->dropSound = G_invalidSoundHandle;
            }
            position->y = D_L05_00238E38[state->location];
            CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
                0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0, &D_L05_00337550, -1.0f / 25.0f,
                &D_L05_00336BF8);
            GCP_EndCodeControlled__FP6PLAYER(player);
            CONTROLLER_SetActiveContext__FUi(2);
            PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(0.0f, 2, 3, (VEC4 *)&self->pos,
                &self->forward, self, 0);
            state->field_19E = 1;
            state->flags &= ~8;
            func_L05_0D1C00(self, 7);
            D_L05_00203560 = 1;
            if (D_L05_0020362C) {
                D_L05_0020362C = 0;
                pGV->field_42 = 1;
            }
        }
        VEC_Add(&self->pos, &player->moby->pos, &state->playerOffset);
    }
}
