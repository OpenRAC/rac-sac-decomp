/* DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a 2D card through DRAW_Draw2DCard and, when a handle comes back,
 * writes the four UV-related float pairs of the card's vertex data. The
 * handle is returned unchanged.
 */

typedef struct DRAW_RenderContext DRAW_RenderContext;
typedef struct DRAW_Card DRAW_Card;
typedef struct DRAW_CardData DRAW_CardData;
typedef struct VEC3 VEC3;

struct DRAW_Card {
    DRAW_CardData *data;  /* 0x00 */
};

struct CardVert {
    float u;                     /* 0x00 */
    float v;                     /* 0x04 */
    unsigned char pad_08[0x18];  /* 0x08 */
};

struct DRAW_CardData {
    unsigned char pad_00[0x10];  /* 0x00 */
    struct CardVert verts[6];    /* 0x10 */
};

static __inline__ void SetUV(DRAW_Card *card, int i, float u, float v)
{
    struct CardVert *vert = &card->data->verts[i];

    vert->u = u;
    vert->v = v;
}

extern DRAW_Card *DRAW_Draw2DCard__FPC4VEC3UiffUiif(const VEC3 *pos, unsigned int a, float fa, float fb, unsigned int b, int c, float fc);

DRAW_Card *DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(DRAW_RenderContext *ctx, const VEC3 *pos, unsigned int a, float fa, float fb, unsigned int b, int c, float fc, float fd, float fe, float ff)
{
    DRAW_Card *card;

    card = DRAW_Draw2DCard__FPC4VEC3UiffUiif(pos, a, fa, fb, b, c, 0.0f);
    if (card == 0) {
        return 0;
    }
    SetUV(card, 1, fc, ff);
    SetUV(card, 0, fd, ff);
    SetUV(card, 2, fc, fe);
    SetUV(card, 5, fd, ff);
    SetUV(card, 4, fd, fe);
    SetUV(card, 3, fc, fe);
    return card;
}
