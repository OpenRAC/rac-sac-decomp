/* DRAW_FormColoredSphere__FP21DRAW_VertexUVColorPosiiifUifUi -- 1052 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the triangle strip of a unit sphere, or of a band of it, between two
 * polar angles, with a colour that blends from the first row to the last. The rows
 * are joined by degenerate triangles.
 */

typedef struct DRAW_VertexUVColorPos {
    unsigned int uv;                        /* 0x00: two halves */
    unsigned int color;                     /* 0x04 */
    short x;                                /* 0x08 */
    short y;                                /* 0x0A */
    short z;                                /* 0x0C */
    short pad_0E;
} DRAW_VertexUVColorPos;

extern float cosf(float x);
extern float sqrtf(float x);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);

static __inline__ float Root(float value)
{
    return sqrtf(value);
}

#define SINE_COSINE(angle, sine, cosine) \
    { \
        (cosine) = cosf(angle); \
        (sine) = Root(1.0f - (cosine) * (cosine)); \
        if ((angle) < 0.0f) { \
            (sine) = -(sine); \
        } \
    }

/* Keeps the sine and cosine of a row and turns them to those of the next row. */
#define NEXT_ROW(topSin, topCos, sine, cosine, stepSin, stepCos) \
    { \
        float oldSin = (sine); \
        float oldCos = (cosine); \
        (topSin) = oldSin; \
        (topCos) = oldCos; \
        (cosine) = (stepCos) * oldCos - (stepSin) * oldSin; \
        (sine) = (stepCos) * oldSin + (stepSin) * oldCos; \
    }

/* Turns a point of the plane by the angle of the given sine and cosine. */
#define ROTATE(x, y, sine, cosine) \
    { \
        float oldX = (x); \
        (x) = (cosine) * oldX - (sine) * (y); \
        (y) = (cosine) * (y) + (sine) * oldX; \
    }

#define PUT_VERTEX(vertex, UV, COLOR, X, Y, Z) \
    do { \
        DRAW_VertexUVColorPos *out = (vertex); \
        out->uv = (UV); \
        out->color = (COLOR); \
        out->x = (X); \
        out->y = (Y); \
        out->z = (Z); \
    } while (0)

/* Writes the two ends of one segment of a row; the positions are in fractions of 32767. */
#define PUT_PAIR(vertex, UV0, C0, X0, Y0, Z0, UV1, C1, X1, Y1, Z1) \
    { \
        int x0 = (int)((X0) * 32767.0f); \
        int y0 = (int)((Y0) * 32767.0f); \
        int z0 = (int)((Z0) * 32767.0f); \
        int x1 = (int)((X1) * 32767.0f); \
        int y1 = (int)((Y1) * 32767.0f); \
        int z1 = (int)((Z1) * 32767.0f); \
        PUT_VERTEX(&(vertex)[0], UV0, C0, x0, y0, z0); \
        PUT_VERTEX(&(vertex)[1], UV1, C1, x1, y1, z1); \
    }

void DRAW_FormColoredSphere__FP21DRAW_VertexUVColorPosiiifUifUi(DRAW_VertexUVColorPos *vertices, int count, int rows, int columns, float startAngle, unsigned int startColor, float endAngle, unsigned int endColor)
{
    float rowScale = 1.0f / ((float)rows - 1.0f);
    float rowAngle = (endAngle - startAngle) * rowScale;
    float columnScale = 1.0f / (float)columns;
    float rowCos, rowSin;
    float columnAngle, columnSin, columnCos;
    float startSin, startCos;
    float sine, cosine;
    float blend;
    int columnUV, rowUV;
    unsigned int topUV, bottomUV;
    unsigned int topColor;
    DRAW_VertexUVColorPos *vertex;
    DRAW_VertexUVColorPos *end;

    SINE_COSINE(rowAngle, rowSin, rowCos);
    columnAngle = columnScale * 6.2831855f;
    SINE_COSINE(columnAngle, columnSin, columnCos);
    columnUV = 0x8000 / columns;
    rowUV = (0x8000 / (rows - 1)) << 16;
    topUV = 0;
    bottomUV = rowUV;
    SINE_COSINE(startAngle, startSin, startCos);
    sine = startSin;
    cosine = startCos;
    topColor = startColor;
    blend = rowScale;
    vertex = vertices;
    end = vertex + count;
    do {
        float topSin, topCos;
        float topX, topY, bottomX, bottomY;
        unsigned int bottomColor;
        int x0, z0, x1, z1;
        DRAW_VertexUVColorPos *rowEnd;

        bottomColor = COLOR_Lerp__FUiUif(startColor, endColor, blend);
        NEXT_ROW(topSin, topCos, sine, cosine, rowSin, rowCos);
        topX = topSin;
        topY = 0.0f;
        bottomX = sine;
        bottomY = 0.0f;
        rowEnd = vertex + columns * 2;
        do {
            PUT_PAIR(vertex, topUV, topColor, topX, topY, topCos, bottomUV, bottomColor, bottomX, bottomY, cosine);
            vertex += 2;
            ROTATE(topX, topY, columnSin, columnCos);
            ROTATE(bottomX, bottomY, columnSin, columnCos);
            topUV += columnUV;
            bottomUV += columnUV;
        } while (vertex != rowEnd);
        topUV = (topUV & 0xFFFF0000) | 0x8000;
        bottomUV = (bottomUV & 0xFFFF0000) | 0x8000;
        x0 = (int)(topSin * 32767.0f);
        z0 = (int)(topCos * 32767.0f);
        x1 = (int)(sine * 32767.0f);
        z1 = (int)(cosine * 32767.0f);
        PUT_VERTEX(&vertex[0], topUV, topColor, x0, 0, z0);
        PUT_VERTEX(&vertex[1], bottomUV, bottomColor, x1, 0, z1);
        vertex += 2;
        if (vertex != end) {
            PUT_VERTEX(vertex, bottomUV, bottomColor, x1, 0, z1);
            vertex++;
        }
        bottomUV &= 0xFFFF0000;
        topUV = bottomUV;
        bottomUV += rowUV;
        topColor = bottomColor;
        blend += rowScale;
    } while (vertex != end);
}
