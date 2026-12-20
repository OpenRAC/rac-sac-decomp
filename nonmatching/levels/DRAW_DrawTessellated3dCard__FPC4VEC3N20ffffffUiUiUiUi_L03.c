/* DRAW_DrawTessellated3dCard__FPC4VEC3N20ffffffUiUiUiUi -- 648 bytes. LEVEL3.REL 0x055B70 (5 placements).
 *
 * Not a match under AGENTS.md. Profile rac5-gnu-ee-trial:-O2 -G0.
 * This form links exactly at every placement,
 * but only through a construct the rules do not accept:
 * dead store plus provenance comment: 'params.radius = 0;'; header line
 * 'Adapted from rac-sac-decomp ..._FE.c'.
 *
 * Allocates a 3D draw object and fills it with a flat two-triangle card of
 * the given size, orientation vectors, texture coordinates, colour and
 * material.
 *
 * Adapted from rac-sac-decomp
 * nonmatching/levels/DRAW_DrawTessellated3dCard__FPC4VEC3N20ffffffUiUiUiUi_FE.c.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct AMtx {
    VEC3 row0;          /* 0x00 */
    char pad_0C[0x14];
    VEC3 row1;          /* 0x20 */
    char pad_2C[4];
    VEC3 row2;          /* 0x30 */
} AMtx;

typedef struct DrawVert {
    VEC3 pos;           /* 0x00 */
    char pad_0C[4];
    float u, v;         /* 0x10 */
    char pad_18[8];
} DrawVert;

typedef struct RGBA {
    unsigned char r, g, b, a;
} RGBA;

typedef struct DrawObj {
    DrawVert *verts;    /* 0x00 */
    char pad_04[4];
    RGBA color;         /* 0x08 */
    char pad_0C[0xC];
    AMtx *mtx;          /* 0x18 */
    char pad_1C[2];
    char mode;          /* 0x1E */
    char pad_1F;
    int flags;          /* 0x20 */
} DrawObj;

typedef struct DrawObjManager {
    char pad_0000[0xB180];
    char mtxPool[1];
} DrawObjManager;

typedef struct DrawObj3DCreateParams {
    int kind;
    const VEC3 *pos;
    float radius;
} DrawObj3DCreateParams;

extern DrawObjManager *_14DrawObjManager$s_singletonInstance;
extern DrawObj *Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams(DrawObjManager *self, int *index, const DrawObj3DCreateParams *params);
extern int ForceAllocateMtx__14DrawObjManagerPP4AMtx(DrawObjManager *self, AMtx **mtx);
extern void SetMaterial__7DrawObjUi11AgxCullMode(DrawObj *self, unsigned material, int cull);

static __inline__ void setVec(VEC3 *dst, float x, float y, float z)
{
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void setColor(RGBA *c, unsigned v)
{
    c->r = v;
    c->g = v >> 8;
    c->b = v >> 16;
    c->a = v >> 24;
}

static __inline__ void setCorners(DrawObj *obj, float hh, float hw)
{
    DrawVert *v = obj->verts;

    setVec(&v[0].pos, hh, 0, hw);
    setVec(&v[2].pos, -hh, 0, -hw);
    setVec(&v[1].pos, -hh, 0, hw);
    setVec(&v[3].pos, -hh, 0, -hw);
    setVec(&v[4].pos, hh, 0, -hw);
    setVec(&v[5].pos, hh, 0, hw);
}

static __inline__ void setUVs(DrawObj *obj, float u0, float v0, float u1, float v1)
{
    DrawVert *v = obj->verts;

    v[0].u = u1; v[0].v = v0;
    v[2].u = u0; v[2].v = v1;
    v[1].u = u0; v[1].v = v0;
    v[3].u = u0; v[3].v = v1;
    v[4].u = u1; v[4].v = v1;
    v[5].u = u1; v[5].v = v0;
}

static __inline__ unsigned char hasMtx(DrawObj *obj)
{
    int r;

    if (obj->mtx != (AMtx *)_14DrawObjManager$s_singletonInstance->mtxPool) {
        r = 1;
    } else {
        r = ForceAllocateMtx__14DrawObjManagerPP4AMtx(_14DrawObjManager$s_singletonInstance, &obj->mtx);
    }
    return r;
}

DrawObj *DRAW_DrawTessellated3dCard__FPC4VEC3N20ffffffUiUiUiUi(const VEC3 *a, const VEC3 *b, const VEC3 *c,
    float w, float h, float u0, float u1, float v0, float v1,
    unsigned color, unsigned unused0, unsigned material, unsigned unused1)
{
    DrawObj3DCreateParams params;
    int index;
    DrawObj *obj;
    float hw, hh, size;

    params.kind = 6;
    params.radius = 0;
    params.pos = a;
    size = w;
    if (w < h) {
        size = h;
    }
    params.radius = size * 1.5f;
    obj = Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams(_14DrawObjManager$s_singletonInstance, &index, &params);
    if (obj == 0) {
        return 0;
    }
    if (hasMtx(obj)) {
        setVec(&obj->mtx->row0, b->x, b->y, b->z);
        setVec(&obj->mtx->row1, c->x, c->y, c->z);
        setVec(&obj->mtx->row2, a->x, a->y, a->z);
    }
    obj->flags |= 1;
    setColor(&obj->color, color);
    SetMaterial__7DrawObjUi11AgxCullMode(obj, material, 2);
    obj->mode = 3;
    obj->flags &= ~4;
    hh = h * 0.5f;
    hw = w * 0.5f;
    setCorners(obj, hh, hw);
    setUVs(obj, u0, v0, u1, v1);
    return obj;
}
