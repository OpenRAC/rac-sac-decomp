/* OperaMothra_DrawStrings__F10DRAW_LayerPv -- 828 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the six stage strings that hold up the puppet and its two wings, each
 * as a vertical translucent line from its attachment point up to the ceiling.
 * The projection values of the render context are fetched but never read; the
 * retail code makes all of these calls too.
 */

typedef struct VEC3 { float x, y, z; } __attribute__((aligned(16))) VEC3;
typedef struct UV { float u, v; } UV;
typedef struct APERGBA { unsigned char r, g, b, a; } APERGBA;

typedef struct MothraState {
    char pad_000[0x164];
    struct Moby *leftWing;                  /* 0x164 */
    struct Moby *rightWing;                 /* 0x168 */
} MothraState;

typedef struct Moby {
    VEC3 right;                             /* 0x00 */
    VEC3 forward;                           /* 0x10 */
    VEC3 up;                                /* 0x20 */
    VEC3 pos;                               /* 0x30 */
    char pad_40[0x18];
    MothraState *state;                     /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
} Moby;

/* One string: the part it is tied to and the offset in that part's space. */
typedef struct MothraString {
    int part;                               /* 0x00 */
    float offset[3];                        /* 0x04 */
} MothraString;

typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    char pad_40[0x80];
    float centerX, centerY, centerZ;        /* 0xC0 */
    float limitX, limitY;                   /* 0xCC */
    float scaleX, scaleY;                   /* 0xD4 */
} DRAW_RenderContext;

typedef struct DrawVert {
    VEC3 pos;                               /* 0x00 */
    UV uv;                                  /* 0x10 */
    APERGBA color;                          /* 0x18 */
    int pad_1C;
} DrawVert;

typedef struct DrawObj {
    DrawVert *verts;                        /* 0x00 */
    void *texture;                          /* 0x04 */
    APERGBA color;                          /* 0x08 */
    void *material;                         /* 0x0C */
    char pad_10[0xE];
    unsigned char prim;                     /* 0x1E */
    unsigned char format;                   /* 0x1F */
    unsigned int flags;                     /* 0x20 */
} DrawObj;

typedef struct DrawObjManager {
    char pad_00000[0x2CA34];
    void *defMaterial;                      /* 0x2CA34 */
} DrawObjManager;

typedef struct DrawObjManagerRef {
    DrawObjManager *instance;               /* 0x00 */
} DrawObjManagerRef;

typedef struct DrawObj3DCreateParams {
    int vertCount;                          /* 0x00 */
    const VEC3 *pos;                        /* 0x04 */
    float radius;                           /* 0x08 */
} DrawObj3DCreateParams;

/* How far the free end of a string line is shifted, which gives it its width. */
typedef struct StringWidth {
    float value;                            /* 0x00 */
} StringWidth;

extern MothraString D_L18_0024CE88[6];
extern StringWidth D_L18_00214458;
extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;
extern const DRAW_RenderContext *DRAW_GetRenderContext__Fb(int offscreen);
extern DrawObj *Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams(DrawObjManager *mgr, int *index, const DrawObj3DCreateParams *params);

static __inline__ void SetColor(APERGBA *self, unsigned int rgba)
{
    self->r = rgba;
    self->g = rgba >> 8;
    self->b = rgba >> 16;
    self->a = rgba >> 24;
}

static __inline__ void SetPos(VEC3 *self, float x, float y, float z)
{
    self->x = x;
    self->y = y;
    self->z = z;
}

static __inline__ void SetUV(UV *self, float u, float v)
{
    self->u = u;
    self->v = v;
}

static __inline__ void AddScaled(VEC3 *self, const VEC3 *axis, float scale)
{
    self->x += axis->x * scale;
    self->y += axis->y * scale;
    self->z += axis->z * scale;
}

static __inline__ void SetScaledSum(VEC3 *self, const VEC3 *base, const VEC3 *axis, float scale)
{
    self->x = base->x + axis->x * scale;
    self->y = base->y + axis->y * scale;
    self->z = base->z + axis->z * scale;
}

