/* GadgetBotScanner_DrawEffect__FPC18DRAW_RenderContextPv -- 1780 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the effect of the gadget bot scanner in the colour of the result: a glowing mesh in
 * front of the scanner and a fan of light from its lens. The far edge of the fan swings up and
 * down and its bright line sweeps from side to side; each movement eases between its two ends
 * and turns round when it reaches one. The mesh is scaled on its three axes.
 * Two factors are one and leave no instruction in the retail code: the third one of the mesh and
 * the distance of the fan; without them the registers behind them are others. The retail code
 * also sets the value of each movement to zero before it computes it, and tests the result of the
 * arrival check twice.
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

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct MATRIX43 {
    VEC3 row[4];                    /* 0x00 */
} MATRIX43;

typedef struct UV {
    float u;                        /* 0x00 */
    float v;                        /* 0x04 */
} UV;

typedef struct ScannerState {
    char pad_00[0x10];
    float sweepTime;                /* 0x10 */
    unsigned int sound;             /* 0x14 */
    unsigned char sweepBack;        /* 0x18 */
    unsigned char passed;           /* 0x19 */
} ScannerState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    unsigned char swingBack;        /* 0x46 */
    char pad_47[0x11];
    ScannerState *state;            /* 0x58 */
    char pad_5C[0x14];
    float swingTime;                /* 0x70 */
} Moby;

/* A matrix row seen as a vector of three. */
#define ROW(moby, index) ((VEC3 *)&(moby)->matrix.row[index])

typedef struct FanVert {
    unsigned int uv;                /* 0x00 */
    unsigned int color;             /* 0x04 */
    VEC3 pos;                       /* 0x08 */
}

FanVert;
typedef struct DRAW_VertexUVPosF DRAW_VertexUVPosF;
extern int D_L20_002B549C;
extern const DRAW_VertexUVPosF *D_L20_00206AEC;
extern const UV D_L20_0023C888;
extern const unsigned int D_L20_0023E168[];
extern const unsigned int D_L20_0023E170[];
extern float fabsf(float x);
extern void *memset(void *dst, int value, unsigned int size);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int prim);
extern unsigned int DRAW_SetMaterialBloom__FUi14DRAW_BloomMode(unsigned int material, int bloom);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *out, const MATRIX4 *in);

extern void DRAW_DrawVertices__FPC17DRAW_VertexUVPosFUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
    const DRAW_VertexUVPosF *verts, unsigned int count, const MATRIX43 *matrix, const UV *offset, const UV *scale,
    unsigned int color, unsigned int material, int cull);

extern FanVert *_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(int count, unsigned int material, const void *ext);

static __inline__ void VEC_AddScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void VEC_AddFlatScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->z += v->z * scale;
}

static __inline__ void VEC_XZScaleAdd(VEC3 *out, const VEC3 *a, const VEC3 *v, float scale)
{
    out->x = a->x + v->x * scale;
    out->z = a->z + v->z * scale;
}

static __inline__ void VEC_FlatScaleAdd(VEC3 *out, const VEC3 *a, const VEC3 *v, float scale)
{
    out->x = a->x + v->x * scale;
    out->y = a->y;
    out->z = a->z + v->z * scale;
}

static __inline__ void VEC_ScaleAdd(VEC3 *out, const VEC3 *a, const VEC3 *v, float scale)
{
    out->x = a->x + v->x * scale;
    out->y = a->y + v->y * scale;
    out->z = a->z + v->z * scale;
}

static __inline__ void VEC_Scale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Eased movement from -1 to 1. */
static __inline__ float Ease(float t)
{
    float t2;

    if (t <= 0.0001f)
        return -1.0f;
    if (t >= 0.999f)
        return 1.0f;
    t2 = t * t;
    return (1.0f - -1.0f) * (t2 * -2.0f * t + t2 * 3.0f) + -1.0f;
}

static __inline__ int IsClose(float a, float b)
{
    return fabsf(a - b) <= 0.00001f;
}

/* Moves the time one step towards its end and eases the value; true when it is there. */
static __inline__ unsigned char StepWave(float *value, float *time, unsigned char back, float step)
{
    float end;
    unsigned char done;

    if (back) {
        *time -= step;
        end = 0.0f;
        if (*time < end)
            *time = end;
    } else {
        *time += step;
        end = 1.0f;
        if (*time > end)
            *time = end;
    }
    *value = Ease(*time);
    done = IsClose(*time, end);
    if (done)
        return 1;
    return 0;
}

