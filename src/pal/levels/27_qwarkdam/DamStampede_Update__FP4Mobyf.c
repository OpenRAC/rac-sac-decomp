/* DamStampede_Update__FP4Mobyf -- 1320 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the cow stampede: the ground shakes and dust rises, then cows are
 * spawned along the edge until time runs out, and the object removes itself
 * once the last cow is gone. The player is kept out of the stampede's side.
 */

typedef struct { float x, y; } VEC2;
typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;

struct DUST_Config;

typedef struct DUST_RectangleEmitter {
    VEC3 axisX;                             /* 0x00 */
    float lengthX;                          /* 0x0C */
    VEC3 axisY;                             /* 0x10 */
    float lengthY;                          /* 0x1C */
    VEC3 up;                                /* 0x20 */
    VEC3 center;                            /* 0x2C */
    float unk_38;                           /* 0x38 */
    float unk_3C;                           /* 0x3C */
    const struct DUST_Config *config;       /* 0x40 */
} DUST_RectangleEmitter;

typedef struct Curve {
    int unk_00;
    VEC4 *points;                           /* 0x04 */
} Curve;

typedef struct StampedeParams {
    int unk_00;
    float duration;                         /* 0x04 */
    float spawnPeriod;                      /* 0x08 */
    int unk_0C;
    Curve *highCurve;                       /* 0x10 */
    Curve *lowCurve;                        /* 0x14 */
} StampedeParams;

typedef struct StampedeState {
    float spawnTimer;                       /* 0x00 */
    float curveTimer;                       /* 0x04 */
    unsigned int sound;                     /* 0x08 */
} StampedeState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0xD];
    StampedeParams *params;                 /* 0x54 */
    StampedeState *state;                   /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
} Moby;

typedef struct MobyType {
    char pad_00[0x4C];
    unsigned short numActive;               /* 0x4C */
} MobyType;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
} PLAYER;

extern const VEC3 G_LeftVector;
extern const VEC3 G_AtVector;
extern const VEC3 G_UpVector;
extern int D_L27_0020BB14;                  /* dust particle group */
extern const struct DUST_Config D_L27_00242B50;
extern unsigned char g_update_listener_override;
extern PLAYER *g_pActivePlayer;
extern unsigned int G_invalidSoundHandle;

extern void EmitParticles__FiPC21DUST_RectangleEmitteriff(int group,
    const DUST_RectangleEmitter *emitter, int count, float f0, float f1);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern unsigned int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id,
    const VEC3 *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int flag);
extern void CAMSHAKE_RandomImpulse__Fff(float f0, float f1);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
    int id, void *fn, void *arg);
extern void CAMDRIVER_Reset__Fv(void);
extern void CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(float f, int i, float g, int blend);
extern void CAMDRIVER_SetCollision__FbN20(int a, int b, int c);
extern void CAMDRIVER_EnableControl__Fb(int enable);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern int rand(void);
extern void DamCow_Spawn__FPC4VEC2P5Curve(const VEC2 *pos, Curve *curve);
extern MobyType *DamCow_GetType__Fv(void);
extern const VEC3 *GAMETARGET_GetTargetPos__Fv(void);
extern void GCP_EnableHealthRegen__Fb(int enable);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void PLAYER_SetPosition__FPC4VEC3(const VEC3 *position);

#define SET_VEC3(dst, vx, vy, vz) ((dst).x = (vx), (dst).y = (vy), (dst).z = (vz))
static __inline__ void CopyVec3(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ float Random(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return Random() * range + low;
}

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    if (*value < *low) {
        return low;
    }
    if (*high < *value) {
        return high;
    }
    return value;
}

