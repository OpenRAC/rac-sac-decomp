/* PAR_UpdateAndTesselate__F10DRAW_LayerT0b -- 2168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the particle groups of every system whose layer lies in the given range. The
 * vertices a system writes in the scratch buffer are then unpacked, according to their
 * format, into a new draw object. As in the retail code, the batches of a group are
 * counted without using the count, and the texture width is stored twice.
 */

typedef struct { unsigned char c[4]; } APERGBA;
struct DrawObjManager;
struct DRAW_RenderContext;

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
    AglTexture *texture;                    /* 0x04 */
    APERGBA color;                          /* 0x08 */
    AglTexture *material;                   /* 0x0C */
    char *mesh;                             /* 0x10 */
    short nVerts;                           /* 0x14 */
    short pad_16;
    void *mtx;                              /* 0x18 */
    unsigned char scissor;                  /* 0x1C */
    unsigned char layer;                    /* 0x1D */
    unsigned char prim;                     /* 0x1E */
    unsigned char format;                   /* 0x1F */
    struct {
        unsigned int colored : 1;
        unsigned int is2D : 1;
        unsigned int f2 : 1;
        unsigned int scissorOn : 1;
        unsigned int scissorFirst : 1;
        unsigned int scissorLast : 1;
        unsigned int f6 : 1;
        unsigned int rest : 25;
    } flags;                                /* 0x20 */
} DrawObj;

typedef struct DrawObj3DCreateParams {
    int vertCount;                          /* 0x00 */
    const float *center;                    /* 0x04 */
    float radius;                           /* 0x08 */
} DrawObj3DCreateParams;

typedef struct DrawObj2DCreateParams {
    int vertCount;                          /* 0x00 */
} DrawObj2DCreateParams;

/* The singleton holder: one pointer to the live manager. */
typedef struct DrawObjManagerRef {
    struct DrawObjManager *instance;        /* 0x00 */
} DrawObjManagerRef;

/* The size of a texture, in texels; also seen as one word. */
typedef union TexelSize {
    unsigned int packed;
    struct {
        unsigned short width;               /* 0x00 */
        unsigned short height;              /* 0x02 */
    } s;
} TexelSize;

typedef struct PAR_UpdateAndTesselateContext {
    const struct DRAW_RenderContext *render;        /* 0x00 */
    TexelSize size;                         /* 0x04 */
} PAR_UpdateAndTesselateContext;

typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    struct PAR_Group *outerPrevious;        /* 0x08 */
    struct PAR_Group *outerNext;            /* 0x0C */
    unsigned short unit;                    /* 0x10 */
    unsigned char kind;                     /* 0x12 */
    char pad_13;
} PAR_Group;

typedef struct MaterialBits {
    unsigned int layer : 5;
    unsigned int f5 : 5;
    unsigned int blend : 4;
    unsigned int format : 4;
    unsigned int prim : 2;
    unsigned int texture : 12;
} MaterialBits;

typedef int (*TesselateFunc)(void *vertices, int capacity, PAR_Group *group, const PAR_UpdateAndTesselateContext *context);

typedef struct PAR_Unit {
    union {
        unsigned int word;
        MaterialBits bits;
    } material;                             /* 0x00 */
    TesselateFunc tesselate;                /* 0x04 */
    char pad_08[0xC];
    PAR_Group groups;                       /* 0x14 */
    char pad_28[4];
} PAR_Unit;

typedef struct PAR_UnitTable {
    PAR_Unit units[256];                    /* 0x0000 */
    int count;                              /* 0x2C00 */
    unsigned short order[512];              /* 0x2C04 */
} PAR_UnitTable;

typedef struct PAR_State {
    char pad_0000[0x3C];
    PAR_UnitTable table;                    /* 0x003C */
    int field_3040;                         /* 0x3040 */
    int field_3044;                         /* 0x3044 */
    char pad_3048;
    unsigned char unsorted;                 /* 0x3049 */
} PAR_State;

/* The vertex formats of the scratch buffer. */
typedef struct VertexColorPos {
    unsigned int color;                     /* 0x00 */
    float x, y, z;                          /* 0x04 */
} VertexColorPos;

typedef struct VertexUVColorPosF {
    unsigned int uv;                        /* 0x00: u in the low half, v in the high half */
    unsigned int color;                     /* 0x04 */
    float x, y, z;                          /* 0x08 */
} VertexUVColorPosF;

typedef struct VertexUVFColorPosF {
    float u, v;                             /* 0x00 */
    unsigned int color;                     /* 0x08 */
    float x, y, z;                          /* 0x0C */
} VertexUVFColorPosF;

typedef struct VertexTexelScreen {
    unsigned short u, v;                    /* 0x00 */
    short x, y, z;                          /* 0x04 */
} VertexTexelScreen;

