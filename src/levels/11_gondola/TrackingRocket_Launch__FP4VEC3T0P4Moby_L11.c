/* TrackingRocket_Launch__FP4VEC3T0P4Moby -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a tracking rocket at a position, pointing along a direction, and
 * sends it after a target. Returns the rocket, or 0 if none could be created.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;       /* 0x00 */
    unsigned int word_04;       /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct TrackingRocketParams {
    float damage;               /* 0x00 */
    float unk_04;               /* 0x04 */
    float duration;             /* 0x08 */
} TrackingRocketParams;

typedef struct Reticle {
    char pad_00[0x28];
} Reticle;

typedef struct TrackingRocketState {
    const TrackingRocketParams *params; /* 0x00 */
    struct Moby *target;        /* 0x04 */
    VEC3 targetOffset;          /* 0x08 */
    VEC3 unk_14;                /* 0x14 */
    int unk_20;                 /* 0x20 */
    int unk_24;                 /* 0x24 */
    Reticle reticle;            /* 0x28 */
    unsigned int flySound;      /* 0x50 */
} TrackingRocketState;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x18];
    TrackingRocketState *state; /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
} Moby;

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int b, float distance, unsigned char c, int d);
extern const TrackingRocketParams D_L11_002C7800;
extern const char D_L11_002C7840[];
extern SOUND_ASSET_HANDLE D_L11_003CAFA0[3];
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, int n);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void Lvl04ChaseGondola_GetRandOffsetOnGondola__FP4MobyP4VEC3(Moby *moby, VEC3 *offset);
extern void Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(Reticle *reticle, int type, unsigned int a, unsigned int b, const void *params);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void ZeroVec3(VEC3 *v)
{
    v->z = v->y = v->x = 0.0f;
}

Moby *TrackingRocket_Launch__FP4VEC3T0P4Moby(VEC3 *position, VEC3 *direction, Moby *target)
{
    Moby *moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x44F53412, 0x44F53412, 0, 0);
    TrackingRocketState *state;

    if (!moby)
        return 0;
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3((VEC3 *)&moby->matrix.row[0], (VEC3 *)&moby->matrix.row[1], direction);
    CopyVec3((VEC3 *)&moby->matrix.row[2], direction);
    moby->matrix.row[0].w = 0.0f;
    moby->matrix.row[1].w = 0.0f;
    moby->matrix.row[2].w = 0.0f;
    moby->matrix.row[3].w = 1.0f;
    CopyVec3((VEC3 *)&moby->matrix.row[3], position);
    state = moby->state;
    state->params = &D_L11_002C7800;
    moby->timer = state->params->duration;
    ZeroVec3(&state->unk_14);
    state->target = target;
    state->unk_20 = 0;
    state->unk_24 = 0;
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L11_003CAFA0[1], 1.0f, 1.0f, 1, 1.0f, 0, 0);
    state->flySound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L11_003CAFA0[0], 1.0f, 1.0f, 1, 1.0f, 0, 0);
    Lvl04ChaseGondola_GetRandOffsetOnGondola__FP4MobyP4VEC3(state->target, &state->targetOffset);
    Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(&state->reticle, 7, 0x3D, 0x3E, D_L11_002C7840);
    return moby;
}
