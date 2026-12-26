/* DRAW_FormSlicedCylinder__FP16DRAW_VertexUVPosiii -- 808 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the triangle strip of the side of a cylinder of radius 1 and of half height 1, cut into
 * slices along its axis. The texture coordinate around the cylinder runs forward in one slice and
 * back in the next one. The direction of the strip around the cylinder changes one slice later: the
 * first two slices run the same way, and from then on they alternate. Every column takes two
 * vertices, but the last column of a slice only one when another slice follows.
 *
 * The vertex count is not used. Two checks of the texture coordinate, one after every column and one
 * after every slice, have results that nothing reads. The compiler removes them; what shows them is
 * the choice of the registers of the coordinates and of the counters.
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

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

/* Sine and cosine of an angle between minus pi and pi. */
static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    *sine = s;
    *cosine = c;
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

void DRAW_FormSlicedCylinder__FP16DRAW_VertexUVPosiii(DRAW_VertexUVPos *vertices, int count, int columns, int slices)
{
    float columnScale = 1.0f / (float)columns;
    float angle = columnScale * 6.2831855f;
    float backAngle = -angle;
    float cosine, sine, forwardCos, forwardSin, backCos, backSin;
    float sliceV, sliceZ;
    float y, x, v, z, u;
    float columnU;
    DRAW_VertexUVPos *vertex;
    int slice, column;
    int valid;
    float nextV, nextZ;
    float s, c;

    SinCos(angle, &s, &c);
    forwardSin = s;
    forwardCos = c;
    cosine = forwardCos;
    sine = forwardSin;
    SinCos(backAngle, &s, &c);
    backSin = s;
    backCos = c;
    sliceV = 1.0f / (float)(slices + 1);
    sliceZ = -2.0f / (float)(slices + 1);
    y = 0.0f;
    x = 1.0f;
    v = 0.0f;
    z = 1.0f;
    u = 0.0f;
    columnU = columnScale;
    vertex = vertices;

    for (slice = 0; slice <= slices; slice++) {
        nextZ = z + sliceZ;
        nextV = v + sliceV;
        for (column = 0; column <= columns; column++) {
            float nextU, nextX, nextY;
            int both;

            nextU = u + columnU;
            nextX = cosine * x - sine * y;
            nextY = cosine * y + sine * x;
            PUT_VERTEX(&vertex[0], u, v, x, y, z);
            both = 0;
            u = nextU;
            valid = u >= nextU && u <= nextU;
            if (column < columns || slice >= slices) {
                both = 1;
            }
            if (both) {
                PUT_VERTEX(&vertex[1], nextU, nextV, nextX, nextY, nextZ);
            }
            x = nextX;
            y = nextY;
            if (both) {
                vertex += 2;
            } else {
                vertex++;
            }
        }
        valid = u >= 0.0f && u <= 1.0f;
        z += sliceZ;
        v += sliceV;
        if (slice & 1) {
            cosine = backCos;
            sine = backSin;
        } else {
            cosine = forwardCos;
            sine = forwardSin;
        }
        columnU = -columnU;
    }
}
