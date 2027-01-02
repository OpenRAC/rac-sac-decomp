/* SmokeBomb_Update__FP4Mobyf -- 1384 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Flies the smoke bomb until it hits something, drawing it as a card turned
 * along its path, waits for its delay, then pours out smoke that hurts.
 * Before drawing, the retail code also stores the position of the bomb's tip,
 * which is never read; the stores are kept. As in the retail code, the camera
 * pointer is null, and still read, while the camera has not been updated.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct SmokeBombState {
    float smokeTime;                /* 0x00 */
    VEC3 direction;                 /* 0x04 */
    int delay;                      /* 0x10 */
} SmokeBombState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    SmokeBombState *state;          /* 0x58 */
    char pad_5C[0x14];
    float life;                     /* 0x70 */
} Moby;

typedef struct CollSurfaceInfo {
    char pad_00[0x20];
} CollSurfaceInfo;

typedef struct GENPAR_ConeVolume {
    float axes[4][3];               /* 0x00 */
    float opening;                  /* 0x30 */
    float minDistance;              /* 0x34 */
    float maxDistance;              /* 0x38 */
    float minTurn;                  /* 0x3C */
    float maxTurn;                  /* 0x40 */
    float distanceStep;             /* 0x44 */
    float openingStep;              /* 0x48 */
    float turnStep;                 /* 0x4C */
} GENPAR_ConeVolume;

typedef struct GENPAR_ClankSmokeGrenadeConfig GENPAR_ClankSmokeGrenadeConfig;

typedef struct SmokeEmitter {
    const GENPAR_ClankSmokeGrenadeConfig *config;   /* 0x00 */
    const GENPAR_ConeVolume *volume;                /* 0x04 */
    const VEC3 *velocity;                           /* 0x08 */
} SmokeEmitter;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const VEC3 g_zeroVec3;
extern unsigned int D_L01_003B2898;
extern const GENPAR_ClankSmokeGrenadeConfig D_L01_0026C9E8;
extern int D_L01_0026C9DC;

extern float sqrtf(float x);
extern float floorf(float x);
extern float atan2f(float y, float x);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(
    const void *context, const VEC3 *pos, unsigned int material, float width, float height,
    unsigned int color, float angle, int index, float u0, float v0, float u1, float v1);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *distance,
    CollSurfaceInfo *info, const VEC3 *origin, const VEC3 *direction, float length, int flags, int a, int b,
    unsigned int c);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(void *out, const void *in);
extern void GENPAR_ClankSmokeGrenadeEmit__FiPC30GENPAR_ClankSmokeGrenadeConfigPC17GENPAR_ConeVolumePC4VEC3iff(
    int system, const GENPAR_ClankSmokeGrenadeConfig *config, const GENPAR_ConeVolume *volume,
    const VEC3 *velocity, int wanted, float start, float step);
extern void SmokeBomb_Explode__FP4Moby(Moby *self);
extern void SmokeBomb_Damage__FP4Moby(Moby *self);

#define TWO_PI 6.28318548f
#define RANDOM_SCALE 4.65661287e-10f

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, const VEC3 *dir, float scale)
{
    out->x = v->x + dir->x * scale;
    out->y = v->y + dir->y * scale;
    out->z = v->z + dir->z * scale;
}

/* Angle of a direction on the screen. */
static __inline__ float GetScreenAngle(float dx, float dy, float dz, const MATRIX4 *camera)
{
    float rightX = camera->m[0][0];
    float rightY = camera->m[0][1];
    float rightZ = camera->m[0][2];
    float upX = camera->m[1][0];
    float upY = camera->m[1][1];
    float upZ = camera->m[1][2];
    float lengthSq = dx * dx + dy * dy + dz * dz;
    float x;
    float y;

    if (lengthSq < 1.00000011e-06f) {
        x = 1.0f;
        y = 0.0f;
    } else {
        float scale = -1.0f / sqrtf(lengthSq);
        x = scale * (dx * rightX + dy * rightY + dz * rightZ);
        y = scale * (dx * upX + dy * upY + dz * upZ);
    }
    return atan2f(y, x);
}

static __inline__ float WrapAngle(float angle)
{
    float half = angle >= 0.0f ? 3.14159274f : -3.14159274f;
    float turns;

    angle += half;
    turns = angle / TWO_PI;
    turns = (float)(int)turns * TWO_PI;
    angle -= turns;
    return angle - half;
}

/* Emits the whole particles due this frame and keeps the fraction. */
static __inline__ void EmitAtRate(int system, const SmokeEmitter *emitter, float *time, float rate)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float start = *time;
    float total = start + rate;
    float count = floorf(total);

    if (count > 0.0f) {
        GENPAR_ClankSmokeGrenadeEmit__FiPC30GENPAR_ClankSmokeGrenadeConfigPC17GENPAR_ConeVolumePC4VEC3iff(
            system, emitter->config, emitter->volume, emitter->velocity, (int)count, (1.0f - start) * step, step);
        *time = total - count;
    } else {
        *time = total;
    }
}

void SmokeBomb_Update__FP4Mobyf(Moby *self, float dt)
{
    SmokeBombState *state = self->state;

    switch (self->mode) {
    case 0: {
        CollSurfaceInfo surface;
        VEC3 tip;
        VEC3 center;
        float distance;
        float angle;

        AddScaled(&tip, &self->pos, &state->direction, 10.0f * (1.0f / 25.0f));
        AddScaled(&center, &self->pos, &state->direction, 5.0f * (1.0f / 25.0f));
        angle = WrapAngle(GetScreenAngle(state->direction.x, state->direction.y, state->direction.z,
                                         g_cam_HasBeenUpdated ? &g_cam_worldMat : 0));
        DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(
            0, &center, D_L01_003B2898, 10.0f * (1.0f / 25.0f), 0.02f, 0x80A0A0A0, angle, 0, 0.0f, 1.0f, 0.0f, 1.0f);
        if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
                &distance, &surface, &self->pos, &state->direction, 10.0f * (1.0f / 25.0f), 0x68, 0, 0, 0)) {
            AddScaled(&self->pos, &self->pos, &state->direction, distance);
            if (state->delay != 0) {
                self->mode = 1;
            } else {
                SmokeBomb_Explode__FP4Moby(self);
            }
        } else {
            AddScaled(&self->pos, &self->pos, &state->direction, 10.0f * (1.0f / 25.0f));
            self->life -= 1.0f;
            if (self->life <= 0.0f) {
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            }
        }
        break;
    }
    case 1:
        state->delay--;
        if (state->delay <= 0) {
            SmokeBomb_Explode__FP4Moby(self);
        }
        break;
    case 2: {
        SmokeEmitter emitter;
        GENPAR_ConeVolume volume;

        VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&volume, self);
        volume.opening = 1.04719758f;
        volume.minDistance = 0.0f;
        volume.maxDistance = 0.0f;
        volume.minTurn = -3.14159274f;
        volume.maxTurn = 3.14159274f;
        volume.distanceStep = (volume.maxDistance - volume.minDistance) * RANDOM_SCALE;
        volume.openingStep = volume.opening * RANDOM_SCALE;
        volume.turnStep = (volume.maxTurn - volume.minTurn) * RANDOM_SCALE;
        emitter.velocity = &g_zeroVec3;
        emitter.config = &D_L01_0026C9E8;
        emitter.volume = &volume;
        EmitAtRate(D_L01_0026C9DC, &emitter, &state->smokeTime, 240.0f * (1.0f / 25.0f));
        SmokeBomb_Damage__FP4Moby(self);
        self->life -= 1.0f;
        if (self->life <= 0.0f) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;
    }
    }
}
