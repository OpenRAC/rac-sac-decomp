/* MoneyClipLure_PreDrawCallback__FP4Moby -- 1004 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the scrolling beam of the money clip lure and throws its confetti while
 * the lure is active, and emits a stack of flashes above it at intervals.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct UV2 {
    float u, v;
} UV2;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC4 pos;                               /* 0x30 */
    char pad_40[0x45 - 0x40];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x54 - 0x46];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    char pad_5C[0x70 - 0x5C];
    float timer;                            /* 0x70 */
} Moby;

typedef struct MoneyClipLureState {
    char pad_00[0x5C];
    float scroll;                           /* 0x5C */
    float confettiCount;                    /* 0x60 */
    float flashTimer;                       /* 0x64 */
    char pad_68[0xDC - 0x68];
    unsigned char active;                   /* 0xDC */
} MoneyClipLureState;

typedef struct Confetti_ConeEmitter {
    VEC3 pos;                               /* 0x00 */
    int unk_0C;                             /* 0x0C */
    int unk_10;                             /* 0x10 */
    VEC3 direction;                         /* 0x14 */
    float spread;                           /* 0x20 */
    const void *unk_24;                     /* 0x24 */
    const void *unk_28;                     /* 0x28 */
    int unk_2C;                             /* 0x2C */
} Confetti_ConeEmitter;

typedef struct FLASH_EmitterConfig {
    float field_00[18];
} FLASH_EmitterConfig;

typedef struct DRAW_VertexUVPos DRAW_VertexUVPos;

/* The handle of a registered particle emitter. */
typedef struct EmitterHandle {
    int id;
} EmitterHandle;

extern unsigned int D_L01_0026C5F8;
extern const DRAW_VertexUVPos *D_L01_0026C5FC;
extern EmitterHandle D_L01_0026C600;
extern const char D_L01_0026C608[];
extern const char D_L01_0026C618[];
extern int D_L01_0026C6C8;
extern const MATRIX43 D_L01_002AD3D8;
extern const FLASH_EmitterConfig D_L01_003B0800[3];
extern unsigned int D_L01_003B2514;
extern const VEC3 g_zeroVec3;

extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *out, const void *in);
extern float floorf(float x);
extern unsigned int fptoui(float x);
struct DrawObj;
extern struct DrawObj *DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(const DRAW_VertexUVPos *vertices, unsigned int count, const MATRIX43 *matrix, const UV2 *offset, const MATRIX43 *texture, unsigned int color, unsigned int material, int cull);
extern void EmitParticles__FiPC20Confetti_ConeEmitteriff(int handle, const Confetti_ConeEmitter *emitter, int count, float a, float b);
extern void FLASH_OrientedEmit__FiPC4VEC3N21PC19FLASH_EmitterConfig(int handle, const VEC3 *pos, const void *direction, const VEC3 *velocity, const FLASH_EmitterConfig *config);

static __inline__ void AddScaled(VEC3 *out, const VEC4 *a, const VEC4 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Copy(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Advance(VEC3 *out, const VEC4 *b, float s)
{
    out->x += b->x * s;
    out->y += b->y * s;
    out->z += b->z * s;
}

static __inline__ void ScaleBy(VEC3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

void MoneyClipLure_PreDrawCallback__FP4Moby(Moby *self)
{
    MoneyClipLureState *state = self->state;
    MATRIX43 matrix;
    UV2 offset;
    UV2 scroll;

    if (state->active) {
        VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&matrix, self);
        AddScaled(&matrix.row[3], &self->pos, &self->up, 0.9f);
        ScaleBy(&matrix.row[2], 0.65f);
        ScaleBy(&matrix.row[0], 0.3f);
        ScaleBy(&matrix.row[1], 0.3f);
        scroll = (UV2) { state->scroll };
        offset = scroll;
        DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(D_L01_0026C5FC, D_L01_0026C5F8, &matrix, &offset, &D_L01_002AD3D8, 0x6633DE11, D_L01_003B2514, 2);
        state->confettiCount += 0.3f;
        if (state->confettiCount >= 1.0f) {
            Confetti_ConeEmitter emitter;
            unsigned int count;

            AddScaled(&emitter.pos, &self->pos, &self->up, 0.2f);
            Copy(&emitter.direction, &self->up);
            emitter.spread = 0.95f;
            emitter.unk_24 = D_L01_0026C618;
            emitter.unk_28 = D_L01_0026C608;
            emitter.unk_2C = 3;
            emitter.unk_0C = 0;
            emitter.unk_10 = 0;
            count = fptoui(floorf(state->confettiCount));
            state->confettiCount -= (float)count;
            EmitParticles__FiPC20Confetti_ConeEmitteriff(D_L01_0026C600.id, &emitter, count, 0.0f, 0.0f);
        }
    }
    state->flashTimer -= 1.0f / 25.0f;
    if (state->flashTimer <= 0.0f) {
        VEC3 pos;
        unsigned int i;

        state->flashTimer = 0.4f;
        AddScaled(&pos, &self->pos, &self->up, 0.24f);
        for (i = 0; i < 3; i++) {
            Advance(&pos, &self->up, 0.15f * (1.0f / 3.0f));
            FLASH_OrientedEmit__FiPC4VEC3N21PC19FLASH_EmitterConfig(D_L01_0026C6C8, &pos, &self->up, &g_zeroVec3, &D_L01_003B0800[i]);
        }
    }
}