typedef struct VertexTexelColorScreen {
    unsigned int uv;                        /* 0x00: u in the low half, v in the high half */
    unsigned int color;                     /* 0x04 */
    short x, y, z;                          /* 0x08 */
    short pad_0E;
} VertexTexelColorScreen;

extern PAR_State D_L01_003223D0;
extern void *D_L01_00254FE8;
extern AglTexture *D_L01_00254FEC;
extern const APERGBA _12ApeRGBAConst$WHITE;
extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;

extern void func_L01_05F400(void);
extern void func_L01_05FA20(PAR_Unit *unit, PAR_Group *group);
extern const struct DRAW_RenderContext *DRAW_GetRenderContext__Fb(int offscreen);
extern int DRAW_GetVertexSize__F15DRAW_VertFormat(int format);
extern AglTexture *GetTextureID__14DrawObjManagerUi(unsigned int index);
extern int IsTextureHandleValid__14DrawObjManagerUi(struct DrawObjManager *self, unsigned int handle);
extern int IsUse3DDrawObjBaseOnMat__14DrawObjManagerUi(unsigned int material);
extern DrawObj *Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams(struct DrawObjManager *mgr, int *index, const DrawObj3DCreateParams *params);
extern DrawObj *Allocate2DDrawObj__14DrawObjManagerRiPC21DrawObj2DCreateParams(struct DrawObjManager *mgr, int *index, const DrawObj2DCreateParams *params);
extern void SetMaterial__7DrawObjUi11AgxCullMode(DrawObj *obj, unsigned int material, int cull);
extern float GetSafeZoneTopY__C14DrawObjManager(const struct DrawObjManager *self);
extern float GetSafeZoneLeftX__C14DrawObjManager(const struct DrawObjManager *self);
extern float GetSafeZoneWidth__C14DrawObjManager(const struct DrawObjManager *self);
extern float GetSafeZoneHeight__C14DrawObjManager(const struct DrawObjManager *self);

#define MANAGER _14DrawObjManager$s_singletonInstance.instance

/* Screen coordinates, from 480 by 272 pixels to the safe zone. */
#define SCREEN_X(v) ((v) / 480.0f * GetSafeZoneWidth__C14DrawObjManager(MANAGER) + GetSafeZoneLeftX__C14DrawObjManager(MANAGER))
#define SCREEN_Y(v) ((v) / 272.0f * GetSafeZoneHeight__C14DrawObjManager(MANAGER) + GetSafeZoneTopY__C14DrawObjManager(MANAGER))

static __inline__ int IsOffscreenLayer(int layer)
{
    return layer >= 0x14 && layer < 0x18;
}

/* The number of particle batches in a group. */
static __inline__ int CountBatches(const PAR_Group *group)
{
    const PAR_Group *batch;
    int count = 0;

    for (batch = group->next; batch != group; batch = batch->next)
        count++;
    return count;
}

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

static __inline__ void SetColor(APERGBA *c, unsigned int v)
{
    c->c[0] = v;
    c->c[1] = v >> 8;
    c->c[2] = v >> 16;
    c->c[3] = v >> 24;
}

static __inline__ unsigned int PackColor(const APERGBA *c)
{
    unsigned int color = c->c[0] << 16;

    color |= c->c[1] << 8;
    color |= c->c[2];
    color |= c->c[3] << 24;
    return color;
}

/* Texture coordinates packed in one word: u in the low half. */
static __inline__ unsigned int PackedU(unsigned int uv) { return uv & 0xFFFF; }

static __inline__ unsigned int PackedV(unsigned int uv) { return (uv >> 16) & 0xFFFF; }

/* The primitive of a draw object, from the one named by a material. */
static __inline__ void SetPrimitive(DrawObj *obj, int prim)
{
    obj->flags.f2 = 0;
    switch (prim) {
    default:
        obj->prim = 3;
        break;
    case 0:
        obj->prim = 4;
        break;
    case 1:
        obj->prim = 5;
        break;
    case 2:
        obj->prim = 3;
        obj->flags.f2 = 1;
        break;
    case 3:
        obj->prim = 0;
        break;
    }
}

