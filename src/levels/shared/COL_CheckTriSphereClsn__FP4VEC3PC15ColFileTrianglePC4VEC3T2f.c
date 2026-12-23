/* COL_CheckTriSphereClsn__FP4VEC3PC15ColFileTrianglePC4VEC3T2f -- 1184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a sphere against a collision triangle by its plane and edge planes and
 * writes the nearest point of the triangle when the sphere touches it.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    VEC3 normal;
    float d;
} Plane;

typedef struct {
    unsigned short vertex[3]; /* 0x00 */
    char pad_06[2];
    Plane plane;              /* 0x08 */
    Plane edge[3];            /* 0x18 */
} ColFileTriangle;

typedef struct {
    int index[3];
} EdgeOrder;

extern const EdgeOrder D_L01_002BA878;

static __inline__ float PlaneDistance(const Plane *p, const VEC3 *v)
{
    return p->normal.x * v->x + p->normal.y * v->y + p->normal.z * v->z + p->d;
}

static __inline__ void StoreDistance(float *out, const Plane *p, const VEC3 *v)
{
    *out = PlaneDistance(p, v);
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ const VEC3 *Vertex(const ColFileTriangle *tri, const VEC3 *vertices, int i)
{
    return &vertices[tri->vertex[i]];
}

int COL_CheckTriSphereClsn__FP4VEC3PC15ColFileTrianglePC4VEC3T2f(VEC3 *out, const ColFileTriangle *tri, const VEC3 *vertices, const VEC3 *center, float radius)
{
    float height;
    float distance[3];
    VEC3 point;
    int first;
    int second;

    height = PlaneDistance(&tri->plane, center);
    if (height > radius || height < -radius) {
        return 0;
    }

    first = -1;
    second = -1;
    StoreDistance(&distance[0], &tri->edge[0], center);
    if (distance[0] > 0.0f) {
        if (distance[0] > radius) {
            return 0;
        }
        first = 0;
    }
    StoreDistance(&distance[1], &tri->edge[1], center);
    if (distance[1] > 0.0f) {
        if (distance[1] > radius) {
            return 0;
        }
        if (first == -1) {
            first = 1;
        } else {
            second = 1;
        }
    }
    if (second < 0) {
        StoreDistance(&distance[2], &tri->edge[2], center);
        if (distance[2] > 0.0f) {
            if (distance[2] > radius) {
                return 0;
            }
            if (first == -1) {
                first = 2;
            } else {
                second = 2;
            }
        }
    }

    if (first < 0) {
        Scale(&point, &tri->plane.normal, height);
        Subtract(out, center, &point);
        return 1;
    }
    if (second < 0) {
        VEC3 nearest;
        EdgeOrder next;
        int side;

        Scale(&point, &tri->edge[first].normal, -distance[first]);
        Add(&point, &point, center);
        next = D_L01_002BA878;
        side = next.index[first];
        if (PlaneDistance(&tri->edge[side], &point) >= 0.0f) {
            nearest = *Vertex(tri, vertices, side);
        } else {
            side = next.index[side];
            if (PlaneDistance(&tri->edge[side], &point) >= 0.0f) {
                nearest = *Vertex(tri, vertices, first);
            } else {
                Scale(&nearest, &tri->plane.normal, -height);
                Add(&nearest, &nearest, &point);
            }
        }
        if (DistanceSquared(&nearest, center) <= radius * radius) {
            *out = nearest;
            return 1;
        }
        return 0;
    } else {
        const VEC3 *corner;
        int index;

        if (second == 1) {
            index = 1;
        } else {
            index = first == 0 ? 0 : 2;
        }
        corner = Vertex(tri, vertices, index);
        if (DistanceSquared(corner, center) <= radius * radius) {
            *out = *corner;
            return 1;
        }
        return 0;
    }
}
