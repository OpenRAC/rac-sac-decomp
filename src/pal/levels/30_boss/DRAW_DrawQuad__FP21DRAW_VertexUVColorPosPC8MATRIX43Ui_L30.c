/* DRAW_DrawQuad__FP21DRAW_VertexUVColorPosPC8MATRIX43Ui -- 1572 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Builds a four-vertex draw object spanning the rectangle between two corner
 * vertices, with texture coordinates scaled by the material's texture size.
 *
 * Adapted from rac-sac-decomp src/levels/shared/DRAW_DrawQuad__FP21DRAW_VertexUVColorPosPC8MATRIX43Ui_L11.c.
 */

typedef struct MATRIX43 {
    float m[12];
} MATRIX43;

typedef struct DRAW_VertexUVColorPos {
    unsigned int uv;            /* 0x00: u in the low half, v in the high half */
    unsigned int color;         /* 0x04 */
    short x;                    /* 0x08 */
    short y;                    /* 0x0A */
    short z;                    /* 0x0C */
    char pad_0E[2];
} DRAW_VertexUVColorPos;

typedef struct DrawVert {
    float x;        /* 0x00 */
    float y;        /* 0x04 */
    float z;        /* 0x08 */
    char pad_0C[4];
    float u;        /* 0x10 */
    float v;        /* 0x14 */
    char pad_18[8];
} DrawVert;

typedef struct AglTexture {
    char pad_00[0x34];
    unsigned short width;       /* 0x34 */
    unsigned short height;      /* 0x36 */
} AglTexture;

typedef struct DrawMaterial {
    char pad_00[0x14];
    AglTexture *texture;        /* 0x14 */
} DrawMaterial;

typedef struct DrawObj {
    DrawVert *verts;            /* 0x00 */
    AglTexture *texture;        /* 0x04 */
    unsigned char color[4];     /* 0x08 */
    char pad_0C[12];
    struct MATRIX4 *mtx;        /* 0x18 */
    char pad_1C[2];
    unsigned char primCount;    /* 0x1E */
    char pad_1F[1];
    int flags;                  /* 0x20 */
} DrawObj;

typedef struct DrawObj3DCreateParams {
    int vertCount;              /* 0x00 */
    const float *center;        /* 0x04 */
    float radius;               /* 0x08 */
} DrawObj3DCreateParams;

typedef struct MATRIX4 {
    float m[16];
} MATRIX4;

typedef struct DrawObjManager {
    char pad_00000[0x11680];
    MATRIX4 matrices[1];        /* 0x11680, count unknown */
    char pad_116C0[0x556B4 - 0x116C0];
    DrawMaterial *defaultMaterial; /* 0x556B4 */
} DrawObjManager;

extern DrawObjManager *_14DrawObjManager$s_singletonInstance;

extern DrawObj *Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams(
    DrawObjManager *self, int *index, const DrawObj3DCreateParams *params);
extern void SetMaterial__7DrawObjUi11AgxCullMode(DrawObj *self,
                                                 unsigned int material,
                                                 int cullMode);
extern int AllocateMtx__14DrawObjManagerRC8MATRIX43(DrawObjManager *self,
                                                    const MATRIX43 *mtx);

static __inline__ void ClearFlags(int *flags, int mask)
{
    *flags &= ~mask;
}

static __inline__ void SetFlags(int *flags, int mask)
{
    *flags |= mask;
}

#define UV_U(uv) ((uv) & 0xFFFF)
#define UV_V(uv) (((uv) >> 16) & 0xFFFF)

static __inline__ void SetPos(DrawVert *d, float x, float y, float z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}

static __inline__ void SetUV(DrawVert *d, const DRAW_VertexUVColorPos *src,
                             int iu, int iv,
                             unsigned int width, unsigned int height)
{
    float u = (float)UV_U(src[iu].uv) / (float)width;
    float v = (float)UV_V(src[iv].uv) / (float)height;

    d->u = u;
    d->v = v;
}

DrawObj *DRAW_DrawQuad__FP21DRAW_VertexUVColorPosPC8MATRIX43Ui(
    DRAW_VertexUVColorPos *v, const MATRIX43 *mtx, unsigned int material)
{
    DrawObj3DCreateParams params;
    int index;
    DrawObj *obj;
    DrawObjManager *mgr;
    AglTexture *tex;
    unsigned int width;
    unsigned int height;
    unsigned int color;
    unsigned char *rgba;
    float z;

    params.center = 0;
    params.radius = 0;
    params.vertCount = 4;

    obj = Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams(
        _14DrawObjManager$s_singletonInstance, &index, &params);
    if (obj == 0)
        return 0;

    SetMaterial__7DrawObjUi11AgxCullMode(obj, material, 0);
    ClearFlags(&obj->flags, 4);
    obj->primCount = 4;

    mgr = _14DrawObjManager$s_singletonInstance;
    obj->mtx = &mgr->matrices[AllocateMtx__14DrawObjManagerRC8MATRIX43(mgr, mtx)];
    color = v[0].color;
    SetFlags(&obj->flags, 1);

    rgba = obj->color;
    rgba[0] = color;
    rgba[1] = color >> 8;
    rgba[2] = color >> 16;
    rgba[3] = color >> 24;

    tex = obj->texture;
    if (tex == 0)
        tex = _14DrawObjManager$s_singletonInstance->defaultMaterial->texture;
    z = v[0].z;
    width = tex->width;
    height = tex->height;

    SetPos(&obj->verts[0], v[0].x, v[0].y, z);
    SetUV(&obj->verts[0], v, 0, 0, width, height);

    SetPos(&obj->verts[1], v[1].x, v[0].y, z);
    SetUV(&obj->verts[1], v, 1, 0, width, height);

    SetPos(&obj->verts[2], v[0].x, v[1].y, z);
    SetUV(&obj->verts[2], v, 0, 1, width, height);

    SetPos(&obj->verts[3], v[1].x, v[1].y, z);
    SetUV(&obj->verts[3], v, 1, 1, width, height);

    return obj;
}
