/* DRAW_DrawLine__FPC4VEC3fUiUiT0fUiUiUi -- 656 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a line between two points, each with its colour and its texture column in
 * texels. The widths are not used.
 */

typedef struct { unsigned char c[4]; } APERGBA;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct AglTexture {
    char pad_00[0x34];
    unsigned short width;                   /* 0x34 */
    unsigned short height;                  /* 0x36 */
} AglTexture;

typedef struct DrawVert {
    float x, y, z, w;                       /* 0x00 */
    float u, v;                             /* 0x10 */
    APERGBA color;                          /* 0x18 */
    int pad_1C;
} DrawVert;

typedef struct DrawObj {
    DrawVert *verts;                        /* 0x00 */
    char pad_04[0x1A];
    unsigned char prim;                     /* 0x1E */
    unsigned char format;                   /* 0x1F */
    int flags;                              /* 0x20 */
} DrawObj;

typedef struct DrawObj3DCreateParams {
    int vertCount;                          /* 0x00 */
    const VEC3 *pos;                        /* 0x04 */
    float radius;                           /* 0x08 */
} DrawObj3DCreateParams;

typedef struct DrawObjManager DrawObjManager;

/* The singleton holder: one pointer to the live manager. */
typedef struct DrawObjManagerRef {
    DrawObjManager *instance;               /* 0x00 */
} DrawObjManagerRef;

extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;
extern DrawObj *Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams(DrawObjManager *mgr, int *index, const void *params);
extern void SetMaterial__7DrawObjUi11AgxCullMode(DrawObj *obj, unsigned int material, int cull);
extern AglTexture *GetTextureIDFromMaterial__14DrawObjManagerUi(unsigned int material);

static __inline__ void SetPos(DrawVert *self, float x, float y, float z)
{
    self->x = x;
    self->y = y;
    self->z = z;
}

static __inline__ void SetUV(DrawVert *self, float u, float v)
{
    self->u = u;
    self->v = v;
}

/* Sets the texture column, given in texels of a texture of that width. */
static __inline__ void SetTexel(DrawVert *self, unsigned int texel, float width)
{
    SetUV(self, (float)texel / width, 0.0f);
}

static __inline__ void SetColor(APERGBA *c, unsigned int v)
{
    c->c[0] = v;
    c->c[1] = v >> 8;
    c->c[2] = v >> 16;
    c->c[3] = v >> 24;
}

void DRAW_DrawLine__FPC4VEC3fUiUiT0fUiUiUi(const VEC3 *start, float startWidth, unsigned int startColor, unsigned int startU, const VEC3 *end, float endWidth, unsigned int endColor, unsigned int endU, unsigned int material)
{
    DrawObj3DCreateParams params;
    VEC3 center;
    int index;
    DrawObj *obj;
    float dx, dy, dz;

    center.x = (start->x + end->x) * 0.5f;
    center.y = (start->y + end->y) * 0.5f;
    center.z = (start->z + end->z) * 0.5f;
    dx = end->x - start->x;
    dy = end->y - start->y;
    dz = end->z - start->z;
    params.vertCount = 2;
    params.pos = &center;
    params.radius = dx * dx + dy * dy + dz * dz;
    if (params.radius >= 2.0f) {
        params.radius *= 0.5f;
    }
    obj = Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams(_14DrawObjManager$s_singletonInstance.instance, &index, &params);
    if (obj != 0) {
        AglTexture *texture;
        float width;

        SetMaterial__7DrawObjUi11AgxCullMode(obj, material, 2);
        obj->prim = 1;
        obj->flags &= ~4;
        texture = GetTextureIDFromMaterial__14DrawObjManagerUi(material);
        width = texture != 0 ? (float)texture->width : 64.0f;
        SetPos(&obj->verts[0], start->x, start->y, start->z);
        SetColor(&obj->verts[0].color, startColor);
        SetTexel(&obj->verts[0], startU, width);
        SetPos(&obj->verts[1], end->x, end->y, end->z);
        SetColor(&obj->verts[1].color, endColor);
        SetTexel(&obj->verts[1], endU, width);
    }
}
