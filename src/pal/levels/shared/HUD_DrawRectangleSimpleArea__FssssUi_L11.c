/* HUD_DrawRectangleSimpleArea__FssssUi -- 664 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Queues a flat-coloured 4-vertex screen rectangle spanning the given corners.
 *
 * Adapted from OpenRAC/rac-sac-decomp HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AVec2 {
    float x;                    /* 0x0 */
    float y;                    /* 0x4 */
} AVec2;

typedef union AVec3 {
    u128 q;
    struct {
        float x;                /* 0x0 */
        float y;                /* 0x4 */
        float z;                /* 0x8 */
        float w;                /* 0xC */
    } f;
} AVec3;

typedef struct ApeRGBA {
    unsigned char r;            /* 0x0 */
    unsigned char g;            /* 0x1 */
    unsigned char b;            /* 0x2 */
    unsigned char a;            /* 0x3 */
} ApeRGBA;

typedef struct DrawVert {
    AVec3 pos;                  /* 0x00 */
    AVec2 uv;                   /* 0x10 */
    ApeRGBA color;              /* 0x18 */
    char pad_1C[4];
} DrawVert;

typedef struct DrawObj {
    DrawVert *verts;            /* 0x00 */
    char pad_04[4];
    ApeRGBA color;              /* 0x08 */
    int texHandle;              /* 0x0C */
    char pad_10[4];
    short numVerts;             /* 0x14 */
    char pad_16[8];
    unsigned char primType;     /* 0x1E */
    char pad_1F[1];
    unsigned int active : 1;    /* 0x20 */
    unsigned int flag1 : 1;
    unsigned int flag2 : 1;
} DrawObj;

typedef struct DrawObjManager {
    char pad_00000[0x22ACC];
    int defaultTexHandle;       /* 0x22ACC */
    char pad_22AD0[0x68];
    unsigned char dirty;        /* 0x22B38 */
} DrawObjManager;

struct DrawObj2DCreateParams;

extern DrawObjManager *_14DrawObjManager$s_singletonInstance;
extern int g_HudLastRenderStateDirty;
extern int g_HudLastRenderState;
extern const u128 _10AVec3Const$ZERO;
extern const AVec2 _10AVec2Const$ZERO;
extern const ApeRGBA _12ApeRGBAConst$WHITE;

extern DrawObj *Allocate2DDrawObj__14DrawObjManagerRiPC21DrawObj2DCreateParams(DrawObjManager *self, int *index,
                                                                              const struct DrawObj2DCreateParams *params);
extern DrawVert *AllocateNVert__14DrawObjManagerib(DrawObjManager *self, int count, int flag);
extern DrawVert *GetVert__C7DrawObji(const DrawObj *self, int i);

static inline void AVec2_Assign(AVec2 *self, const AVec2 *other)
{
    self->x = other->x;
    self->y = other->y;
}

static inline void DrawVert_Init(DrawVert *self)
{
    self->pos.q = _10AVec3Const$ZERO;
    AVec2_Assign(&self->uv, &_10AVec2Const$ZERO);
    self->color = _12ApeRGBAConst$WHITE;
}

static inline void DrawVert_Assign(DrawVert *self, const DrawVert *other)
{
    self->pos.q = other->pos.q;
    AVec2_Assign(&self->uv, &other->uv);
    self->color = other->color;
}

static inline void AVec3_Set(AVec3 *self, float x, float y, float z)
{
    self->f.x = x;
    self->f.y = y;
    self->f.z = z;
}

static inline void ApeRGBA_SetU32(ApeRGBA *self, unsigned int c)
{
    self->r = c;
    self->g = c >> 8;
    self->b = c >> 16;
    self->a = c >> 24;
}

DrawObj *HUD_DrawRectangleSimpleArea__FssssUi(short x0, short y0, short x1, short y1, unsigned int color)
{
    int index;
    DrawObj *obj;
    DrawVert *verts;
    DrawVert *v;
    int i;
    int numVerts = 4;

    _14DrawObjManager$s_singletonInstance->dirty = 1;

    if (!(g_HudLastRenderStateDirty & 4) || (g_HudLastRenderState & 4)) {
        g_HudLastRenderStateDirty |= 4;
        g_HudLastRenderState &= ~4U;
    }

    obj = Allocate2DDrawObj__14DrawObjManagerRiPC21DrawObj2DCreateParams(_14DrawObjManager$s_singletonInstance,
                                                                         &index, 0);
    if (!obj)
        return 0;

    verts = AllocateNVert__14DrawObjManagerib(_14DrawObjManager$s_singletonInstance, numVerts, obj->flag1);
    if (!obj->verts)
        obj->verts = verts;
    if (verts) {
        obj->numVerts = numVerts;
        i = 0;
        do {
            DrawVert tmp;
            DrawVert *dst = GetVert__C7DrawObji(obj, i);
            DrawVert_Init(&tmp);
            DrawVert_Assign(dst, &tmp);
        } while (++i < numVerts);
    }
    if (!verts)
        return 0;

    obj->active = 1;
    ApeRGBA_SetU32(&obj->color, color);
    obj->texHandle = _14DrawObjManager$s_singletonInstance->defaultTexHandle;
    obj->primType = 4;
    obj->flag2 = 0;

    v = obj->verts;
    AVec3_Set(&v[0].pos, x0, y0, 0.0f);
    AVec3_Set(&v[1].pos, x0, y1, 0.0f);
    AVec3_Set(&v[2].pos, x1, y0, 0.0f);
    AVec3_Set(&v[3].pos, x1, y1, 0.0f);
    return obj;
}
