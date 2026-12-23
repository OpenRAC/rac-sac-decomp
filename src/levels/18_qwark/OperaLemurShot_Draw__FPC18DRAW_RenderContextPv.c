/* OperaLemurShot_Draw__FPC18DRAW_RenderContextPv -- 528 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the lemurs' shot: places its twenty blobs in the world, sorts them by depth and
 * draws each as a rotated card.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x30];
    float scale;                    /* 0x70 */
} Moby;

struct DRAW_RenderContext;

extern int D_L18_002C3FB0;
extern VEC3 D_L18_0034D3A0[20];
extern float D_L18_0034D490[20];
extern float D_L18_0034D4E0[20];
extern unsigned int D_L18_0034D530[20];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern void DRAW_Draw2DRotatedCard__FPC4VEC3UiffUiffi(const VEC3 *pos, unsigned int material,
                                                     float width, float height, unsigned int color,
                                                     float sine, float cosine, int flag);
extern int OperaLemur_ComparePoo__FPCvT0(const void *a, const void *b);
extern void qsort(void *base, unsigned int count, unsigned int width,
                  int (*compare)(const void *, const void *));

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void TransformPoint(VEC3 *out, const MATRIX4 *m, const VEC3 *v)
{
    AddScaled(out, (const VEC3 *)&m->row[3], &m->row[0], v->x);
    AddScaled(out, out, &m->row[1], v->y);
    AddScaled(out, out, &m->row[2], v->z);
}

void OperaLemurShot_Draw__FPC18DRAW_RenderContextPv(const struct DRAW_RenderContext *context,
                                                    void *data)
{
    const Moby *self = data;
    VEC3 points[20];
    unsigned int material;
    unsigned int i;
    float size;

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        16, D_L18_002C3FB0, 0, 0, 1, 1, 0, 1, 10, 0);
    for (i = 0; i < 20; i++) {
        VEC3 local;

        Scale(&local, &D_L18_0034D3A0[i], self->scale);
        TransformPoint(&points[i], &self->matrix, &local);
    }
    qsort(points, 20, sizeof(VEC3), OperaLemur_ComparePoo__FPCvT0);
    size = self->scale * 0.75f;
    for (i = 0; i < 20; i++)
        DRAW_Draw2DRotatedCard__FPC4VEC3UiffUiffi(&points[i], material, size, size,
                                                 D_L18_0034D530[i], D_L18_0034D4E0[i],
                                                 D_L18_0034D490[i], 0);
}