/* Moves a point from the space of a moby to the world. */
static __inline__ void LocalToWorld(VEC3 *out, const Moby *moby, const float *offset)
{
    float x = offset[0];
    float y = offset[1];
    float z = offset[2];

    SetScaledSum(out, &moby->pos, &moby->right, x);
    AddScaled(out, &moby->forward, y);
    AddScaled(out, &moby->up, z);
}

void OperaMothra_DrawStrings__F10DRAW_LayerPv(int layer, Moby *self)
{
    MothraState *state = self->state;
    float centerX, centerY, centerZ, limitX, limitY, scaleX, scaleY;
    float m00, m01, m02, m03;
    float m10, m11, m12, m13;
    float m20, m21, m22, m23;
    float m30, m31, m32, m33;
    unsigned int i;
    unsigned int color = 0x99FFFFFF;

    centerX = DRAW_GetRenderContext__Fb(0)->centerX;
    centerY = DRAW_GetRenderContext__Fb(0)->centerY;
    centerZ = DRAW_GetRenderContext__Fb(0)->centerZ;
    limitX = DRAW_GetRenderContext__Fb(0)->limitX;
    limitY = DRAW_GetRenderContext__Fb(0)->limitY;
    scaleX = DRAW_GetRenderContext__Fb(0)->scaleX;
    scaleY = DRAW_GetRenderContext__Fb(0)->scaleY;
    m00 = DRAW_GetRenderContext__Fb(0)->m[0][0];
    m01 = DRAW_GetRenderContext__Fb(0)->m[0][1];
    m02 = DRAW_GetRenderContext__Fb(0)->m[0][2];
    m03 = DRAW_GetRenderContext__Fb(0)->m[0][3];
    m10 = DRAW_GetRenderContext__Fb(0)->m[1][0];
    m11 = DRAW_GetRenderContext__Fb(0)->m[1][1];
    m12 = DRAW_GetRenderContext__Fb(0)->m[1][2];
    m13 = DRAW_GetRenderContext__Fb(0)->m[1][3];
    m20 = DRAW_GetRenderContext__Fb(0)->m[2][0];
    m21 = DRAW_GetRenderContext__Fb(0)->m[2][1];
    m22 = DRAW_GetRenderContext__Fb(0)->m[2][2];
    m23 = DRAW_GetRenderContext__Fb(0)->m[2][3];
    m30 = DRAW_GetRenderContext__Fb(0)->m[3][0];
    m31 = DRAW_GetRenderContext__Fb(0)->m[3][1];
    m32 = DRAW_GetRenderContext__Fb(0)->m[3][2];
    m33 = DRAW_GetRenderContext__Fb(0)->m[3][3];

    for (i = 0; i < 6; i++) {
        MothraString *string = &D_L18_0024CE88[i];
        Moby *part;
        VEC3 pos;
        DrawObj3DCreateParams params;
        int index;
        DrawObj *obj;

        if (string->part == 0) {
            part = self;
        } else if (string->part == 1) {
            part = state->leftWing;
        } else {
            part = state->rightWing;
        }
        if (part->flags & 0x20) {
            continue;
        }
        LocalToWorld(&pos, part, string->offset);
        params.vertCount = 2;
        params.pos = 0;
        params.radius = 0.0f;
        obj = Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams(_14DrawObjManager$s_singletonInstance.instance, &index, &params);
        if (obj != 0) {
            obj->material = _14DrawObjManager$s_singletonInstance.instance->defMaterial;
            obj->flags |= 4;
            obj->prim = 3;
            SetColor(&obj->verts[0].color, color);
            SetPos(&obj->verts[0].pos, pos.x, pos.y, pos.z);
            SetUV(&obj->verts[0].uv, 0.0f, 0.0f);
            SetColor(&obj->verts[1].color, color);
            SetPos(&obj->verts[1].pos, pos.x + D_L18_00214458.value, 10.0f, pos.z + D_L18_00214458.value);
            SetUV(&obj->verts[1].uv, 0.0f, 0.0f);
        }
    }
}
