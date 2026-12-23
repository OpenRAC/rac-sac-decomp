/* CheapSmoke_Update__FP15CheapSmoke_Card -- 484 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ages one smoke card: fades it in and out, restarts it when it has faded away,
 * keeps it on its owner and draws it as a textured line.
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
    VEC4 row[3];                    /* 0x00 */
    VEC3 pos;                       /* 0x30 */
    float w;                        /* 0x3C */
} MATRIX4;

typedef struct CheapSmokeConfig {
    char pad_00[0x34];
    unsigned int numCards;          /* 0x34 */
} CheapSmokeConfig;

typedef struct CheapSmoke_Card {
    VEC3 start;                     /* 0x00 */
    VEC3 end;                       /* 0x0C */
    VEC3 localOffset;               /* 0x18 */
    VEC3 origin;                    /* 0x24 */
    VEC3 offset;                    /* 0x30 */
    float width;                    /* 0x3C */
    const CheapSmokeConfig *config; /* 0x40 */
    const MATRIX4 *matrix;          /* 0x44 */
    unsigned int color;             /* 0x48 */
    int age;                        /* 0x4C */
    int fadeOutAge;                 /* 0x50 */
    float fadeInStep;               /* 0x54 */
    float fadeOutStep;              /* 0x58 */
    float alpha;                    /* 0x5C */
    float targetAlpha;              /* 0x60 */
    unsigned char scroll;           /* 0x64 */
    unsigned char scrollSpeed;      /* 0x65 */
    unsigned char attached;         /* 0x66 */
    unsigned int fadeColor;         /* 0x68 */
    char pad_6C[4];
} CheapSmoke_Card;

/* Starts the life of a card over. */
extern void func_L01_1387D0(CheapSmoke_Card *card);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

extern int D_L01_0032590C;          /* smoke texture */

extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *matrix, const VEC3 *in);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern void DRAW_DrawLine__FPC4VEC3fUiUiT0fUiUiUi(
    const VEC3 *start, float startWidth, unsigned int startColor, unsigned int startV,
    const VEC3 *end, float endWidth, unsigned int endColor, unsigned int endV, unsigned int material);

static __inline__ void SetFadeAlpha(CheapSmoke_Card *card)
{
    card->fadeColor = (card->fadeColor & 0xFFFFFF) | ((unsigned int)card->alpha << 24);
}

void CheapSmoke_Update__FP15CheapSmoke_Card(CheapSmoke_Card *self)
{
    unsigned int material;
    unsigned int startV;
    unsigned int endV;

    self->age++;
    if (self->age == self->fadeOutAge)
        self->targetAlpha = 0.0f;

    if (self->alpha < self->targetAlpha) {
        self->alpha += self->fadeInStep;
        if (self->alpha > self->targetAlpha)
            self->alpha = self->targetAlpha;
        SetFadeAlpha(self);
    } else if (self->alpha > self->targetAlpha) {
        self->alpha += self->fadeOutStep;
        if (self->alpha <= 0.0f) {
            func_L01_1387D0(self);
            return;
        }
        SetFadeAlpha(self);
    }

    self->scroll -= self->scrollSpeed;
    if (self->attached) {
        CopyVec3(&self->origin, &self->matrix->pos);
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&self->offset, self->matrix, &self->localOffset);
    }

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        16, D_L01_0032590C, 0, 0, 1, 0, 0, 1, 10, 0);
    startV = self->scroll << 7;
    endV = startV + 16.0f;
    DRAW_DrawLine__FPC4VEC3fUiUiT0fUiUiUi(&self->start, self->width, self->color, startV,
                                          &self->end, self->width, self->color & 0xFFFFFF,
                                          endV, material);
}
