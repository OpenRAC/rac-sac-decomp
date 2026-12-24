/* COL_GenerateTrianglePlanes__FP15ColFileTrianglePC4VEC3 -- 1292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the plane of a triangle, from whichever pair of edges gives a usable
 * normal, and the three planes that bound it along its edges.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Plane {
    VEC3 normal;
    float d; /* 0x0C */
} Plane;

typedef struct ColFileTriangle {
    unsigned short index[3]; /* 0x00 */
    unsigned short unk_06;
    Plane plane;   /* 0x08 */
    Plane edge[3]; /* 0x18 */
} ColFileTriangle;

extern float sqrtf(float x);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Scale(VEC3 *v, float s)
{
    v->x = s * v->x;
    v->y = s * v->y;
    v->z = s * v->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float length = sqrtf(Dot(v, v));

    Scale(v, 1.0f / length);
}

/* Leaves a vector that is too short as it is and returns 0. */
static __inline__ unsigned char TryNormalize(VEC3 *v)
{
    float lengthSquared = Dot(v, v);
    float length;

    if (lengthSquared < 1.0f / (1024.0f * 1024.0f)) {
        return 0;
    }
    length = sqrtf(lengthSquared);
    Scale(v, 1.0f / length);
    return 1;
}

void COL_GenerateTrianglePlanes__FP15ColFileTrianglePC4VEC3(ColFileTriangle *tri, const VEC3 *vertices)
{
    const VEC3 *a = &vertices[tri->index[0]];
    const VEC3 *b = &vertices[tri->index[1]];
    const VEC3 *c = &vertices[tri->index[2]];
    VEC3 side[3];
    int i;

    Subtract(&side[0], b, a);
    Subtract(&side[1], c, b);
    Subtract(&side[2], a, c);
    Cross(&tri->plane.normal, &side[0], &side[1]);
    if (!TryNormalize(&tri->plane.normal)) {
        Cross(&tri->plane.normal, &side[1], &side[2]);
        if (!TryNormalize(&tri->plane.normal)) {
            Cross(&tri->plane.normal, &side[2], &side[0]);
            Normalize(&tri->plane.normal);
        }
    }
    tri->plane.d = -Dot(&tri->plane.normal, a);

    for (i = 0; i < 3; i++) {
        const VEC3 *v = &vertices[tri->index[i]];

        Cross(&tri->edge[i].normal, &side[i], &tri->plane.normal);
        Normalize(&tri->edge[i].normal);
        tri->edge[i].d = -Dot(&tri->edge[i].normal, v);
    }
}
