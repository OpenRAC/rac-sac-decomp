/* Arena4CameraBottom_PreDrawCallback__FP4Moby -- 444 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the scrolling cone of light under the camera, tilted thirty degrees
 * down from the way the camera faces.
 */

typedef unsigned int u32;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct UV {
    float u;
    float v;
} UV;

typedef struct CameraBottomState {
    char pad_00[0x8];
    struct Moby *top;               /* 0x08 */
    struct Flashlight *light;       /* 0x0C */
    VEC3 lightPos;                  /* 0x10 */
    char pad_1C[0x4];
    unsigned char lit;              /* 0x20 */
    char pad_21[0x7];
    float scroll;                   /* 0x28 */
} CameraBottomState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    CameraBottomState *state;       /* 0x58 */
} Moby;

struct DRAW_VertexUVPos;

extern unsigned int D_L21_0028D12C;
extern struct DRAW_VertexUVPos *D_L21_0028D130;
extern unsigned int D_L21_003D2860;
extern UV D_L21_002CC158;

extern void *memset(void *dst, int value, u32 size);
extern void DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(const struct DRAW_VertexUVPos *verts, unsigned int count, const MATRIX43 *m, const UV *offset, const UV *scale, unsigned int color, unsigned int material, int cull);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void PitchDown(MATRIX43 *m, const VEC3 *forward)
{
    m->row[1].x = forward->x * 0.5f;
    m->row[1].y = 0.8660254f;
    m->row[1].z = forward->z * 0.5f;
    m->row[2].x = forward->x * 0.8660254f;
    m->row[2].z = forward->z * 0.8660254f;
    m->row[2].y = -0.5f;
}

static __inline__ void SetScroll(UV *out, const CameraBottomState *state)
{
    UV uv = { state->scroll };

    *out = uv;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void Arena4CameraBottom_PreDrawCallback__FP4Moby(Moby *self)
{
    CameraBottomState *state = self->state;
    MATRIX43 m;

    Copy(&m.row[0], (const VEC3 *)&self->matrix.row[0]);
    PitchDown(&m, (const VEC3 *)&self->matrix.row[2]);
    AddScaled(&m.row[3], &state->lightPos, &m.row[2], 0.05f);
    Scale(&m.row[0], &m.row[0], 0.3f);
    Scale(&m.row[1], &m.row[1], 0.3f);
    Scale(&m.row[2], &m.row[2], 0.5f);
    Add(&m.row[3], &m.row[3], &m.row[2]);
    {
        unsigned int count;
        UV offset;

        SetScroll(&offset, state);
        count = D_L21_0028D12C;
        DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(D_L21_0028D130, count, &m, &offset, &D_L21_002CC158, 0x40CCCCCC, D_L21_003D2860, 2);
    }
}
