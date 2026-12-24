/* DRAW_FormSphere__FP16DRAW_VertexUVPosiiiff -- 948 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the triangle strip of a unit sphere, or of a band of it, between two polar angles. The
 * rows are joined by degenerate triangles. As in the retail code, the sine and cosine of a row are
 * copied twice when the next row starts.
 */

typedef struct DRAW_VertexUVPos {
    unsigned short u;                       /* 0x00 */
    unsigned short v;                       /* 0x02 */
    short x;                                /* 0x04 */
    short y;                                /* 0x06 */
    short z;                                /* 0x08 */
} DRAW_VertexUVPos;

extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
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

#define PUT_VERTEX(vertex, U, V, X, Y, Z) \
    do { \
        DRAW_VertexUVPos *out = (vertex); \
        out->u = (U); \
        out->v = (V); \
        out->x = (X); \
        out->y = (Y); \
        out->z = (Z); \
    } while (0)

/* Writes the two ends of one segment of a row; the positions are in fractions of 32767. */
#define PUT_PAIR(vertex, U, V0, X0, Y0, Z0, V1, X1, Y1, Z1) \
    { \
        int x0 = (int)((X0) * 32767.0f); \
        int y0 = (int)((Y0) * 32767.0f); \
        int z0 = (int)((Z0) * 32767.0f); \
        int x1 = (int)((X1) * 32767.0f); \
        int y1 = (int)((Y1) * 32767.0f); \
        int z1 = (int)((Z1) * 32767.0f); \
        PUT_VERTEX(&(vertex)[0], U, V0, x0, y0, z0); \
        PUT_VERTEX(&(vertex)[1], U, V1, x1, y1, z1); \
    }

void DRAW_FormSphere__FP16DRAW_VertexUVPosiiiff(DRAW_VertexUVPos *vertices, int count, int rows, int columns, float startAngle, float endAngle)
{
    float rowAngle = (endAngle - startAngle) * (1.0f / ((float)rows - 1.0f));
    float columnScale = 1.0f / (float)columns;
    float rowSin, rowCos;
    float columnAngle, columnSin, columnCos;
    float startSin, startCos;
    float sine, cosine;
    int rowV, columnU;
    int v;
    DRAW_VertexUVPos *vertex;
    DRAW_VertexUVPos *end;

    rowCos = cosf(rowAngle);
    rowSin = SineOf(rowAngle, rowCos);
    columnAngle = columnScale * 6.2831855f;
    columnCos = cosf(columnAngle);
    columnSin = SineOf(columnAngle, columnCos);
    columnU = 0x8000 / columns;
    rowV = 0x8000 / (rows - 1);
    v = 0;
    startCos = cosf(startAngle);
    startSin = SineOf(startAngle, startCos);
    sine = startSin;
    cosine = startCos;
    vertex = vertices;
    end = vertex + count;
    do {
        float topSin, topCos;
        float topX, topY, bottomX, bottomY;
        int x0, z0, x1, z1;
        int nextV, u;
        DRAW_VertexUVPos *rowEnd;

        NEXT_ROW(topSin, topCos, sine, cosine, rowSin, rowCos);
        topX = topSin;
        topY = 0.0f;
        bottomX = sine;
        bottomY = 0.0f;
        u = 0;
        nextV = v + rowV;
        rowEnd = vertex + columns * 2;
        do {
            PUT_PAIR(vertex, u, v, topX, topY, topCos, nextV, bottomX, bottomY, cosine);
            vertex += 2;
            ROTATE(topX, topY, columnSin, columnCos);
            ROTATE(bottomX, bottomY, columnSin, columnCos);
            u += columnU;
        } while (vertex != rowEnd);
        x0 = (int)(topSin * 32767.0f);
        z0 = (int)(topCos * 32767.0f);
        x1 = (int)(sine * 32767.0f);
        z1 = (int)(cosine * 32767.0f);
        PUT_VERTEX(&vertex[0], 0x8000, v, x0, 0, z0);
        PUT_VERTEX(&vertex[1], 0x8000, nextV, x1, 0, z1);
        vertex += 2;
        if (vertex != end) {
            PUT_VERTEX(vertex, 0x8000, nextV, x1, 0, z1);
            vertex++;
        }
        v = nextV;
    } while (vertex != end);
}
