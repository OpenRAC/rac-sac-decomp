/* DRAW_FormGridQuarterUV__FP16DRAW_VertexUVPosiii -- 540 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills a triangle strip grid that covers the whole signed range of the positions.
 * The texture coordinates run up to the middle of the grid and back down again, so
 * a quarter of a picture is mirrored over it. The strip goes to the right in one
 * row and to the left in the next one. The second parameter is not used.
 *
 * The retail code converts the height of a row to an unsigned number also when it
 * is negative, which C does not define.
 */

typedef struct DRAW_VertexUVPos {
    short u, v;     /* 0x00 */
    short x, y, z;  /* 0x04 */
} DRAW_VertexUVPos;

#define SET_VERTEX(p, u_, v_, x_, y_) \
    do {                              \
        (p)->u = (u_);                \
        (p)->v = (v_);                \
        (p)->x = (x_);                \
        (p)->y = (y_);                \
        (p)->z = 0;                   \
    } while (0)

void DRAW_FormGridQuarterUV__FP16DRAW_VertexUVPosiii(DRAW_VertexUVPos *vertex, int unused, int columns, int rows)
{
    int middleColumn = columns / 2;
    int middleRow = rows / 2;
    int stepU = (int)(16.0f / middleColumn);
    int stepV = (int)(16.0f / middleRow);
    float stepX = 65534.0f / columns;
    float stepY = 65534.0f / rows;
    float x = -32767.0f;
    float y = 32767.0f;
    unsigned int top = 32767;
    int u = 0;
    int v = 0;
    int row, column;

    for (row = 0; row < rows; row++) {
        float nextY = y - stepY;
        int bottom = (int)nextY;
        int nextV;

        if (row == middleRow)
            stepV = -stepV;
        nextV = v + stepV;
        for (column = 0; column <= columns; column++) {
            DRAW_VertexUVPos *lower = vertex + 1;
            int left = (int)x;

            if (column == middleColumn)
                stepU = -stepU;
            SET_VERTEX(vertex, u, v, left, top);
            SET_VERTEX(lower, u, nextV, left, bottom);
            x += stepX;
            u += stepU;
            vertex += 2;
        }
        y = nextY;
        stepU = -stepU;
        u += stepU;
        top = (unsigned int)y;
        stepX = -stepX;
        x += stepX;
        v = nextV;
    }
}