void GadgetBotScanner_DrawEffect__FPC18DRAW_RenderContextPv(const void *context, void *data)
{
    Moby *self = data;
    ScannerState *state = self->state;
    unsigned int material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        11, D_L20_002B549C, 0, 0, 1, 1, 1, 3, 3, 0);
    unsigned int color = D_L20_0023E168[state->passed];
    MATRIX43 matrix;
    UV offset;
    UV scale;
    UV *start;
    float swing;
    float sweep;
    FanVert *verts;

    VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&matrix, &self->matrix);
    VEC_AddScaled(&matrix.row[3], &matrix.row[2], 0.6f);
    matrix.row[3].y += 0.4f;
    VEC_Scale(&matrix.row[0], 0.85f);
    VEC_Scale(&matrix.row[1], 0.9f);
    VEC_Scale(&matrix.row[2], 1.0f);
    start = &offset;
    memset(start, 0, sizeof(*start));
    scale = D_L20_0023C888;
    DRAW_DrawVertices__FPC17DRAW_VertexUVPosFUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
        D_L20_00206AEC, 36, &matrix, start, &scale, color, material, 2);

    swing = 0.0f;
    if (StepWave(&swing, &self->swingTime, self->swingBack, 0.03f))
        self->swingBack = !self->swingBack;
    sweep = 0.0f;
    if (StepWave(&sweep, &state->sweepTime, state->sweepBack, 0.08f))
        state->sweepBack = !state->sweepBack;

    material = DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(material, 6);
    material = DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(material, 1);
    material = DRAW_SetMaterialBloom__FUi14DRAW_BloomMode(material, 0);
    verts = _DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(7, material, 0);
    if (verts != 0) {
        unsigned int tint;
        VEC3 lens;
        VEC3 left;
        VEC3 right;
        VEC3 line;
        VEC3 lineLeft;
        VEC3 lineRight;
        float height, side, width;

        VEC_ScaleAdd(&lens, ROW(self, 3), ROW(self, 1), 0.4f);
        tint = D_L20_0023E170[state->passed];
        do {
            FanVert *vert = &verts[0];

            vert->uv = 0x4000;
            vert->color = tint;
            vert->pos.x = lens.x;
            vert->pos.y = lens.y;
            vert->pos.z = lens.z;
        } while (0);

        height = swing * 0.9f * 0.5f;
        width = 0.425f;
        side = sweep * width;
        left.y = lens.y + height;
        VEC_XZScaleAdd(&left, &lens, ROW(self, 2), 1.0f);
        VEC_ScaleAdd(&line, &left, ROW(self, 0), side);
        VEC_FlatScaleAdd(&right, &left, ROW(self, 0), -width);
        VEC_AddFlatScaled(&left, ROW(self, 0), width);
        VEC_ScaleAdd(&lineLeft, &line, ROW(self, 0), 0.1f);
        VEC_Copy(&lineRight, &lineLeft);
        do {
            FanVert *vert = &verts[1];

            vert->uv = 0x80000000;
            vert->color = tint;
            vert->pos.x = left.x;
            vert->pos.y = left.y;
            vert->pos.z = left.z;
        } while (0);
        do {
            FanVert *vert = &verts[2];

            vert->uv = 0x40004000;
            vert->color = tint;
            vert->pos.x = lineLeft.x;
            vert->pos.y = lineLeft.y;
            vert->pos.z = lineLeft.z;
        } while (0);
        do {
            FanVert *vert = &verts[3];

            vert->uv = 0x40004000;
            vert->color = 0xFFFFFFFF;
            vert->pos.x = line.x;
            vert->pos.y = line.y;
            vert->pos.z = line.z;
        } while (0);
        do {
            FanVert *vert = &verts[4];

            vert->uv = 0x40004000;
            vert->color = 0xFFFFFFFF;
            vert->pos.x = line.x;
            vert->pos.y = line.y;
            vert->pos.z = line.z;
        } while (0);
        do {
            FanVert *vert = &verts[5];

            vert->uv = 0x40004000;
            vert->color = tint;
            vert->pos.x = lineRight.x;
            vert->pos.y = lineRight.y;
            vert->pos.z = lineRight.z;
        } while (0);
        do {
            FanVert *vert = &verts[6];

            vert->uv = 0x80008000;
            vert->color = tint;
            vert->pos.x = right.x;
            vert->pos.y = right.y;
            vert->pos.z = right.z;
        } while (0);
    }
}
