/* OperaMine_Create__FPC4VEC3 -- 316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a mine slightly above the given position and starts its two ground
 * particle effects.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 { float m[4][4]; } MATRIX4;
typedef struct MobyType MobyType;
typedef struct ColorRamp ColorRamp;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x34];
    float timer;                /* 0x70 */
} Moby;

typedef struct DECAL_CircleVolume {
    float innerRadius;          /* 0x00 */
    float outerRadius;          /* 0x04 */
    float unk_08[2];            /* 0x08 */
} DECAL_CircleVolume;

typedef struct DECAL_CSUVRampEmitter {
    const ColorRamp *ramp;      /* 0x00 */
    const DECAL_CircleVolume *volume; /* 0x04 */
    const VEC3 *pos;            /* 0x08 */
    const VEC3 *at;             /* 0x0C */
    const VEC3 *left;           /* 0x10 */
    int unk_14;                 /* 0x14 */
    float unk_18;               /* 0x18 */
    float unk_1C;               /* 0x1C */
    float unk_20;               /* 0x20 */
    float unk_24;               /* 0x24 */
} DECAL_CSUVRampEmitter;

extern MobyType *D_L18_00214274;
extern int D_L18_00214278;
extern int D_L18_0021427C;
extern const ColorRamp D_L18_00214368;
extern const ColorRamp D_L18_00214418;
extern const MATRIX4 g_identityMatrix;
extern const VEC3 G_AtVector;
extern const VEC3 G_LeftVector;

extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const MobyType *type, unsigned int uid, const MATRIX4 *mtx, unsigned int flags, void *data);
extern void DECAL_VolumeRefresh__FP18DECAL_CircleVolume(DECAL_CircleVolume *volume);
extern void EmitParticles__FiPC21DECAL_CSUVRampEmitteriff(int id, const DECAL_CSUVRampEmitter *emitter, int count, float a, float b);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void InitVolume(DECAL_CircleVolume *volume, float innerRadius, float outerRadius)
{
    volume->innerRadius = innerRadius;
    volume->outerRadius = outerRadius;
    DECAL_VolumeRefresh__FP18DECAL_CircleVolume(volume);
}

void OperaMine_Create__FPC4VEC3(const VEC3 *pos)
{
    Moby *moby = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L18_00214274, 0, &g_identityMatrix, 0xFF, 0);

    if (moby != 0) {
        float start = 0.0f;
        DECAL_CircleVolume volume;
        DECAL_CSUVRampEmitter emitter;

        Copy(&moby->pos, pos);
        moby->pos.y += 0.1f;

        InitVolume(&volume, start, 0.1f);

        emitter.pos = &moby->pos;
        emitter.at = &G_AtVector;
        emitter.left = &G_LeftVector;
        emitter.unk_14 = 0;
        emitter.unk_1C = start;
        emitter.unk_18 = start;
        emitter.unk_24 = 32768.0f;
        emitter.unk_20 = 32768.0f;
        emitter.ramp = &D_L18_00214368;
        emitter.volume = &volume;
        EmitParticles__FiPC21DECAL_CSUVRampEmitteriff(D_L18_00214278, &emitter, 1, start, start);

        emitter.ramp = &D_L18_00214418;
        EmitParticles__FiPC21DECAL_CSUVRampEmitteriff(D_L18_0021427C, &emitter, 1, start, start);

        moby->timer = start;
    }
}
