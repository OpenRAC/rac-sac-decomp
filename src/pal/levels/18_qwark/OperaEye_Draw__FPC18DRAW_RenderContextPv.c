/* OperaEye_Draw__FPC18DRAW_RenderContextPv -- 1592 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws an eye of the opera as a card turned towards the camera, and over it the two
 * lids, turned open or shut by the timer.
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

typedef struct MATRIX43 {
    VEC3 row[3];                    /* 0x00 */
    VEC3 pos;                       /* 0x24 */
} MATRIX43;


typedef struct MATRIX3 {
    VEC3 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct UV {
    float u;                        /* 0x00 */
    float v;                        /* 0x04 */
} UV;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x28];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct DRAW_RenderContext {
    char pad_00[0x70];
    VEC3 eye;                       /* 0x70 */
} DRAW_RenderContext;

typedef struct DrawObj {
    char pad_00[0x24];
} DrawObj;

typedef struct DrawObjManager {
    char pad_00[8];
    DrawObj obj3D[0x109];           /* 0x0008 */
    char pad_254C[0xA4D0];
    short n3D;                      /* 0xCA1C */
} DrawObjManager;

/* The singleton holder: one pointer to the live manager. */
typedef struct DrawObjManagerRef {
    DrawObjManager *instance;       /* 0x00 */
} DrawObjManagerRef;

struct DRAW_VertexUVPos;

#define PI 3.14159274f
#define EYE_TEXTURE 78
#define LID_TEXTURE 79

extern const VEC3 G_UpVector;
extern int g_ParticleTextureHandles[];
extern const UV D_L18_0024AD40;
extern const struct DRAW_VertexUVPos *D_L18_00214238;
extern const struct DRAW_VertexUVPos *D_L18_0021423C;
extern unsigned int D_L18_00214240;
extern unsigned int D_L18_00214244;
extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;
extern float sqrtf(float x);
extern float floorf(float x);
extern void *memset(void *dst, int value, unsigned int size);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int DRAW_SetMaterialLayer__FUi10DRAW_Layer(unsigned int material, int layer);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern DrawObj *DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
    const struct DRAW_VertexUVPos *vertices, unsigned int count, const MATRIX43 *matrix, const UV *offset,
    const UV *scale, unsigned int color, unsigned int material, int cull);
extern void SetMaterial__7DrawObjUi11AgxCullMode(DrawObj *obj, unsigned int material, int cull);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *matrix, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix3__FP8MATRIX43PC8MATRIX43PC7MATRIX3(MATRIX43 *out, const MATRIX43 *a, const MATRIX3 *b);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyXZ(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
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

static __inline__ void ScaleVector(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void ScaleRows(MATRIX43 *m, float scale)
{
    ScaleVector(&m->row[0], scale);
    ScaleVector(&m->row[1], scale);
    ScaleVector(&m->row[2], scale);
}

/* Brings an angle into the range of one turn around zero. */
static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * (1.0f / (2.0f * PI)) + 0.5f) * (2.0f * PI);
}

static __inline__ DrawObj *GetLast3D(DrawObjManager *mgr)
{
    return mgr->n3D > 0 ? &mgr->obj3D[mgr->n3D - 1] : &mgr->obj3D[0];
}

/* Draws a card without culling, on its own material. */
#define DRAW_CARD(vertices, count, matrix, offset, scale, material) \
    { \
        if (DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode( \
                vertices, count, matrix, offset, scale, 0xFFFFFFFF, material, 2)) \
            SetMaterial__7DrawObjUi11AgxCullMode(GetLast3D(_14DrawObjManager$s_singletonInstance.instance), material, \
                                                 2); \
    }

void OperaEye_Draw__FPC18DRAW_RenderContextPv(const DRAW_RenderContext *context, void *object)
{
    Moby *self = object;

    if (self->flags & 1) {
        MATRIX43 matrix;
        UV offset;
        UV scale;
        MATRIX3 rotation;
        MATRIX43 lid;
        unsigned int material;
        float angle;

        Subtract(&matrix.row[2], &context->eye, &self->pos);
        Normalize(&matrix.row[2]);
        Cross(&matrix.row[0], &G_UpVector, &matrix.row[2]);
        Normalize(&matrix.row[0]);
        Cross(&matrix.row[1], &matrix.row[2], &matrix.row[0]);
        CopyXZ(&matrix.pos, &self->pos);
        matrix.pos.y = self->pos.y + 1.0f;
        memset(&offset, 0, sizeof(offset));
        scale = D_L18_0024AD40;
        material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            11, g_ParticleTextureHandles[EYE_TEXTURE], 1, 0, 1, 0, 0, 1, 2, 0);
        DRAW_CARD(D_L18_00214238, D_L18_00214240, &matrix, &offset, &scale, material)

        angle = WrapAngle(self->timer * (1.5f - PI) + PI);
        VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, &matrix.row[0], angle);
        CopyVector(&lid.pos, &matrix.pos);
        VEC_MultiplyMatrix3__FP8MATRIX43PC8MATRIX43PC7MATRIX3(&lid, &matrix, &rotation);
        ScaleRows(&lid, 1.2f);
        scale.u = scale.v = 0.9f;
        material = DRAW_SetMaterialLayer__FUi10DRAW_Layer(material, 12);
        material = DRAW_SetMaterialTexHandle__FUii(material, g_ParticleTextureHandles[LID_TEXTURE]);
        DRAW_CARD(D_L18_0021423C, D_L18_00214244, &lid, &offset, &scale, material)

        VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, &matrix.row[0], -angle);
        VEC_MultiplyMatrix3__FP8MATRIX43PC8MATRIX43PC7MATRIX3(&lid, &matrix, &rotation);
        ScaleRows(&lid, 1.2f);
        DRAW_CARD(D_L18_0021423C, D_L18_00214244, &lid, &offset, &scale, material)
    }
}
