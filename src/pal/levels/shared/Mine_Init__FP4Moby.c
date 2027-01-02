/* Mine_Init__FP4Moby -- 1116 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Clears a new mine's state, gives each electric bolt a random delay, prepares the spark
 * rotations and material, and scales the mine to three times its size.
 */

typedef unsigned int u32;

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct DrawMaterial {
    unsigned int handle;            /* 0x00 */
} DrawMaterial;

typedef struct SparkRotation {
    VEC2 start;                     /* 0x00 */
    VEC2 step;                      /* 0x08 */
} SparkRotation;

typedef struct MineState {
    char pad_000[0x14];
    VEC3 field_14;                  /* 0x014 */
    VEC3 field_20;                  /* 0x020 */
    float field_2C;                 /* 0x02C */
    float field_30;                 /* 0x030 */
    float field_34;                 /* 0x034 */
    float field_38;                 /* 0x038 */
    char pad_03C[4];
    unsigned int level;             /* 0x040 */
    char pad_044[8];
    int field_4C[3];                /* 0x04C */
    void *bolts[8];                 /* 0x058 */
    VEC3 boltPositions[8];          /* 0x078 */
    int boltTimers[8];              /* 0x0D8 */
    char pad_0F8[8];
    SparkRotation rotations[4];     /* 0x100 */
    char pad_140[0x70];
    int field_1B0[4];               /* 0x1B0 */
    int field_1C0[4];               /* 0x1C0 */
} MineState;

typedef struct Moby {
    VEC4 left;                      /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC4 position;                  /* 0x30 */
    char pad_40[0x18];
    MineState *state;               /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    char pad_70[8];
    unsigned int field_78 : 16;     /* 0x78 */
    unsigned int field_7A : 4;
    unsigned int field_7B : 12;
} Moby;

extern int g_ParticleTextureHandles[];
extern DrawMaterial g_mSparkDrawMaterial;

extern void *memset(void *dst, int value, u32 size);
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern int Mine_GetRandomBolt__FP4MobyUi(Moby *self, unsigned int bolt);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);

static __inline__ const unsigned int *Min(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

static __inline__ unsigned int GetBoltCount(const MineState *state)
{
    unsigned int limit = 3;

    return *Min(&state->level, &limit) + 5;
}

static __inline__ void Clear(VEC3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static __inline__ void Scale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void SetAngle(float *x, float *y, float angle)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    *x = c;
    *y = s;
}

static __inline__ void InitRotation(SparkRotation *rotation, float angle)
{
    SetAngle(&rotation->step.x, &rotation->step.y, angle);
    rotation->start.x = 1.0f;
    rotation->start.y = 0.0f;
}

static __inline__ void SetTexture(DrawMaterial *material, int handle)
{
    material->handle = DRAW_SetMaterialTexHandle__FUii(material->handle, handle);
}

int Mine_Init__FP4Moby(Moby *self)
{
    MineState *state = self->state;
    unsigned int i;
    unsigned int j;

    self->field_7A = 2;
    self->flags |= 0x1800;
    state->field_30 = 0.0f;
    state->field_34 = 0.0f;
    state->field_2C = 0.0f;
    state->field_38 = 0.0f;
    Clear(&state->field_20);
    Clear(&state->field_14);
    memset(state->field_4C, 0, sizeof(state->field_4C));
    memset(state->bolts, 0, sizeof(state->bolts));

    for (i = 0; i < GetBoltCount(state); i++) {
        if (rand() * 4.65661287e-10f < 0.5f && Mine_GetRandomBolt__FP4MobyUi(self, i)) {
            state->boltTimers[i] = rand() % 15 + 10;
        } else {
            state->boltTimers[i] = -(rand() % 17);
        }
    }

    SetAngle(&state->rotations[0].start.x, &state->rotations[0].start.y, -3.14159274f);
    SetAngle(&state->rotations[0].step.x, &state->rotations[0].step.y, 2.0f * (1.0f / 25.0f));
    InitRotation(&state->rotations[1], 1.8f * (1.0f / 25.0f));
    InitRotation(&state->rotations[2], 3.2f * (1.0f / 25.0f));
    InitRotation(&state->rotations[3], 6.0f * (1.0f / 25.0f));

    self->color = 0xFF0000FF;
    SetTexture(&g_mSparkDrawMaterial, g_ParticleTextureHandles[199]);

    Scale((VEC3 *)&self->left, 3.0f);
    Scale((VEC3 *)&self->forward, 3.0f);
    Scale((VEC3 *)&self->up, 3.0f);
    for (j = 0; j < 4; j++) {
        state->field_1B0[j] = 0;
        state->field_1C0[j] = 0;
    }
    return 1;
}
