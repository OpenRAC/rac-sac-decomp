/* ArenaMaceGladiatorConcrete_Update__FP4Mobyf -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Flies a block of concrete along its parabola, trailing two ribbons and spinning, and
 * breaks it after two seconds.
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

typedef struct MU_ParabolaConfig {
    char pad_00[0x58];
} MU_ParabolaConfig;

typedef struct RIBBON_LinearGroup {
    char pad_00[0x1C];
} RIBBON_LinearGroup;

typedef struct ConcreteState {
    char pad_00[8];
    MU_ParabolaConfig path;         /* 0x08 */
    float time;                     /* 0x60 */
    char pad_64[4];
    RIBBON_LinearGroup ribbon1;     /* 0x68 */
    RIBBON_LinearGroup ribbon2;     /* 0x84 */
    VEC3 spinAxis;                  /* 0xA0 */
    float spinSpeed;                /* 0xAC */
} ConcreteState;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC3 up;                        /* 0x20 */
    float upW;                      /* 0x2C */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    ConcreteState *state;           /* 0x58 */
} Moby;

extern VEC3 *MU_Parabola__FP17MU_ParabolaConfigf(MU_ParabolaConfig *config, float time);
extern void ArenaMaceGladiatorConcrete_EmitRibbonJoint__FP18RIBBON_LinearGroupPC4VEC3T1(RIBBON_LinearGroup *ribbon, const VEC3 *pos, const VEC4 *side);
extern void VEC_rotateMatrix4AroundAxisNoTranslate__FP7MATRIX4ffff(MATRIX4 *matrix, float x, float y, float z, float angle);
extern void ArenaMaceGladiatorConcrete_Explode__FP4Moby(Moby *self);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void CopyVec3(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void RotateAround(Moby *self, const VEC3 *axis, float angle)
{
    VEC_rotateMatrix4AroundAxisNoTranslate__FP7MATRIX4ffff((MATRIX4 *)self, axis->x, axis->y, axis->z, angle);
}

void ArenaMaceGladiatorConcrete_Update__FP4Mobyf(Moby *self, float dt)
{
    ConcreteState *state = self->state;
    VEC3 joint;

    state->time += dt;
    CopyVec3(&self->pos, MU_Parabola__FP17MU_ParabolaConfigf(&state->path, state->time));
    AddScaled(&joint, &self->pos, &self->up, 0.0f);
    ArenaMaceGladiatorConcrete_EmitRibbonJoint__FP18RIBBON_LinearGroupPC4VEC3T1(&state->ribbon1, &joint, &self->right);
    ArenaMaceGladiatorConcrete_EmitRibbonJoint__FP18RIBBON_LinearGroupPC4VEC3T1(&state->ribbon2, &joint, &self->forward);
    RotateAround(self, &state->spinAxis, state->spinSpeed);
    if (state->time >= 2.0f) {
        ArenaMaceGladiatorConcrete_Explode__FP4Moby(self);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }
}
