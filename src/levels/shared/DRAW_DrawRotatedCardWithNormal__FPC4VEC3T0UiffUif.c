/* DRAW_DrawRotatedCardWithNormal__FPC4VEC3T0UiffUif -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a card with a normal, then pre-multiplies the card's matrix by a Z
 * rotation of the negated final angle. Returns the card, or null when the
 * card draw failed.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct AMtx {
    float m[4][4];
} AMtx;

typedef struct DRAW_Card {
    char pad_00[0x18];
    AMtx *mtx_18;       /* +0x18 */
} DRAW_Card;

extern DRAW_Card *DRAW_DrawCardWithNormal__FPC4VEC3T0UiffUi(const VEC3 *a, const VEC3 *b, unsigned int c, float d, float e, unsigned int f);
extern void CreateZRot__4AMtxf(AMtx *self, float angle);
extern void PreMul__4AMtxRC4AMtx(AMtx *self, const AMtx *m);

DRAW_Card *DRAW_DrawRotatedCardWithNormal__FPC4VEC3T0UiffUif(const VEC3 *a, const VEC3 *b, unsigned int c, float d, float e, unsigned int f, float g)
{
    AMtx rot;
    DRAW_Card *card;

    card = DRAW_DrawCardWithNormal__FPC4VEC3T0UiffUi(a, b, c, d, e, f);
    if (card == 0) {
        return 0;
    }
    CreateZRot__4AMtxf(&rot, -g);
    PreMul__4AMtxRC4AMtx(card->mtx_18, &rot);
    return card;
}
