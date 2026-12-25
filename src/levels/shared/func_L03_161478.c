/* func_L03_161478 -- 460 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the triangles of a streak between consecutive pairs of path points:
 * every segment writes two triangles, while the texture coordinate u runs down
 * from 0x800 in equal steps. The alpha goes into the top four bits of the color.
 */

typedef struct StreakVertex {
    unsigned short u;       /* 0x00 */
    unsigned short v;       /* 0x02 */
    unsigned short color;   /* 0x04 */
    unsigned char nx;       /* 0x06 */
    unsigned char ny;       /* 0x07 */
    unsigned char nz;       /* 0x08 */
    float x;                /* 0x0C */
    float y;                /* 0x10 */
    float z;                /* 0x14 */
} StreakVertex;

typedef struct StreakPoint {
    float x;                /* 0x00 */
    float y;                /* 0x04 */
    float z;                /* 0x08 */
    unsigned char nx;       /* 0x0C */
    unsigned char ny;       /* 0x0D */
    unsigned char nz;       /* 0x0E */
} StreakPoint;

#define PUT_VERTEX(vertex, point, tint, s, t) \
    { \
        (vertex).color = (tint); \
        (vertex).nx = (point).nx; \
        (vertex).ny = (point).ny; \
        (vertex).nz = (point).nz; \
        (vertex).x = (point).x; \
        (vertex).y = (point).y; \
        (vertex).z = (point).z; \
        (vertex).u = (s); \
        (vertex).v = (t); \
    }

void func_L03_161478(StreakVertex *vertices, const StreakPoint *points, unsigned int segments,
                     unsigned char alpha, unsigned short v0, unsigned short v1, unsigned short color)
{
    unsigned short tint = color | (alpha << 12);
    unsigned short u = 0x800;
    unsigned short step = 0x800 / segments;
    unsigned int i;

    for (i = 0; i < segments * 2; i += 2) {
        unsigned short next = u - step;
        StreakVertex *lower = &vertices[i * 3];
        StreakVertex *upper = lower + 3;

        PUT_VERTEX(lower[0], points[i], tint, u, v1);
        PUT_VERTEX(lower[1], points[i + 1], tint, u, v0);
        PUT_VERTEX(lower[2], points[i + 2], tint, next, v1);
        upper[0] = lower[1];
        upper[1] = lower[2];
        PUT_VERTEX(upper[2], points[i + 3], tint, next, v0);
        u = next;
    }
}
