/* DRAW_FormTaperedCylinder__FP16DRAW_VertexUVPosiiffb -- 544 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the triangle strip of the side of a cylinder of unit half height, with one radius at the
 * bottom and another at the top. The last parameter is not read, as in the retail code.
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

/* Turns a point of the plane by the angle of the given sine and cosine. */
static __inline__ void Rotate(float *x, float *y, float sine, float cosine)
{
    float newX = cosine * *x - sine * *y;
    float newY = cosine * *y + sine * *x;

    *x = newX;
    *y = newY;
}

/* Writes one vertex; every value is a fraction of 32767. */
#define PUT_VERTEX(vertex, U, V, X, Y, Z) \
    do { \
        DRAW_VertexUVPos *out = (vertex); \
        out->u = (int)((U) * 32767.0f); \
        out->v = (int)((V) * 32767.0f); \
        out->x = (int)((X) * 32767.0f); \
        out->y = (int)((Y) * 32767.0f); \
        out->z = (int)((Z) * 32767.0f); \
    } while (0)

void DRAW_FormTaperedCylinder__FP16DRAW_VertexUVPosiiffb(DRAW_VertexUVPos *vertices, int count, int columns, float bottomRadius, float topRadius, unsigned char capped)
{
    float step = 1.0f / (float)columns;
    float angle, sine, cosine;
    float bottomX, bottomY, topX, topY;
    float u;
    DRAW_VertexUVPos *vertex;
    DRAW_VertexUVPos *last;

    angle = step * 6.2831855f;
    cosine = cosf(angle);
    sine = SineOf(angle, cosine);
    vertex = vertices;
    last = vertex + count - 2;
    bottomX = bottomRadius;
    bottomY = 0.0f;
    topX = topRadius;
    topY = 0.0f;
    u = 0.0f;
    do {
        PUT_VERTEX(&vertex[0], u, 0.0f, bottomX, bottomY, -1.0f);
        PUT_VERTEX(&vertex[1], u, 1.0f, topX, topY, 1.0f);
        Rotate(&bottomX, &bottomY, sine, cosine);
        Rotate(&topX, &topY, sine, cosine);
        u += step;
        vertex += 2;
    } while (vertex != last);
    PUT_VERTEX(&vertex[0], 1.0f, 0.0f, bottomRadius, 0.0f, -1.0f);
    PUT_VERTEX(&vertex[1], 1.0f, 1.0f, topRadius, 0.0f, 1.0f);
}
