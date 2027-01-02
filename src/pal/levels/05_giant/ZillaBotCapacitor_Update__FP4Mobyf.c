/* ZillaBotCapacitor_Update__FP4Mobyf -- 2024 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Spins the capacitor up, wobbling and shedding streaks once it is damaged. While it
 * is active, draws its energy spiral, a pulsing card and electric arcs.
 *
 * The retail code itself adds zero to the height of the card, and stores the height
 * of the arc origin before replacing it with 0.5.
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
    VEC4 x;                         /* 0x00 */
    VEC4 y;                         /* 0x10 */
    VEC4 z;                         /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct ApeInstance ApeInstance;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[5];
    ApeInstance *object;            /* 0x4C */
    char pad_50[4];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x14];
    float angle;                    /* 0x70 */
} Moby;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct CapacitorState {
    char pad_00[0xC];
    float spin;                     /* 0x0C */
    VEC3 cardDir;                   /* 0x10 */
    float cardAngle;                /* 0x1C */
    float cardTime;                 /* 0x20 */
    unsigned char damage;           /* 0x24 */
    unsigned char speed;            /* 0x25 */
} CapacitorState;

typedef struct STREAK_Config STREAK_Config;

typedef struct STREAK_ConeEmitter {
    VEC3 center;                    /* 0x00 */
    float radius0;                  /* 0x0C */
    float radius1;                  /* 0x10 */
    VEC3 axis;                      /* 0x14 */
    float minCosine;                /* 0x20 */
    const STREAK_Config *config;    /* 0x24 */
} STREAK_ConeEmitter;

typedef struct ElectricLineCylinderParams {
    VEC3 origin;                    /* 0x00 */
    VEC3 axis;                      /* 0x0C */
    VEC3 side;                      /* 0x18 */
    float length;                   /* 0x24 */
    float minStartRadius;           /* 0x28 */
    float maxStartRadius;           /* 0x2C */
    float minEndRadius;             /* 0x30 */
    float maxEndRadius;             /* 0x34 */
} ElectricLineCylinderParams;

typedef struct ElectricLineConfig ElectricLineConfig;
typedef struct EnergySpiralParticleEmitter EnergySpiralParticleEmitter;

typedef struct ParticleSystem {
    int id;                         /* 0x00 */
} ParticleSystem;

extern const VEC3 G_UpVector;
extern const VEC3 G_LeftVector;
extern unsigned int g_frameCount;
extern int D_L05_00203718;
extern int D_L05_0020371C;
extern ElectricLineCylinderParams D_L05_00203720;
extern ParticleSystem D_L05_00203784;
extern const EnergySpiralParticleEmitter D_L05_00239180;
extern const ElectricLineConfig D_L05_002391D0;
extern const float D_L05_00239208[];
extern const float D_L05_00239218[];
extern int D_L05_002AF63C;
extern const STREAK_Config g_zbc_streak_config;

extern float sqrtf(float x);
extern float cosf(float x);
extern float sinf(float x);
extern float acosf(float x);
extern float fmodf(float x, float y);
extern int QueryRendered__C11ApeInstance(const ApeInstance *self);
extern void EmitParticles__FiPC18STREAK_ConeEmitteriff(int system, const STREAK_ConeEmitter *emitter, int count, float age, float step);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *m, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *output, const MATRIX4 *input, const MATRIX3 *rotation);
extern void EnergySpiral_EmitParticles__FiPC27EnergySpiralParticleEmitterPC7MATRIX4i(int system, const EnergySpiralParticleEmitter *emitter, const MATRIX4 *matrix, int count);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void *DRAW_DrawRotatedCardWithNormal__FPC4VEC3T0UiffUif(const VEC3 *pos, const VEC3 *normal, unsigned int material, float width, float height, unsigned int color, float angle);
extern void ElectricLine_Emit__FiP26ElectricLineCylinderParamsPC18ElectricLineConfigiP4MobyP4VEC3(int system, ElectricLineCylinderParams *params, const ElectricLineConfig *config, int count, Moby *moby, VEC3 *offset);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    float x = b->x * scale;
    float y = b->y * scale;
    float z = b->z * scale;

    out->x = a->x + x;
    out->y = a->y + y;
    out->z = a->z + z;
}

