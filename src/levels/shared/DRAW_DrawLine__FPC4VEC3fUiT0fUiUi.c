/* DRAW_DrawLine__FPC4VEC3fUiT0fUiUi -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a line between two points, with a colour for each end. The two widths
 * are not used.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef union AVec3 {
    u128 q;
    struct { float x, y, z; } f;
} AVec3;

typedef struct APERGBA {
    unsigned char r, g, b, a;
} APERGBA;

typedef struct DrawVert {
    AVec3 pos;                      /* 0x00 */
    float u, v;                     /* 0x10 */
    APERGBA color;                  /* 0x18 */
} DrawVert;

typedef struct DrawObj {
    DrawVert *verts;                /* 0x00 */
    char pad_04[0x1A];
    unsigned char prim;             /* 0x1E */
    unsigned char format;           /* 0x1F */
    unsigned int colored : 1;       /* 0x20 */
    unsigned int is2D : 1;
    unsigned int unk_f2 : 1;
    unsigned int rest : 29;
} DrawObj;

typedef struct DrawObj3DCreateParams {
    int vertCount;                  /* 0x00 */
    const VEC3 *pos;                /* 0x04 */
    float radius;                   /* 0x08 */
} DrawObj3DCreateParams;

struct DrawObjManager;

typedef struct DrawObjManagerRef {
    struct DrawObjManager *instance; /* 0x00 */
} DrawObjManagerRef;

extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;
extern DrawObj *Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams(struct DrawObjManager *mgr, int *index, const DrawObj3DCreateParams *params);
extern void SetMaterial__7DrawObjUi11AgxCullMode(DrawObj *obj, unsigned int material, int cull);

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float x = b->x - a->x;
    float y = b->y - a->y;
    float z = b->z - a->z;

    return x * x + y * y + z * z;
}

static __inline__ void SetVec(AVec3 *self, float x, float y, float z)
{
    self->f.x = x;
    self->f.y = y;
    self->f.z = z;
}

static __inline__ void SetColor(APERGBA *self, unsigned int color)
{
    self->r = color;
    self->g = color >> 8;
    self->b = color >> 16;
    self->a = color >> 24;
}

void DRAW_DrawLine__FPC4VEC3fUiT0fUiUi(const VEC3 *start, float startWidth, unsigned int startColor,
    const VEC3 *end, float endWidth, unsigned int endColor, unsigned int material)
{
    DrawObj3DCreateParams params;
    AVec3 center;
    int index;
    DrawObj *obj;

    SetVec(&center, (start->x + end->x) * 0.5f, (start->y + end->y) * 0.5f, (start->z + end->z) * 0.5f);
    params.vertCount = 2;
    params.pos = (const VEC3 *)&center;
    params.radius = DistanceSquared(start, end);
    if (params.radius >= 2.0f) {
        params.radius *= 0.5f;
    }
    obj = Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams(_14DrawObjManager$s_singletonInstance.instance, &index, &params);
    if (obj != 0) {
        SetMaterial__7DrawObjUi11AgxCullMode(obj, material, 2);
        obj->prim = 1;
        obj->unk_f2 = 0;
        SetVec(&obj->verts[0].pos, start->x, start->y, start->z);
        SetColor(&obj->verts[0].color, startColor);
        SetVec(&obj->verts[1].pos, end->x, end->y, end->z);
        SetColor(&obj->verts[1].color, endColor);
    }
}
