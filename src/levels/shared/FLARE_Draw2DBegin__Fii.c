/* FLARE_Draw2DBegin__Fii -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the vertex buffer for the cards of some flares, six vertices for each card.
 * Returns the place to write them, or 0 when they do not fit.
 */

typedef struct DRAW_VertexUVColorPos {
    unsigned int uv;                /* 0x00 */
    unsigned int color;             /* 0x04 */
    short x, y, z;                  /* 0x08 */
    short pad_0E;
} DRAW_VertexUVColorPos;

extern void DRAW_AlignVertexBuffer__Fi(int alignment);
extern unsigned int DRAW_GetVertexBufferSpace__Fv(void);
extern void *DRAW_GetVertexBuffer__Fv(void);

DRAW_VertexUVColorPos *FLARE_Draw2DBegin__Fii(int clusters, int cards)
{
    int vertices = clusters * cards * 6;
    unsigned int size;

    DRAW_AlignVertexBuffer__Fi(4);
    size = vertices * sizeof(DRAW_VertexUVColorPos);
    if (DRAW_GetVertexBufferSpace__Fv() < size) {
        return 0;
    }
    return DRAW_GetVertexBuffer__Fv();
}
