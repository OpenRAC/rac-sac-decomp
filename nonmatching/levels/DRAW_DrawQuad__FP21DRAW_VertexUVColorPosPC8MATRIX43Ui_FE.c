/* DRAW_DrawQuad__FP21DRAW_VertexUVColorPosPC8MATRIX43Ui -- 1572 bytes. FE.REL 0x018110 (16 placements).
 *
 * Not a match. Profile divpad:-O2 -G0.
 * First difference: body byte 0x70; 6 of 393 words differ.
 * Mostly instruction order around the flag update. In retail the flag word
 * is read, the primitive-type byte is stored, the flag bit is cleared and
 * stored, and then the manager singleton is loaded a second time. The
 * attempt stores the primitive-type byte first, reads the flags after it,
 * and loads the singleton before the flag store. Two later relocation sites
 * also differ in form: the singleton load is bound to a global symbol in
 * the attempt but to a local reference in retail, and one packed low-half
 * relocation appears in retail but not in the attempt.
 *
 * Allocates a four-vertex 3D draw object, sets its material, matrix and
 * color, and fills an axis-aligned quad from two corner vertices, scaling
 * the packed texture coordinates by the texture size.
 *
 * Reopen with the flag update and the type store reordered in source, or
 * with the singleton read after the matrix allocation call in a separate
 * expression, since retail appears to read the singleton only after the
 * flags are written.
 */
typedef struct MATRIX43 MATRIX43;

typedef struct DRAW_VertexUVColorPos {
    unsigned int uv;            /* 0x00 */
    unsigned int color;         /* 0x04 */
    short x;                    /* 0x08 */
    short y;                    /* 0x0A */
    short z;                    /* 0x0C */
    char pad_0E[2];
} DRAW_VertexUVColorPos;

typedef struct DrawVert {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    char pad_0C[4];
    float u;                    /* 0x10 */
    float v;                    /* 0x14 */
    char pad_18[8];
} DrawVert;

typedef struct DrawTexture {
    char pad_00[0x34];
    unsigned short width;       /* 0x34 */
    unsigned short height;      /* 0x36 */
} DrawTexture;

typedef struct DrawTexHolder {
    char pad_00[0x14];
    DrawTexture *tex;           /* 0x14 */
} DrawTexHolder;

typedef struct DrawMtx {
    float m[16];
} DrawMtx;

typedef struct DrawObjManager {
    char pad_00[0x80C0];
    DrawMtx mtx[1];             /* 0x80C0 */
    char pad_8100[0x2C334 - 0x8100];
    DrawTexHolder *defaultTex;  /* 0x2C334 */
} DrawObjManager;

typedef struct DrawObj {
    DrawVert *verts;            /* 0x00 */
    DrawTexture *tex;           /* 0x04 */
    unsigned char color[4];     /* 0x08 */
    char pad_0C[0xC];
    DrawMtx *mtx;               /* 0x18 */
    char pad_1C[2];
    unsigned char primType;     /* 0x1E */
    char pad_1F;
    int flags;                  /* 0x20 */
} DrawObj;

typedef struct DrawObj3DCreateParams {
    int numVerts;
    int a;
    int b;
} DrawObj3DCreateParams;

extern DrawObjManager *_14DrawObjManager$s_singletonInstance;

extern DrawObj *Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams(DrawObjManager *self, int *handle, const DrawObj3DCreateParams *params);
extern void SetMaterial__7DrawObjUi11AgxCullMode(DrawObj *self, unsigned int material, int cull);
extern int AllocateMtx__14DrawObjManagerRC8MATRIX43(DrawObjManager *self, const MATRIX43 *m);

static inline DrawVert *DrawObj_GetVert(const DrawObj *self, int i)
{
    return self->verts + i;
}

static inline void DRAW_SetPos(DrawVert *p, float x, float y, float z)
{
    p->x = x;
    p->y = y;
    p->z = z;
}

static inline float DRAW_TexCoord(unsigned int t, unsigned int size)
{
    return (float)(t & 0xFFFF) / (float)size;
}

static inline void DRAW_SetUV(DrawVert *p, float u, float v)
{
    p->u = u;
    p->v = v;
}

DrawObj *DRAW_DrawQuad__FP21DRAW_VertexUVColorPosPC8MATRIX43Ui(DRAW_VertexUVColorPos *v, const MATRIX43 *m, unsigned int material)
{
    DrawObj3DCreateParams params;
    int handle;
    DrawObj *obj;
    DrawObjManager *mgr;
    unsigned char *col;
    unsigned int c;
    DrawTexture *tex;
    unsigned int w;
    unsigned int h;
    float z;

    params.a = 0;
    params.b = 0;
    params.numVerts = 4;
    obj = Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams(_14DrawObjManager$s_singletonInstance, &handle, &params);
    if (obj == 0) {
        return 0;
    }
    SetMaterial__7DrawObjUi11AgxCullMode(obj, material, 0);
    obj->flags &= ~4;
    obj->primType = 4;
    mgr = _14DrawObjManager$s_singletonInstance;
    obj->mtx = &mgr->mtx[AllocateMtx__14DrawObjManagerRC8MATRIX43(mgr, m)];
    c = v[0].color;
    obj->flags |= 1;

    col = obj->color;
    col[0] = c;
    col[1] = c >> 8;
    col[2] = c >> 16;
    col[3] = c >> 24;

    tex = obj->tex;
    if (tex == 0) {
        tex = _14DrawObjManager$s_singletonInstance->defaultTex->tex;
    }
    w = tex->width;
    h = tex->height;

    z = v[0].z;

    DRAW_SetPos(DrawObj_GetVert(obj, 0), v[0].x, v[0].y, z);
    DRAW_SetUV(DrawObj_GetVert(obj, 0), DRAW_TexCoord(v[0].uv, w), DRAW_TexCoord(v[0].uv >> 16, h));

    DRAW_SetPos(DrawObj_GetVert(obj, 1), v[1].x, v[0].y, z);
    DRAW_SetUV(DrawObj_GetVert(obj, 1), DRAW_TexCoord(v[1].uv, w), DRAW_TexCoord(v[0].uv >> 16, h));

    DRAW_SetPos(DrawObj_GetVert(obj, 2), v[0].x, v[1].y, z);
    DRAW_SetUV(DrawObj_GetVert(obj, 2), DRAW_TexCoord(v[0].uv, w), DRAW_TexCoord(v[1].uv >> 16, h));

    DRAW_SetPos(DrawObj_GetVert(obj, 3), v[1].x, v[1].y, z);
    DRAW_SetUV(DrawObj_GetVert(obj, 3), DRAW_TexCoord(v[1].uv, w), DRAW_TexCoord(v[1].uv >> 16, h));

    return obj;
}
