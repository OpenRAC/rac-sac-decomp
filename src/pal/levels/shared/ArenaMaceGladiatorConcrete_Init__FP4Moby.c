/* ArenaMaceGladiatorConcrete_Init__FP4Moby -- 660 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets up a flying lump of concrete: two ribbon trails, a random choice of visible
 * chunks, a random spin axis and a random spin speed.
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

typedef struct RIBBON_LinearGroup {
    char data[0x1C];
} RIBBON_LinearGroup;

typedef struct RIBBON_LinearSettings RIBBON_LinearSettings;

typedef struct ConcreteState {
    int field_00;                   /* 0x00 */
    const void *vtbl;               /* 0x04 */
    char pad_08[0x58];
    int field_60;                   /* 0x60 */
    int field_64;                   /* 0x64 */
    RIBBON_LinearGroup trailA;      /* 0x68 */
    RIBBON_LinearGroup trailB;      /* 0x84 */
    VEC3 spinAxis;                  /* 0xA0 */
    float spinSpeed;                /* 0xAC */
} ConcreteState;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    ConcreteState *state;           /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags;       /* 0x74 */
} Moby;

extern const char _vt$17ProjectileContent[];
typedef struct RibbonSystem {
    int id;                         /* 0x00 */
} RibbonSystem;

extern RibbonSystem g_aMGConcrete_ribbonSys;
extern const RIBBON_LinearSettings D_L03_00294D30;

extern void RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(
    RIBBON_LinearGroup *group, int system, const RIBBON_LinearSettings *settings);
extern void ArenaMaceGladiatorConcrete_EmitRibbonJoint__FP18RIBBON_LinearGroupPC4VEC3T1(
    RIBBON_LinearGroup *group, const VEC3 *pos, const VEC3 *side);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int visible);
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ void Construct(ConcreteState *self)
{
    if (self != 0)
        self->vtbl = _vt$17ProjectileContent;
}

static __inline__ int RandomBelow(int limit)
{
    return rand() % limit;
}

/* Random unit vector, evenly spread over the sphere. */
static __inline__ void RandomDirection(VEC3 *out)
{
    float angle;
    float c;
    float s;
    float r;

    out->z = rand() * 9.31322575e-10f - 1.0f;
    angle = rand() * 2.92583624e-09f - 3.14159274f;
    c = cosf(angle);
    s = sqrtf(1.0f - c * c);
    if (angle < 0.0f)
        s = -s;
    r = sqrtf(1.0f - out->z * out->z);
    out->x = c * r;
    out->y = s * r;
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return rand() * 4.65661287e-10f * range + min;
}

int ArenaMaceGladiatorConcrete_Init__FP4Moby(Moby *self)
{
    ConcreteState *state = self->state;

    Construct(state);
    state->field_60 = 0;
    state->field_64 = 0;
    RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(
        &state->trailA, g_aMGConcrete_ribbonSys.id, &D_L03_00294D30);
    ArenaMaceGladiatorConcrete_EmitRibbonJoint__FP18RIBBON_LinearGroupPC4VEC3T1(
        &state->trailA, (VEC3 *)&self->pos, (VEC3 *)&self->right);
    RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(
        &state->trailB, g_aMGConcrete_ribbonSys.id, &D_L03_00294D30);
    ArenaMaceGladiatorConcrete_EmitRibbonJoint__FP18RIBBON_LinearGroupPC4VEC3T1(
        &state->trailB, (VEC3 *)&self->pos, (VEC3 *)&self->up);
    MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 0, 1);
    MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 1, RandomBelow(3) == 0);
    MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 2, RandomBelow(3) == 0);
    RandomDirection(&state->spinAxis);
    state->spinSpeed = RandomRange(0.0f, 3.1415927f * (1.0f / 25.0f));
    return 1;
}
