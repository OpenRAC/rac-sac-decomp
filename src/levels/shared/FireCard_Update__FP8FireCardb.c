/* FireCard_Update__FP8FireCardb -- 500 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances one fire card: fades it towards its target opacity, scrolls its texture,
 * keeps it attached to its moby and draws it. A card that faded out is removed.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    float matrix[12];       /* 0x00 */
    VEC3 pos;               /* 0x30 */
} Moby;

typedef struct FireCard {
    VEC3 start;             /* 0x00 */
    VEC3 end;               /* 0x0C */
    VEC3 offset;            /* 0x18 */
    float width;            /* 0x24 */
    int unk_28;             /* 0x28 */
    Moby *moby;             /* 0x2C */
    unsigned int color;     /* 0x30 */
    int age;                /* 0x34 */
    int lifetime;           /* 0x38 */
    float fadeIn;           /* 0x3C */
    float fadeOut;          /* 0x40 */
    float alpha;            /* 0x44 */
    float targetAlpha;      /* 0x48 */
    unsigned char scroll;   /* 0x4C */
    unsigned char scrollSpeed; /* 0x4D */
    unsigned char attached; /* 0x4E */
} FireCard;

extern int D_L03_0035068C;

extern void func_L03_148DE8(FireCard *card);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const void *matrix, const VEC3 *v);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void DRAW_DrawLine__FPC4VEC3fUiUiT0fUiUiUi(const VEC3 *start, float startWidth, unsigned int startColor, unsigned int startV, const VEC3 *end, float endWidth, unsigned int endColor, unsigned int endV, unsigned int material);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void FireCard_Update__FP8FireCardb(FireCard *self, int additive)
{
    unsigned int material;
    unsigned int v;
    unsigned int endV;

    if (++self->age == self->lifetime) {
        self->targetAlpha = 0.0f;
    }

    if (self->alpha < self->targetAlpha) {
        self->alpha += self->fadeIn;
        if (self->alpha > self->targetAlpha) {
            self->alpha = self->targetAlpha;
        }
        self->color = (self->color & 0xFFFFFF) | ((unsigned int)self->alpha << 24);
    } else if (self->alpha > self->targetAlpha) {
        self->alpha += self->fadeOut;
        if (self->alpha <= 0.0f) {
            func_L03_148DE8(self);
            return;
        }
        self->color = (self->color & 0xFFFFFF) | ((unsigned int)self->alpha << 24);
    }

    self->scroll -= self->scrollSpeed;
    if (self->attached) {
        CopyVec3(&self->start, &self->moby->pos);
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&self->end, self->moby, &self->offset);
    }

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, D_L03_0035068C, 0, 0, 1, 0, 0, additive ? 1 : 3, 10, 0);
    v = self->scroll << 7;
    endV = (float)v + 16.0f;
    DRAW_DrawLine__FPC4VEC3fUiUiT0fUiUiUi(&self->start, self->width, self->color, v, &self->end, self->width, self->color & 0xFFFFFF, endV, material);
}
