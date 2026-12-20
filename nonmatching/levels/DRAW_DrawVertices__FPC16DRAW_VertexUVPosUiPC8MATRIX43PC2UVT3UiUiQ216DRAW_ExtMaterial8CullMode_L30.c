/* DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode -- 892 bytes. LEVEL30.REL 0x054668 (1 placement).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0. This form
 * links exactly at every placement, but only through a construct the rules
 * do not accept: a second null test of the vertex pointer after the
 * initialization loop, always false because the pointer was already tested
 * before the loop. Without it: first difference at body byte 0x64, 141
 * words differ; the body is 884 bytes against 892.
 *
 * Allocates a 3D draw object, copies packed vertices into it (optionally
 * transforming the texture coordinates by a scale and an offset), and
 * returns the object or null on allocation failure.
 *
 * Adapted from rac-sac-decomp
 * nonmatching/levels/DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode_FE.c.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
typedef struct MATRIX43 { float m[12]; } MATRIX43;
typedef struct UV { float u, v; } UV;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef union AVec3 {
    u128 q;
    struct { float x, y, z, w; } f;
} AVec3;
typedef struct AVec2 { float x, y; } AVec2;
typedef struct RGBA { unsigned char r, g, b, a; } RGBA;

typedef struct DrawVert {
    AVec3 pos;      /* 0x00 */
    AVec2 uv;       /* 0x10 */
    RGBA color;     /* 0x18 */
} DrawVert;

typedef struct DRAW_VertexUVPos {
    unsigned short u;
    unsigned short v;
    short x;        /* 0x04 */
    short y;        /* 0x06 */
    short z;        /* 0x08 */
} DRAW_VertexUVPos;

typedef struct DrawObj {
    DrawVert *verts;    /* 0x00 */
    char pad_04[4];
    RGBA color;         /* 0x08 */
    char pad_0C[8];
    short nverts;       /* 0x14 */
    char pad_16[2];
    void *mtx;          /* 0x18 */
    char pad_1C[4];
    unsigned int flags; /* 0x20 */
} DrawObj;

typedef struct DrawObjManager { char pad[1]; } DrawObjManager;

extern DrawObjManager *_14DrawObjManager$s_singletonInstance;
extern const u128 _10AVec3Const$ZERO;
extern const AVec2 _10AVec2Const$ZERO;
extern const RGBA _12ApeRGBAConst$WHITE;

extern DrawObj *Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams(DrawObjManager *, int *, const void *);
extern int AllocateMtx__14DrawObjManagerRC8MATRIX43(DrawObjManager *, const MATRIX43 *);
extern void SetMaterial__7DrawObjUi11AgxCullMode(DrawObj *, unsigned int, int);
extern DrawVert *AllocateNVert__14DrawObjManagerib(DrawObjManager *, int, int);
extern DrawVert *GetVert__C7DrawObji(const DrawObj *, int);

static __inline__ void AVec2_Assign(AVec2 *self, const AVec2 *other)
{
    self->x = other->x;
    self->y = other->y;
}

static __inline__ void AVec3_Set(AVec3 *self, float x, float y, float z)
{
    self->f.x = x;
    self->f.y = y;
    self->f.z = z;
}

static __inline__ void AVec2_Set(AVec2 *self, float x, float y)
{
    self->x = x;
    self->y = y;
}

static __inline__ void DrawVert_Init(DrawVert *self)
{
    self->pos.q = _10AVec3Const$ZERO;
    AVec2_Assign(&self->uv, &_10AVec2Const$ZERO);
    self->color = _12ApeRGBAConst$WHITE;
}

static __inline__ void DrawVert_Assign(DrawVert *self, const DrawVert *other)
{
    self->pos.q = other->pos.q;
    AVec2_Assign(&self->uv, &other->uv);
    self->color = other->color;
}

static __inline__ void SetColor(RGBA *c, unsigned int v)
{
    c->r = v;
    c->g = v >> 8;
    c->b = v >> 16;
    c->a = v >> 24;
}

DrawObj *DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
    const DRAW_VertexUVPos *src, unsigned int count, const MATRIX43 *mtx,
    const UV *offset, const UV *scale, unsigned int color, unsigned int material,
    int cull)
{
    int slot;
    DrawObj *obj;
    DrawVert *nv;
    DrawObjManager *mgr;
    int i, mode;
    DrawVert *d;
    const DRAW_VertexUVPos *s;

    obj = Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams(
        _14DrawObjManager$s_singletonInstance, &slot, 0);
    if (!obj)
        return 0;
    mgr = _14DrawObjManager$s_singletonInstance;
    obj->mtx = (char *)mgr + 0x10F70 + AllocateMtx__14DrawObjManagerRC8MATRIX43(mgr, mtx) * 64;
    obj->flags |= 1;
    SetColor(&obj->color, color);
    switch (cull) {
    case 0: mode = 1; break;
    case 1: mode = 0; break;
    case 2: mode = 2; break;
    default: mode = 2; break;
    }
    SetMaterial__7DrawObjUi11AgxCullMode(obj, material, mode);
    nv = AllocateNVert__14DrawObjManagerib(_14DrawObjManager$s_singletonInstance, count, (obj->flags >> 1) & 1);
    if (!obj->verts)
        obj->verts = nv;
    if (!nv)
        return 0;
    obj->nverts = count;
    for (i = 0; i < (int)count; i++) {
        DrawVert v;
        DrawVert *p = GetVert__C7DrawObji(obj, i);
        DrawVert_Init(&v);
        DrawVert_Assign(p, &v);
    }
    if (!nv)
        return 0;
    if (scale && offset) {
        s = src;
        d = obj->verts;
        do {
            AVec3_Set(&d->pos, s->x * (1.0f / 32767.0f), s->y * (1.0f / 32767.0f), s->z * (1.0f / 32767.0f));
            AVec2_Set(&d->uv, s->u * (1.0f / 32767.0f) * scale->u + offset->u, s->v * (1.0f / 32767.0f) * scale->v + offset->v);
            s++;
            d++;
        } while (--count);
    } else {
        s = src;
        d = obj->verts;
        do {
            AVec3_Set(&d->pos, s->x * (1.0f / 32767.0f), s->y * (1.0f / 32767.0f), s->z * (1.0f / 32767.0f));
            AVec2_Set(&d->uv, s->u * (1.0f / 32767.0f), s->v * (1.0f / 32767.0f));
            s++;
            d++;
        } while (--count);
    }
    return obj;
}
