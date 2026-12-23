/* HUD_DrawLine__FssssUiUi -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues a flat-coloured line between two screen points with the given material.
 */

typedef struct ApeRGBA {
    unsigned char r;            /* 0x0 */
    unsigned char g;            /* 0x1 */
    unsigned char b;            /* 0x2 */
    unsigned char a;            /* 0x3 */
} ApeRGBA;

typedef struct DrawVert {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    char pad_0C[0x14];
} DrawVert;

typedef struct DrawObj {
    DrawVert *verts;            /* 0x00 */
    char pad_04[4];
    ApeRGBA color;              /* 0x08 */
    char pad_0C[0x12];
    unsigned char primType;     /* 0x1E */
    char pad_1F[1];
    int flags;                  /* 0x20 */
} DrawObj;

typedef struct DrawObj2DCreateParams {
    unsigned int nVerts;        /* 0x0 */
} DrawObj2DCreateParams;

typedef struct DrawObjManager DrawObjManager;

extern DrawObjManager *_14DrawObjManager$s_singletonInstance;
extern DrawObj *Allocate2DDrawObj__14DrawObjManagerRiPC21DrawObj2DCreateParams(DrawObjManager *self, int *index,
                                                                              const DrawObj2DCreateParams *params);
extern void SetMaterial__7DrawObjUi11AgxCullMode(DrawObj *self, unsigned int material, int cull);

static __inline__ void SetVert(DrawVert *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void SetColor(ApeRGBA *self, unsigned int c)
{
    self->r = c;
    self->g = c >> 8;
    self->b = c >> 16;
    self->a = c >> 24;
}

static __inline__ void InitParams(DrawObj2DCreateParams *self, unsigned int nVerts)
{
    self->nVerts = nVerts;
}

void HUD_DrawLine__FssssUiUi(short x0, short y0, short x1, short y1, unsigned int color, unsigned int material)
{
    DrawObj2DCreateParams params;
    int index;
    DrawObj *obj;

    InitParams(&params, 2);
    obj = Allocate2DDrawObj__14DrawObjManagerRiPC21DrawObj2DCreateParams(_14DrawObjManager$s_singletonInstance,
                                                                         &index, &params);
    if (obj) {
        SetMaterial__7DrawObjUi11AgxCullMode(obj, material, 2);
        obj->flags |= 1;
        SetColor(&obj->color, color);
        obj->primType = 1;
        obj->flags &= ~4;
        SetVert(&obj->verts[0], x0, y0, 1.0f);
        SetVert(&obj->verts[1], x1, y1, 1.0f);
    }
}
