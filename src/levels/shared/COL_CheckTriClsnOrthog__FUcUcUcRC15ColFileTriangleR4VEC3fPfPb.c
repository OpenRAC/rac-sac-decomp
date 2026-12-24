/* COL_CheckTriClsnOrthog__FUcUcUcRC15ColFileTriangleR4VEC3fPfPb -- 652 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a segment that runs from a point along one axis against a triangle.
 * Without a flag to report the side, only the faces that look against the
 * movement count; the distance from the point to the hit is returned on request.
 */

typedef struct VEC3 {
    float v[3]; /* x, y, z */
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

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->v[0] = in->v[0];
    out->v[1] = in->v[1];
    out->v[2] = in->v[2];
}

static __inline__ float Distance(const Plane *plane, const VEC3 *p)
{
    return plane->normal.v[0] * p->v[0] + plane->normal.v[1] * p->v[1] + plane->normal.v[2] * p->v[2] + plane->d;
}

static __inline__ float Get(const VEC3 *v, int i)
{
    return v->v[i];
}

/* The coordinate along one axis at which the line through a point meets a plane. */
static __inline__ float Project(const Plane *plane, const VEC3 *p, unsigned char axis, unsigned char axis1,
    unsigned char axis2)
{
    return (-plane->d - plane->normal.v[axis1] * Get(p, axis1) - plane->normal.v[axis2] * Get(p, axis2))
        / plane->normal.v[axis];
}

int COL_CheckTriClsnOrthog__FUcUcUcRC15ColFileTriangleR4VEC3fPfPb(unsigned char axis, unsigned char axis1,
    unsigned char axis2, const ColFileTriangle *tri, VEC3 *pos, float length, float *distance, unsigned char *back)
{
    VEC3 hit;

    if (tri->plane.normal.v[axis] == 0.0f) {
        return 0;
    }
    if (back != 0) {
        *back = 0;
        if (length > 0.0f) {
            if (tri->plane.normal.v[axis] > 0.0f) {
                *back = 1;
            }
        } else if (tri->plane.normal.v[axis] < 0.0f) {
            *back = 1;
        }
    } else if (length > 0.0f) {
        if (tri->plane.normal.v[axis] > 0.0f) {
            return 0;
        }
    } else if (tri->plane.normal.v[axis] < 0.0f) {
        return 0;
    }

    CopyVec3(&hit, pos);
    hit.v[axis] = Project(&tri->plane, pos, axis, axis1, axis2);
    if (length > 0.0f) {
        if (hit.v[axis] < pos->v[axis]) {
            return 0;
        }
        if (hit.v[axis] > pos->v[axis] + length) {
            return 0;
        }
    } else {
        if (hit.v[axis] > pos->v[axis]) {
            return 0;
        }
        if (hit.v[axis] < pos->v[axis] + length) {
            return 0;
        }
    }

    if (Distance(&tri->edge[0], &hit) > 0.0f) {
        return 0;
    }
    if (Distance(&tri->edge[1], &hit) > 0.0f) {
        return 0;
    }
    if (Distance(&tri->edge[2], &hit) > 0.0f) {
        return 0;
    }
    if (distance != 0) {
        if (length > 0.0f) {
            *distance = hit.v[axis] - pos->v[axis];
        } else {
            *distance = pos->v[axis] - hit.v[axis];
        }
    }
    return 1;
}
