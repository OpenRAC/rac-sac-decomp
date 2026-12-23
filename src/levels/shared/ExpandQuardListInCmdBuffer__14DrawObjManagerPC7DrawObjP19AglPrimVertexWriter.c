/* ExpandQuardListInCmdBuffer__14DrawObjManagerPC7DrawObjP19AglPrimVertexWriter -- 1012 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Expands a list of quads, stored as two opposite corners each, into two
 * triangles per quad. The corners are first copied from the command buffer to
 * the scratchpad, then the triangles are written over them.
 */

typedef struct { unsigned char r, g, b, a; } APERGBA;
typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y; } AVec2;

typedef struct DrawVert {
    VEC3 pos;                               /* 0x00 */
    float pad_0C;
    AVec2 uv;                               /* 0x10 */
    APERGBA color;                          /* 0x18 */
    int pad_1C;
} DrawVert;

typedef struct DrawObj {
    char pad_00[0x14];
    unsigned short nVerts;                  /* 0x14 */
} DrawObj;

typedef struct PrimVertex {
    VEC3 pos;                               /* 0x00 */
    APERGBA color;                          /* 0x0C */
    AVec2 uv;                               /* 0x10 */
} PrimVertex;

typedef struct AglPrimVertexWriter {
    PrimVertex *cur;                        /* 0x00 */
    unsigned short field_04;
    unsigned short count;                   /* 0x06 */
} AglPrimVertexWriter;

#define SCRATCH_VERTS ((DrawVert *)0x700001E0)

/* Two opposite corners describe one quad. */
static __inline__ int QuadCount(const DrawObj *obj)
{
    int count = obj->nVerts;

    return count >> 1;
}

static __inline__ void Rewind(AglPrimVertexWriter *w)
{
    w->cur -= w->count;
    w->count = 0;
}

static __inline__ void Next(AglPrimVertexWriter *w)
{
    w->cur++;
    w->count++;
}

static __inline__ void SetPos(AglPrimVertexWriter *w, float x, float y, float z)
{
    w->cur->pos.x = x;
    w->cur->pos.y = y;
    w->cur->pos.z = z;
}

static __inline__ void CopyColor(APERGBA *dst, const APERGBA *src)
{
    dst->r = src->r;
    dst->g = src->g;
    dst->b = src->b;
    dst->a = src->a;
}

static __inline__ void SetColor(AglPrimVertexWriter *w, const APERGBA *color)
{
    CopyColor(&w->cur->color, color);
}

static __inline__ void GetColor(const AglPrimVertexWriter *w, APERGBA *color)
{
    color->r = w->cur->color.r;
    color->g = w->cur->color.g;
    color->b = w->cur->color.b;
    color->a = w->cur->color.a;
}

static __inline__ void SetUV(AglPrimVertexWriter *w, float u, float v)
{
    w->cur->uv.x = u;
    w->cur->uv.y = v;
}

void ExpandQuardListInCmdBuffer__14DrawObjManagerPC7DrawObjP19AglPrimVertexWriter(const DrawObj *obj, AglPrimVertexWriter *w)
{
    DrawVert *v = SCRATCH_VERTS;
    int nQuads = QuadCount(obj);
    unsigned int quad;
    int i;

    Rewind(w);
    for (i = 0; i < obj->nVerts; i++) {
        v[i].pos.x = w->cur->pos.x;
        v[i].pos.y = w->cur->pos.y;
        v[i].pos.z = w->cur->pos.z;
        GetColor(w, &v[i].color);
        v[i].uv.x = w->cur->uv.x;
        v[i].uv.y = w->cur->uv.y;
        Next(w);
    }
    Rewind(w);
    for (quad = 0; quad < nQuads; quad++) {
        SetPos(w, v[0].pos.x, v[0].pos.y, v[0].pos.z);
        SetColor(w, &v[0].color);
        SetUV(w, v[0].uv.x, v[0].uv.y);
        Next(w);
        SetPos(w, v[0].pos.x, v[1].pos.y, v[0].pos.z);
        SetColor(w, &v[0].color);
        SetUV(w, v[0].uv.x, v[1].uv.y);
        Next(w);
        SetPos(w, v[1].pos.x, v[1].pos.y, v[1].pos.z);
        SetColor(w, &v[1].color);
        SetUV(w, v[1].uv.x, v[1].uv.y);
        Next(w);
        SetPos(w, v[0].pos.x, v[0].pos.y, v[0].pos.z);
        SetColor(w, &v[0].color);
        SetUV(w, v[0].uv.x, v[0].uv.y);
        Next(w);
        SetPos(w, v[1].pos.x, v[1].pos.y, v[0].pos.z);
        SetColor(w, &v[1].color);
        SetUV(w, v[1].uv.x, v[1].uv.y);
        Next(w);
        SetPos(w, v[1].pos.x, v[0].pos.y, v[0].pos.z);
        SetColor(w, &v[1].color);
        SetUV(w, v[1].uv.x, v[0].uv.y);
        Next(w);
        v += 2;
    }
}
