/* ShockRocket_UpdateFeetStatic__FP4Moby -- 600 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the static charge effects on both feet: fades their colours with the
 * charge, draws the flares at the foot bones and aims the feet's effect
 * matrices at their targets.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;   /* 0x00 */
    VEC4 up;      /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos;     /* 0x30 */
} MATRIX4;

typedef struct Flare {
    char pad_00[0x30];
} Flare;

typedef struct FlareConfig {
    char pad_00[8];
    char cluster[0x44];  /* 0x08 */
    unsigned int color0; /* 0x4C */
    char pad_50[0x3C];
    unsigned int color1; /* 0x8C */
} FlareConfig;

typedef struct FootEffect {
    char pad_00[8];
    MATRIX4 matrix; /* 0x08 */
    char pad_48[0x2C];
    unsigned int color; /* 0x74 */
} FootEffect;

struct Moby;

typedef struct Owner {
    char pad_00[0x260];
    struct Moby *moby; /* 0x260 */
} Owner;

typedef struct ShockRocketState {
    Owner *owner; /* 0x000 */
    char pad_04[0xC0];
    float charge;       /* 0x0C4 */
    FootEffect feet[2]; /* 0x0C8 */
    VEC3 targets[2];    /* 0x1B8 */
    Flare flares[2];    /* 0x1D0 */
    char effects[4];    /* 0x230 */
} ShockRocketState;

typedef struct Moby {
    char pad_00[0x58];
    ShockRocketState *state; /* 0x58 */
} Moby;

extern FlareConfig D_L03_003DAAA8;
extern unsigned int D_L03_003DABBC;
extern const unsigned int D_L03_002D8408[];

extern float sqrtf(float x);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);
extern void FLARE_Update__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(void *cluster, const void *config, int count);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out, unsigned int bone, int a, int b);
extern void AttentionGetter_FlareDraw__FPC21AttentionGetter_FlareP27AttentionGetter_FlareConfigfffPC4VEC3if(const Flare *flare, FlareConfig *config, float size, float alpha, float scale, const VEC3 *pos, int layer, float offset);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(void *self, Moby *moby);

static __inline__ void UpdateFlare(Flare *flare, const FlareConfig *config)
{
    FLARE_Update__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(flare, config->cluster, 2);
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 9.53674316e-07f)) {
        float length = sqrtf(lengthSq);
        float scale = 1.0f / length;

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void LookAt(MATRIX4 *m)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3((VEC3 *)&m->right, (VEC3 *)&m->up, (const VEC3 *)&m->forward);
}

void ShockRocket_UpdateFeetStatic__FP4Moby(Moby *self)
{
    ShockRocketState *state = self->state;
    Flare *flare = state->flares;
    unsigned int color;
    unsigned int i;

    D_L03_003DAAA8.color0 = COLOR_Lerp__FUiUif(0, 0x80FFFFFF, state->charge);
    D_L03_003DAAA8.color1 = COLOR_Lerp__FUiUif(0, 0xFFFFFFFF, state->charge);
    color = COLOR_Lerp__FUiUif(0, D_L03_003DABBC, state->charge);
    for (i = 0; i < 2; i++, flare++) {
        MATRIX4 *matrix;
        VEC3 *pos;
        VEC3 *forward;

        state->feet[i].color = color;
        UpdateFlare(flare, &D_L03_003DAAA8);
        matrix = &state->feet[i].matrix;
        pos = (VEC3 *)&matrix->pos;
        forward = (VEC3 *)&matrix->forward;
        MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(state->owner->moby, pos, D_L03_002D8408[i], 1, 0);
        Sub(forward, &state->targets[i], pos);
        AttentionGetter_FlareDraw__FPC21AttentionGetter_FlareP27AttentionGetter_FlareConfigfffPC4VEC3if(flare, &D_L03_003DAAA8, 0.25f, 1.0f, 1.0f, pos, 0, -0.25f);
        Normalize(forward);
        LookAt(matrix);
    }
    PostAnimCallback__21EffectCallbackManagerP4Moby(state->effects, self);
}
