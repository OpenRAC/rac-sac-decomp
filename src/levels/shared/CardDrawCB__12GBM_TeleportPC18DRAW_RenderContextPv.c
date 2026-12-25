/* CardDrawCB__12GBM_TeleportPC18DRAW_RenderContextPv -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the teleport flash as a flat card a little above the bot. The draw object
 * that the drawing call returns is not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x4C - 0x40];
    void *object;               /* 0x4C */
    char pad_50[0x64 - 0x50];
    unsigned int flags;         /* 0x64 */
} Moby;

typedef struct TeleportData {
    float time;                 /* 0x00 */
    float height;               /* 0x04 */
    float width;                /* 0x08 */
    int phase;                  /* 0x0C */
    float startY;               /* 0x10 */
} TeleportData;

typedef struct StateMachine {
    char pad_00[0x0C];
    TeleportData *data;              /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct GBM_Teleport {
    char pad_00[0x04];
    StateMachine *machine;      /* 0x04 */
} GBM_Teleport;

typedef struct DRAW_RenderContext DRAW_RenderContext;
typedef struct DrawObj DrawObj;

extern int D_L20_002B528C;
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern DrawObj *DRAW_Draw2DCard__FPC18DRAW_RenderContextPC4VEC3UiffUiif(
    const DRAW_RenderContext *context, const VEC3 *pos, unsigned int material, float width,
    float height, unsigned int color, int flags, float angle);

static __inline__ void CopyVec(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void CardDrawCB__12GBM_TeleportPC18DRAW_RenderContextPv(const DRAW_RenderContext *context, void *user)
{
    GBM_Teleport *self = user;
    TeleportData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    float height = data->height;
    float width = data->width;
    unsigned int material;
    VEC3 pos;

    CopyVec(&pos, &moby->pos);
    pos.y += 0.3f;
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        11, D_L20_002B528C, 0, 0, 1, 1, 1, 3, 0, 0);
    DRAW_Draw2DCard__FPC18DRAW_RenderContextPC4VEC3UiffUiif(
        context, &pos, material, width, height, 0xFFFF3333, 0, 0.0f);
}
