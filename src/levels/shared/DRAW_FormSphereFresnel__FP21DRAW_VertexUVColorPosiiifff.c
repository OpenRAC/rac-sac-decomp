/* DRAW_FormSphereFresnel__FP21DRAW_VertexUVColorPosiiifff -- 1420 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the triangle strip of a unit sphere, or of a band of it, between two polar angles. The
 * colour is white and its opacity follows how the surface is turned from a viewer on the axis; it
 * is nothing at the first and at the last row. The rows are joined by degenerate triangles. As in
 * the retail code, the cosine of a row is copied twice when the next row starts, and the colours of
 * a row are worked out again for its last pair of vertices.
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

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Length(float x, float y, float z)
{
    return Sqrt(x * x + y * y + z * z);
}

static __inline__ unsigned int WhiteAlpha(float alpha)
{
    return ((int)alpha << 24) | 0xFFFFFF;
}

#define SINE_COSINE(angle, sine, cosine) \
    { \
        (cosine) = cosf(angle); \
        (sine) = Sqrt(1.0f - (cosine) * (cosine)); \
        if ((angle) < 0.0f) { \
            (sine) = -(sine); \
        } \
    }

/* How much a point of the unit sphere is turned away from a viewer on the axis: the fourth power
 * of one plus the cosine of the angle, inverted.
 */
#define FRESNEL(result, x, y, z, distance) \
    do { \
        float depth = (z) - (distance); \
        float length = Length((x), (y), depth); \
        float scale = 1.0f / length; \
        float facing = EeAbs(((x) * (x) + (y) * (y) + (z) * depth) * scale); \
        facing += 1.0f; \
        facing *= facing; \
        facing *= facing; \
        (result) = 1.0f / facing; \
    } while (0)

/* Keeps the sine and cosine of a row and turns them to those of the next row. */
#define NEXT_ROW(topSin, topCos, sine, cosine, stepSin, stepCos) \
    { \
        float oldCos = (cosine); \
        (topSin) = (sine); \
        (topCos) = (cosine); \
        (cosine) = (stepCos) * oldCos - (stepSin) * (topSin); \
        (sine) = (stepCos) * (topSin) + (stepSin) * oldCos; \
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
#define PUT_PAIR(vertex, UV0, COLOR0, X0, Y0, Z0, UV1, COLOR1, X1, Y1, Z1) \
    { \
        int x0 = (int)((X0) * 32767.0f); \
        int y0 = (int)((Y0) * 32767.0f); \
        int z0 = (int)((Z0) * 32767.0f); \
        int x1 = (int)((X1) * 32767.0f); \
        int y1 = (int)((Y1) * 32767.0f); \
        int z1 = (int)((Z1) * 32767.0f); \
        PUT_VERTEX(&(vertex)[0], UV0, COLOR0, x0, y0, z0); \
        PUT_VERTEX(&(vertex)[1], UV1, COLOR1, x1, y1, z1); \
    }

void DRAW_FormSphereFresnel__FP21DRAW_VertexUVColorPosiiifff(DRAW_VertexUVColorPos *vertices, int count, int rows, int columns, float startAngle, float endAngle, float distance)
{
    float rowScale = 1.0f / ((float)rows - 1.0f);
    float rowAngle = (endAngle - startAngle) * rowScale;
    float columnScale = 1.0f / (float)columns;
    float rowCos, rowSin;
    float columnAngle, columnSin, columnCos;
    float startSin, startCos;
    float sine, cosine;
    float topLimit;
    float bottomFresnel;
    int columnUV, rowUV;
    unsigned int topUV, bottomUV;
    DRAW_VertexUVColorPos *vertex;
    DRAW_VertexUVColorPos *end;
    DRAW_VertexUVColorPos *lastRow;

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
    topLimit = 0.0f;
    FRESNEL(bottomFresnel, sine, 0.0f, cosine, distance);
    vertex = vertices;
    end = vertex + count;
    lastRow = end - (columns + 1) * 2;
    do {
        float topSin, topCos;
        float topX, topY, bottomX, bottomY;
        float topFresnel;
        float bottomLimit;
        unsigned int topColor, bottomColor;
        unsigned int lastTopColor, lastBottomColor;
        int x0, z0, x1, z1;
        DRAW_VertexUVColorPos *rowEnd;

        NEXT_ROW(topSin, topCos, sine, cosine, rowSin, rowCos);
        topFresnel = bottomFresnel;
        FRESNEL(bottomFresnel, sine, 0.0f, cosine, distance);
        topX = topSin;
        topY = 0.0f;
        bottomX = sine;
        bottomY = 0.0f;
        bottomLimit = 255.0f;
        if (vertex == lastRow) {
            bottomLimit = 0.0f;
        }
        rowEnd = vertex + columns * 2;
        topColor = WhiteAlpha(topLimit * topFresnel);
        bottomColor = WhiteAlpha(bottomLimit * bottomFresnel);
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
        lastTopColor = WhiteAlpha(topLimit * topFresnel);
        x1 = (int)(sine * 32767.0f);
        z1 = (int)(cosine * 32767.0f);
        lastBottomColor = WhiteAlpha(bottomLimit * bottomFresnel);
        PUT_VERTEX(&vertex[0], topUV, lastTopColor, x0, 0, z0);
        PUT_VERTEX(&vertex[1], bottomUV, lastBottomColor, x1, 0, z1);
        vertex += 2;
        if (vertex != end) {
            PUT_VERTEX(vertex, bottomUV, lastBottomColor, x1, 0, z1);
            vertex++;
        }
        bottomUV &= 0xFFFF0000;
        topUV = bottomUV;
        bottomUV += rowUV;
        topLimit = 255.0f;
    } while (vertex != end);
}
