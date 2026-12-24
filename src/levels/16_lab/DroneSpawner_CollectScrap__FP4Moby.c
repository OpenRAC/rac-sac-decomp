/* DroneSpawner_CollectScrap__FP4Moby -- 596 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts a piece of scrap that reached the spawner, with a sound and a wedge of
 * sparks from a fixed point of the spawner, along its forward axis.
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
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

struct SOUND_ASSET_HANDLE;
struct SPARK_WedgeConfig;

typedef struct SPARK_WedgeEmitter {
    VEC3 right;                     /* 0x00 */
    VEC3 up;                        /* 0x0C */
    VEC3 forward;                   /* 0x18 */
    VEC3 pos;                       /* 0x24 */
    int unk_30;                     /* 0x30 */
    int unk_34;                     /* 0x34 */
    float angleX;                   /* 0x38 */
    float angleY;                   /* 0x3C */
    float floorHeight;              /* 0x40 */
    float unk_44;                   /* 0x44 */
    const struct SPARK_WedgeConfig *config; /* 0x48 */
} SPARK_WedgeEmitter;

typedef struct DroneSpawnerState {
    char pad_00[0x1C];
    float unk_1C;                   /* 0x1C */
    char pad_20[4];
    int scrapCount;                 /* 0x24 */
} DroneSpawnerState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    DroneSpawnerState *state;       /* 0x58 */
} Moby;

extern const VEC3 G_UpVector;
extern const VEC3 D_L16_002B8D30;
extern const struct SPARK_WedgeConfig D_L16_002B8D90;
extern const struct SOUND_ASSET_HANDLE D_L16_003B96F0;
extern int D_L16_002762C0;

extern float sqrtf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const struct SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int a,
    float b, float c, float d);
extern void EmitParticles__FiPC18SPARK_WedgeEmitteriff(int system, const SPARK_WedgeEmitter *emitter,
                                                       int count, float time, float timeStep);

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367431640625e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Points an emitter along a direction, keeping it upright. */
static __inline__ void SetDirection(SPARK_WedgeEmitter *emitter, const VEC4 *forward,
                                    const VEC3 *up)
{
    emitter->forward.x = forward->x;
    emitter->forward.y = forward->y;
    emitter->forward.z = forward->z;
    Cross(&emitter->right, up, &emitter->forward);
    Normalize(&emitter->right);
    Cross(&emitter->up, &emitter->forward, &emitter->right);
}

void DroneSpawner_CollectScrap__FP4Moby(Moby *self)
{
    DroneSpawnerState *state = self->state;
    SPARK_WedgeEmitter emitter;

    state->unk_1C = 0.2f;
    state->scrapCount++;
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&emitter.pos, &self->matrix, &D_L16_002B8D30);
    SetDirection(&emitter, &self->matrix.forward, &G_UpVector);
    emitter.angleX = 0.34906587f;
    emitter.angleY = 0.69813174f;
    emitter.floorHeight = self->matrix.pos.y;
    emitter.config = &D_L16_002B8D90;
    emitter.unk_30 = 0;
    emitter.unk_34 = 0;
    emitter.unk_44 = 1.0f;
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
        &D_L16_003B96F0, &emitter.pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    EmitParticles__FiPC18SPARK_WedgeEmitteriff(D_L16_002762C0, &emitter, 50, 0.0f, 0.0f);
}
