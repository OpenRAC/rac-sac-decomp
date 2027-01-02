/* Mine_UpdateMeleeEffects__FP4Moby -- 780 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates a mine's electric arcs and bolts, and draws its pulsing glow sphere
 * turned towards the camera.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct MATRIX4 {
    float row[4][4];
} MATRIX4;

typedef struct Oscillator {
    float x, y;       /* 0x00 */
    float cosine, sine; /* 0x08 */
} Oscillator;

typedef struct Electric_Data Electric_Data;

typedef struct MineState {
    struct Moby *launcher; /* 0x00 */
    char pad_04[0x34];
    float glowPhase;    /* 0x38 */
    char pad_3C[0x10];
    Electric_Data *electric[3]; /* 0x4C */
    char pad_58[0xD8];
    Oscillator pulse;   /* 0x130 */
} MineState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
    char pad_3C[0x1C];
    MineState *state; /* 0x58 */
} Moby;

extern const MATRIX43 g_identityMatrix43;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern float sqrtf(float x);
extern void Electric_Update__FP13Electric_Data(Electric_Data *electric);
extern void Mine_RenderRandomBolts__FP4Moby(Moby *self);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void MineLauncher_RenderFresnelSphere__FP4MobyPC8MATRIX43f(struct Moby *self, const MATRIX43 *m, float phase);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Scale(VEC3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ unsigned char Normalize(VEC3 *v)
{
    float lengthSquared = LengthSquared(v);
    float length;

    if (lengthSquared < 9.53674316e-07f)
        return 0;
    length = sqrtf(lengthSquared);
    Scale(v, 1.0f / length);
    return 1;
}

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ VEC3 *Row(MATRIX43 *m, int i)
{
    return &m->row[i];
}

static __inline__ void LookAlong(MATRIX43 *m, const VEC3 *forward)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(Row(m, 0), Row(m, 1), forward);
    Copy(Row(m, 2), forward);
}

static __inline__ void ScaleMatrix(MATRIX43 *m, float s)
{
    Scale(Row(m, 0), s);
    Scale(Row(m, 1), s);
    Scale(Row(m, 2), s);
}

static __inline__ void Advance(Oscillator *o)
{
    float x = o->cosine * o->x - o->sine * o->y;
    float y = o->cosine * o->y + o->sine * o->x;

    o->x = x;
    o->y = y;
}

void Mine_UpdateMeleeEffects__FP4Moby(Moby *self)
{
    MineState *state = self->state;
    MATRIX43 m;
    VEC3 forward;
    unsigned int i;

    for (i = 0; i < 3; i++) {
        if (state->electric[i] != 0)
            Electric_Update__FP13Electric_Data(state->electric[i]);
    }
    Mine_RenderRandomBolts__FP4Moby(self);

    m = g_identityMatrix43;
    Copy(&m.row[3], &self->pos);
    Subtract(&forward, (const VEC3 *)GetCameraMatrix()->row[3], &self->pos);
    Normalize(&forward);
    LookAlong(&m, &forward);
    ScaleMatrix(&m, state->pulse.y * 0.1f + 0.5f);
    MineLauncher_RenderFresnelSphere__FP4MobyPC8MATRIX43f(state->launcher, &m, state->glowPhase);

    state->glowPhase += 1.0f / 25.0f;
    if (state->glowPhase >= 1.0f)
        state->glowPhase -= 1.0f;
    Advance(&state->pulse);
}