void DamStampede_Update__FP4Mobyf(Moby *self, float dt)
{
    StampedeParams *params = self->params;
    StampedeState *state = self->state;
    DUST_RectangleEmitter emitter;

    CopyVec3(&emitter.axisX, &G_AtVector);
    emitter.lengthX = 25.7374992f;
    emitter.unk_38 = 0.3f;
    emitter.unk_3C = 1.0f;
    SET_VEC3(emitter.center, -33.0f, 6.0f, -5.73749924f);
    CopyVec3(&emitter.axisY, &G_LeftVector);
    emitter.config = &D_L27_00242B50;
    CopyVec3(&emitter.up, &G_UpVector);
    emitter.lengthY = 1.0f;
    EmitParticles__FiPC21DUST_RectangleEmitteriff(D_L27_0020BB14, &emitter, 10, 0.0f, 0.0f);

    if (self->mode == 0) {
        if (!SOUND_IsHandleValid__FUi(state->sound)) {
            state->sound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x99558E05,
                &emitter.center, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        }
        self->timer += 1.0f / (3.0f * 25.0f);
        if (self->timer > 1.0f) {
            self->timer = 1.0f;
        }
        CAMSHAKE_RandomImpulse__Fff(self->timer * 40.0f, self->timer * 20.0f);
        if (self->timer >= 1.0f) {
            g_update_listener_override = 0;
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
                0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
            CAMDRIVER_Reset__Fv();
            CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(0.0f, 1000, 1.0f, 3);
            CONTROLLER_SetActiveContext__FUi(2);
            self->mode = 1;
            self->timer = 0.0f;
            self->phase = 0;
        }
    } else if (self->mode == 1) {
        VEC2 pos;

        CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(0.0f, 1000, 1.0f, 3);
        CAMDRIVER_SetCollision__FbN20(0, 0, 0);
        CAMDRIVER_EnableControl__Fb(0);
        state->spawnTimer += 1.0f / 25.0f;
        if (state->spawnTimer >= params->spawnPeriod) {
            float targetZ;
            float low;
            float high;

            state->spawnTimer -= params->spawnPeriod;
            pos.y = RandomRange(-25.0f, 20.0f);
            pos.x = -34.75f;
            DamCow_Spawn__FPC4VEC2P5Curve(&pos, 0);
            targetZ = GAMETARGET_GetTargetPos__Fv()->z;
            pos.y = targetZ + RandomRange(-3.0f, 3.0f);
            low = -25.0f;
            high = 20.0f;
            pos.y = *Clamp(&pos.y, &low, &high);
            DamCow_Spawn__FPC4VEC2P5Curve(&pos, 0);
        }
        state->curveTimer += 1.0f / 25.0f;
        if (state->curveTimer >= 1.0f) {
            float z;

            state->curveTimer = 0.0f;
            z = GAMETARGET_GetTargetPos__Fv()->z;
            pos.x = -34.75f;
            if (z > 20.0f) {
                Curve *curve = params->highCurve;

                pos.y = curve->points->z;
                DamCow_Spawn__FPC4VEC2P5Curve(&pos, curve);
            } else if (z < -25.0f) {
                Curve *curve = params->lowCurve;

                pos.y = curve->points->z;
                DamCow_Spawn__FPC4VEC2P5Curve(&pos, curve);
            }
        }
        self->timer += 1.0f / 25.0f;
        if (self->timer >= params->duration) {
            self->mode = 2;
        }
    } else if (self->mode == 2) {
        if (DamCow_GetType__Fv()->numActive == 0) {
            if (SOUND_IsHandleValid__FUi(state->sound)) {
                SOUND_StopPositionalSound__FUib(state->sound, 0);
                state->sound = G_invalidSoundHandle;
            }
            GCP_EnableHealthRegen__Fb(1);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
    }

    {
        const VEC3 *playerPos = &g_pActivePlayer->pos;

        if (playerPos->x < -29.0f) {
            VEC3 pos;

            CopyVec3(&pos, playerPos);
            pos.x = -29.0f;
            PLAYER_SetPosition__FPC4VEC3(&pos);
        }
    }
}
