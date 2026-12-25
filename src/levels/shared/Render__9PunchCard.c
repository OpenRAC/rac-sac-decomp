/* Render__9PunchCard -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the card while its timer runs, on top of the scene.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct PunchCard {
    char pad_00[8];
    unsigned int materials[3];              /* 0x08 */
    VEC3 pos;                               /* 0x14 */
    int timer;                              /* 0x20 */
    float scale;                            /* 0x24 */
    float angle;                            /* 0x28 */
    int index;                              /* 0x2C */
} PunchCard;

typedef struct CardSize { float w, h; } CardSize;

/* The render state of a material: depth and culling modes, GS register images. */
typedef struct RenderState {
    unsigned long long flags;               /* 0x00 */
    union {
        unsigned long long mode;            /* 0x08 */
        struct {
            unsigned long long depthWrite : 1;
            unsigned long long depthTest : 16;
            unsigned long long cull : 47;
        } bits;
    } u;
    unsigned long long alpha;               /* 0x10 */
    unsigned long long pad_18;
    unsigned long long test;                /* 0x20 */
} RenderState;

typedef struct AglMaterial {
    char pad_00[0x58];
    RenderState state;                      /* 0x58 */
} AglMaterial;

typedef struct DrawObj {
    char pad_00[0xC];
    AglMaterial *material;                  /* 0x0C */
} DrawObj;

extern const CardSize D_L01_002AEBB8[];
extern DrawObj *DRAW_Draw2DRotatedCard__FPC4VEC3UiffUifi(const VEC3 *pos, unsigned int material, float w, float h, unsigned int color, float angle, int unused);

static __inline__ unsigned char IsDepthWritten(const RenderState *state)
{
    return state->u.mode & 1;
}

static __inline__ int GetDepthTest(const RenderState *state)
{
    return (int)(state->u.mode >> 1) & 0xFFFF;
}

static __inline__ void SetDepthTest(RenderState *state, int test)
{
    state->u.bits.depthTest = test;
    if (IsDepthWritten(state)) {
        state->test = 0x10000 | (unsigned long long)GetDepthTest(state) << 17;
    } else {
        state->test = 0x11001 | (unsigned long long)GetDepthTest(state) << 17;
    }
}

void Render__9PunchCard(PunchCard *self)
{
    if (self->timer > 0) {
        DrawObj *obj;

        self->timer--;
        obj = DRAW_Draw2DRotatedCard__FPC4VEC3UiffUifi(&self->pos, self->materials[self->index],
            self->scale * D_L01_002AEBB8[self->index].w, self->scale * D_L01_002AEBB8[self->index].h,
            0xFFFFFFFF, self->angle, 0xFFFF);
        if (obj != 0) {
            SetDepthTest(&obj->material->state, 1);
        }
    }
}