static __inline__ void AddScaledXZ(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 9.5367431640625e-7f)) {
        float scale = 1.0f / sqrtf(square);
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ float WrapAngle(float angle)
{
    angle = fmodf(angle, 6.2831855f);
    if (angle < 0.0f) {
        angle += 6.2831855f;
    }
    return angle;
}

/* Turns a matrix around an axis. */
static __inline__ void Rotate(MATRIX4 *m, const VEC3 *axis, float angle)
{
    MATRIX3 rotation;

    VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, axis, angle);
    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(m, m, &rotation);
}

void ZillaBotCapacitor_Update__FP4Mobyf(Moby *self, float dt)
{
    CapacitorState *state = self->state;
    Moby *target = ((MobyLink *)self->params)->moby;

    state->spin += 1.0f / (3.0f * 25.0f);
    if (state->spin > 1.0f) {
        state->spin = 1.0f;
    }
    if (self->object != 0 && QueryRendered__C11ApeInstance(self->object)) {
        if (state->damage != 0) {
            float step = D_L05_00239218[state->damage];

            self->angle += step;
            self->angle = WrapAngle(self->angle);
            {
                VEC3 wobble;
                STREAK_ConeEmitter emitter;

                wobble.x = cosf(self->angle);
                wobble.y = 0.0f;
                wobble.z = sinf(self->angle);
                AddScaled((VEC3 *)&self->up, &G_UpVector, &wobble, D_L05_00239208[state->damage]);
                Normalize((VEC3 *)&self->up);
                Cross((VEC3 *)&self->right, (VEC3 *)&self->up, (VEC3 *)&self->forward);
                Normalize((VEC3 *)&self->right);
                Cross((VEC3 *)&self->forward, (VEC3 *)&self->right, (VEC3 *)&self->up);
                Copy(&emitter.center, &self->pos);
                emitter.radius0 = 0.01f;
                emitter.radius1 = 0.01f;
                Copy(&emitter.axis, &wobble);
                emitter.minCosine = 0.9f;
                emitter.config = &g_zbc_streak_config;
                EmitParticles__FiPC18STREAK_ConeEmitteriff(D_L05_00203784.id, &emitter, state->damage, 0.0f, 0.0f);
            }
        }
        Rotate((MATRIX4 *)self, (VEC3 *)&self->up, Lerp(0.0f, (state->speed + 1.0f) * 0.2f, state->spin));
        Normalize((VEC3 *)&self->right);
        Normalize((VEC3 *)&self->up);
        Normalize((VEC3 *)&self->forward);
    }
    if (self->mode == 1) {
        VEC3 pos;
        unsigned int color;
        unsigned int material;

        EnergySpiral_EmitParticles__FiPC27EnergySpiralParticleEmitterPC7MATRIX4i(D_L05_00203718, &D_L05_00239180, (MATRIX4 *)target, 1);
        state->cardTime += 4.0f / 25.0f;
        if (state->cardTime > 1.0f) {
            state->cardTime = 0.0f;
            Copy(&state->cardDir, (VEC3 *)&self->right);
            state->cardAngle = Dot((VEC3 *)&self->right, &G_LeftVector);
            state->cardAngle = acosf(state->cardAngle);
        }
        AddScaledXZ(&pos, &self->pos, &state->cardDir, 3.0f);
        pos.y = self->pos.y + 0.0f;
        color = MU_LerpColor__FUiUif(0xFFFFFFFF, 0x00FFFFFF, state->cardTime);
        material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            11, D_L05_002AF63C, 0, 1, 1, 1, 1, 3, 6, 0);
        DRAW_DrawRotatedCardWithNormal__FPC4VEC3T0UiffUif(&pos, &G_UpVector, material, 4.0f, 4.0f, color, state->cardAngle);
        if ((g_frameCount & 0xF) == 0) {
            Copy(&D_L05_00203720.origin, &self->pos);
            D_L05_00203720.origin.y = 0.5f;
            ElectricLine_Emit__FiP26ElectricLineCylinderParamsPC18ElectricLineConfigiP4MobyP4VEC3(D_L05_0020371C, &D_L05_00203720, &D_L05_002391D0, 5, self, 0);
            self->phase = 1;
        }
    }
}