void PAR_UpdateAndTesselate__F10DRAW_LayerT0b(int first, int last, int offscreen)
{
    PAR_UpdateAndTesselateContext contexts[2];
    PAR_UnitTable *table;
    unsigned short *order;
    unsigned short *end;
    int i;

    if (D_L01_003223D0.unsorted)
        func_L01_05F400();
    for (i = 0; i < 2; i++)
        contexts[i].render = DRAW_GetRenderContext__Fb(i != 0);

    table = &D_L01_003223D0.table;
    order = table->order;
    end = order + table->count;
    for (; order != end; order++) {
        PAR_Unit *unit = &table->units[*order];
        PAR_Group *group = &unit->groups;
        int layer, format;
        int below, above;
        TesselateFunc tesselate;
        PAR_UpdateAndTesselateContext *context;
        PAR_Group *stop;
        PAR_Group *next;

        if (group->next == group && group->outerNext == group)
            continue;
        layer = unit->material.bits.layer;
        below = layer < first;
        above = last < layer;
        if (above | below)
            continue;
        format = unit->material.bits.format;
        DRAW_GetVertexSize__F15DRAW_VertFormat(format);
        tesselate = unit->tesselate;
        context = &contexts[IsOffscreenLayer(layer)];
        stop = group;
        do {
            DrawObj *obj;
            int index;
            int count;

            next = group->outerNext;
            if (group->next != group) {
                D_L01_003223D0.field_3044 = 0;
                if (unit->material.word & 0xFFF00000) {
                    AglTexture *texture = GetTextureID__14DrawObjManagerUi(unit->material.bits.texture);

                    context->size.packed = texture->width;
                    context->size.s.height = texture->height;
                    context->size.s.width = texture->width;
                }
                CountBatches(group);
                count = tesselate(D_L01_00254FE8, 400, group, context);
                func_L01_05FA20(unit, group);
                if (!IsTextureHandleValid__14DrawObjManagerUi(MANAGER, unit->material.word) || count <= 0) {
                    group = next;
                    continue;
                }
                if (IsUse3DDrawObjBaseOnMat__14DrawObjManagerUi(unit->material.word)) {
                    DrawObj3DCreateParams params;

                    params.center = 0;
                    params.radius = 0.0f;
                    params.vertCount = count;
                    obj = Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams(MANAGER, &index, &params);
                    if (obj == 0) {
                        group = next;
                        continue;
                    }
                } else {
                    DrawObj2DCreateParams params;

                    params.vertCount = count;
                    obj = Allocate2DDrawObj__14DrawObjManagerRiPC21DrawObj2DCreateParams(MANAGER, &index, &params);
                    if (obj == 0) {
                        group = next;
                        continue;
                    }
                }
                SetMaterial__7DrawObjUi11AgxCullMode(obj, unit->material.word, 2);
                obj->material = D_L01_00254FEC;
                SetPrimitive(obj, unit->material.bits.prim);
                switch (format) {
                case 0:
                    break;
                case 1: {
                    DrawVert *out = obj->verts;
                    const VertexColorPos *in = D_L01_00254FE8;
                    int n;

                    for (n = 0; n < count; in++, out++, n++) {
                        SetColor(&out->color, in->color);
                        SetPos(out, in->x, in->y, in->z);
                    }
                    break;
                }
                case 6: {
                    DrawVert *out = obj->verts;
                    const VertexUVColorPosF *in = D_L01_00254FE8;
                    int n;

                    for (n = 0; n < count; in++, out++, n++) {
                        SetColor(&out->color, in->color);
                        SetPos(out, in->x, in->y, in->z);
                        SetUV(out, (int)(in->uv & 0xFFFF) * (1.0f / 32767.0f), (int)(in->uv >> 16) * (1.0f / 32767.0f));
                    }
                    break;
                }
                case 7: {
                    DrawVert *out = obj->verts;
                    const VertexUVFColorPosF *in = D_L01_00254FE8;
                    int n;

                    for (n = 0; n < count; in++, out++, n++) {
                        SetColor(&out->color, in->color);
                        SetPos(out, in->x, in->y, in->z);
                        SetUV(out, in->u, in->v);
                    }
                    break;
                }
                case 9: {
                    const VertexTexelScreen *in = D_L01_00254FE8;
                    float width = context->size.s.width;
                    float height = context->size.s.height;
                    float scaleU = 1.0f / width;
                    float scaleV = 1.0f / height;
                    DrawVert *out = obj->verts;
                    int n;

                    for (n = 0; n < count; in++, out++, n++) {
                        float z = SCREEN_Y(in->z);

                        SetPos(out, SCREEN_X(in->x), SCREEN_Y(in->y), -z);
                        SetUV(out, in->u * scaleU, in->v * scaleV);
                        SetColor(&out->color, PackColor(&_12ApeRGBAConst$WHITE));
                    }
                    break;
                }
                case 10: {
                    const VertexTexelColorScreen *in = D_L01_00254FE8;
                    float width = context->size.s.width;
                    float height = context->size.s.height;
                    float scaleU = 1.0f / width;
                    float scaleV = 1.0f / height;
                    DrawVert *out = obj->verts;
                    int n;

                    for (n = 0; n < count; in++, out++, n++) {
                        float z = SCREEN_Y(in->z);

                        SetColor(&out->color, in->color);
                        SetPos(out, SCREEN_X(in->x), SCREEN_Y(in->y), -z);
                        SetUV(out, PackedU(in->uv) * scaleU, PackedV(in->uv) * scaleV);
                    }
                    break;
                }
                }
            }
            group = next;
        } while (next != stop);
    }
}
