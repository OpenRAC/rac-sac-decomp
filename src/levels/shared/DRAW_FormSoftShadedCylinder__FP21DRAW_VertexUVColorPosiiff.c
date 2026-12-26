/* DRAW_FormSoftShadedCylinder__FP21DRAW_VertexUVColorPosiiff -- 1116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills the vertices of a triangle strip around a circle with the texture coordinates and the
 * positions; the colours are left to the caller. The first side takes four vertices and every
 * other side two more. As in the retail code, the first four are not placed like the others:
 * they have the circle in x and y, with a z of zero, while the others have it in x and z and
 * keep their y. The vertex count and the last parameter are not used.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* The part of a number left over by a division by another. */
static __inline__ float Remainder(float a, float b)
{
    float turns = a / b;

    turns = (float)(int)turns;
    return a - turns * b;
}

/* Brings an angle back between minus pi and pi. */
static __inline__ float WrapAngle(float a)
{
    float half = a >= 0.0f ? 3.1415927f : -3.1415927f;

    return Remainder(a + half, 6.2831855f) - half;
}

/* Parabolic sine approximation for angles in [-pi, pi]. */
static __inline__ float FastSin(float a)
{
    float linear = 1.27323954f;
    float square = -0.4052847f;
    float smooth;
    float magnitude = EeAbs(a);
    float y = linear * a + square * a * magnitude;

    smooth = 0.225f;
    y += smooth * (y * EeAbs(y) - y);
    return y;
}

static __inline__ float FastCos(float a)
{
    a += 1.57079633f;
    if (a > 3.14159265f) {
        a -= 6.28318531f;
    }
    return FastSin(a);
}

typedef struct DRAW_VertexUVColorPos {
    unsigned int uv;                        /* 0x00: two halves */
    unsigned int color;                     /* 0x04 */
    short x;                                /* 0x08 */
    short y;                                /* 0x0A */
    short z;                                /* 0x0C */
    short pad_0E;
} DRAW_VertexUVColorPos;

static __inline__ void PutPos(DRAW_VertexUVColorPos *self, int x, int y, int z)
{
    self->x = x;
    self->z = z;
    self->y = y;
}

/* Texture coordinates of a vertex of the upper edge; the lower edge has only the first half. */
static __inline__ unsigned int TopUV(float u)
{
    return (int)(u * 32767.0f) | 0x7FFF0000;
}

/* Writes the texture coordinates of a vertex and moves on to the next one. */
static __inline__ void PutNextUV(DRAW_VertexUVColorPos **vertex, unsigned int uv)
{
    (*vertex)->uv = uv;
    (*vertex)++;
}

void DRAW_FormSoftShadedCylinder__FP21DRAW_VertexUVColorPosiiff(DRAW_VertexUVColorPos *vertices, int count, int sides,
    float radius, float unused)
{
    float step = 6.2831855f / (float)sides;
    float angle = 0.0f;
    float x0;
    float y0;
    float x1;
    float y1;
    float du;
    float u;
    int i;
    int k;

    x0 = radius * FastCos(WrapAngle(angle));
    y0 = radius * FastSin(WrapAngle(angle));
    x1 = radius * FastCos(WrapAngle(angle + step));
    y1 = radius * FastSin(WrapAngle(angle + step));
    PutPos(&vertices[0], x0, y0, 0);
    PutPos(&vertices[1], x0, y0, 0);
    PutPos(&vertices[2], x1, y1, 0);
    PutPos(&vertices[3], x1, y1, 0);
    angle += step;
    k = 4;
    for (i = 1; i < sides; i++) {
        x1 = radius * FastCos(WrapAngle(angle + step));
        y1 = radius * FastSin(WrapAngle(angle + step));
        angle += step;
        vertices[k].x = x1;
        vertices[k].z = y1;
        k++;
        vertices[k].x = x1;
        vertices[k].z = y1;
        k++;
    }
    du = 1.0f / (float)sides;
    u = du;
    vertices[0].uv = 0x7FFF0000;
    vertices[1].uv = 0;
    vertices[2].uv = TopUV(u);
    vertices[3].uv = (int)(u * 32767.0f);
    i = 1;
    if (i < sides) {
        DRAW_VertexUVColorPos *vertex;

        i = sides - 1;
        vertex = &vertices[4];
        do {
            u += du;
            PutNextUV(&vertex, TopUV(u));
            PutNextUV(&vertex, (int)(u * 32767.0f));
        } while (--i != 0);
    }
}
