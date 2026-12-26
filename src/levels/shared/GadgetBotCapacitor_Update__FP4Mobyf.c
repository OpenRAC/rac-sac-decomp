/* GadgetBotCapacitor_Update__FP4Mobyf -- 1184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the effect and the sound of the capacitor on the first update, spins it
 * at a quarter of its size, lets electric lines and sparks out every sixteenth
 * frame and updates its targets.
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

typedef struct MATRIX3 {
    VEC3 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    struct CapacitorState *state;   /* 0x58 */
    char pad_5C[0x1F];
    unsigned char unk_7B;           /* 0x7B */
} Moby;

typedef struct CapacitorState {
    char pad_00[8];
    Moby *effect;                   /* 0x08 */
    char pad_0C[0x64];
    int sound;                      /* 0x70 */
} CapacitorState;

typedef struct ElectricLineCylinderParams {
    VEC3 pos;                       /* 0x00 */
} ElectricLineCylinderParams;

typedef struct SPARK_WedgeEmitter {
    VEC3 forward;                   /* 0x00 */
    VEC3 left;                      /* 0x0C */
    VEC3 up;                        /* 0x18 */
    VEC3 pos;                       /* 0x24 */
    float unk_30;                   /* 0x30 */
    float unk_34;                   /* 0x34 */
    float angle_38;                 /* 0x38 */
    float angle_3C;                 /* 0x3C */
    float floorHeight;              /* 0x40 */
    float unk_44;                   /* 0x44 */
    const void *config;             /* 0x48 */
} SPARK_WedgeEmitter;

struct ElectricLineConfig;

typedef struct FrameCounter {
    unsigned int value;             /* 0x00 */
} FrameCounter;

extern FrameCounter g_frameCount;
extern int D_L04_00289C08;
extern int D_L04_00289C0C;
extern ElectricLineCylinderParams D_L04_00289C10;
extern const struct ElectricLineConfig D_L04_002CCE40;
extern const char D_L04_002CCE68[];

extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id,
                                               const MATRIX4 *matrix, int form);
extern void GenericTieForm_DisableCollision__FP4Moby(Moby *moby);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id,
                                                        const void *pos, float f0, float f1,
                                                        int flag, float f2, float f3, float f4);
extern void VEC_ConstructRotYMat3__FP7MATRIX3f(MATRIX3 *matrix, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *in,
                                                                  const MATRIX3 *rotation);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void ElectricLine_Emit__FiP26ElectricLineCylinderParamsPC18ElectricLineConfigiP4MobyP4VEC3(
    int particles, ElectricLineCylinderParams *params, const struct ElectricLineConfig *config,
    int count, Moby *owner, VEC3 *ends);
extern void EmitParticles__FiPC18SPARK_WedgeEmitteriff(int particles, const SPARK_WedgeEmitter *emitter,
                                                      int count, float a, float b);
extern void GadgetBotCapacitor_UpdateTargets__FP4Moby(Moby *self);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Makes the axes of a matrix square again around its forward axis. */
static __inline__ void Orthonormalize(MATRIX4 *m)
{
    Normalize(&m->forward);
    Cross(&m->right, &m->up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void ScaleVec(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

void GadgetBotCapacitor_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    CapacitorState *state = self->state;
    MATRIX3 rotation;

    if (state->effect == 0) {
        state->effect = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x69657FF4, 0x96BAB826, &self->matrix, 0);
        state->effect->unk_7B = self->unk_7B;
        self->matrix.pos.y += 0.75f;
        GenericTieForm_DisableCollision__FP4Moby(state->effect);
        state->sound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(
            0x6DBE0EA3, 0x871D89D4, &self->matrix.pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    }

    VEC_ConstructRotYMat3__FP7MATRIX3f(&rotation, 0.1f);
    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&self->matrix, &self->matrix, &rotation);
    Orthonormalize(&self->matrix);
    ScaleVec(&self->matrix.right, 0.25f);
    ScaleVec(&self->matrix.up, 0.25f);
    ScaleVec(&self->matrix.forward, 0.25f);

    if ((g_frameCount.value & 0xF) == 0) {
        VEC3 ends[3];
        SPARK_WedgeEmitter emitter;
        unsigned int i;

        Copy(&D_L04_00289C10.pos, (const VEC3 *)&self->matrix.pos);
        D_L04_00289C10.pos.y = state->effect->matrix.pos.y;
        ElectricLine_Emit__FiP26ElectricLineCylinderParamsPC18ElectricLineConfigiP4MobyP4VEC3(
            D_L04_00289C08, &D_L04_00289C10, &D_L04_002CCE40, 3, self, ends);

        emitter.config = D_L04_002CCE68;
        Copy(&emitter.forward, (const VEC3 *)&self->matrix.up);
        VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&emitter.up, &emitter.left, &emitter.forward);
        emitter.angle_38 = 0.52359879f;
        emitter.angle_3C = 0.52359879f;
        emitter.unk_30 = 0.05f;
        emitter.unk_34 = 0.1f;
        emitter.unk_44 = 1.0f;
        emitter.floorHeight = state->effect->matrix.pos.y;
        for (i = 0; i < 3; i++) {
            Copy(&emitter.pos, &ends[i]);
            EmitParticles__FiPC18SPARK_WedgeEmitteriff(D_L04_00289C0C, &emitter, 10, 0.0f, 0.0f);
        }
    }
    GadgetBotCapacitor_UpdateTargets__FP4Moby(self);
}
