/* DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a rotated 2D card and, when one could be made, writes the texture
 * coordinates of its six vertices. Returns the card.
 */

typedef struct DRAW_RenderContext DRAW_RenderContext;
typedef struct VEC3 VEC3;

typedef struct CardVert {
    float u;                        /* 0x00 */
    float v;                        /* 0x04 */
    char pad_08[0x18];
} CardVert;

typedef struct DRAW_CardData {
    char pad_00[0x10];
    CardVert verts[6];              /* 0x10 */
} DRAW_CardData;

typedef struct DRAW_Card {
    DRAW_CardData *data;            /* 0x00 */
} DRAW_Card;

extern DRAW_Card *DRAW_Draw2DRotatedCard__FPC18DRAW_RenderContextPC4VEC3UiffUiffi(const DRAW_RenderContext *context, const VEC3 *pos, unsigned int material, float width, float height, unsigned int color, float angle, float depth, int flags);

static __inline__ void SetUV(DRAW_Card *card, int i, float u, float v)
{
    CardVert *vert = &card->data->verts[i];

    vert->u = u;
    vert->v = v;
}

DRAW_Card *DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const DRAW_RenderContext *context, const VEC3 *pos, unsigned int material, float width, float height, unsigned int color, float angle, float depth, int flags, float u0, float u1, float v0, float v1)
{
    DRAW_Card *card = DRAW_Draw2DRotatedCard__FPC18DRAW_RenderContextPC4VEC3UiffUiffi(context, pos, material, width, height, color, angle, depth, flags);

    if (card == 0) {
        return 0;
    }
    SetUV(card, 1, u0, v0);
    SetUV(card, 0, u1, v0);
    SetUV(card, 2, u0, v1);
    SetUV(card, 5, u1, v0);
    SetUV(card, 4, u1, v1);
    SetUV(card, 3, u0, v1);
    return card;
}
