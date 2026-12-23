/* COL_CheckSegmentAABBClsn__FRC11LineSegmentPC4VEC3T1 -- 2700 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a line segment against an axis-aligned box given by its minimum and
 * maximum corners. Returns 1 when they touch and 0 otherwise.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

typedef struct VEC4 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
    float w; /* 0xC */
} __attribute__((aligned(16))) VEC4;

typedef struct LineSegment {
    VEC3 start; /* 0x00 */
    VEC3 end;   /* 0x0C */
    VEC3 delta; /* 0x18 */
} LineSegment;

typedef struct AxisCounts {
    unsigned char count[7];
} AxisCounts;

#define AXIS_X 1
#define AXIS_Y 2
#define AXIS_Z 4
#define AXIS_ALL (AXIS_X | AXIS_Y | AXIS_Z)

/* Number of axes set in each combination of axis bits. */
extern const AxisCounts D_L01_002BA888;

static __inline__ void Scale(VEC4 *out, VEC3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void Add(VEC4 *out, VEC4 *a, VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

/* Nonzero when the X bit is not set. */
static __inline__ int IsClearX(int bits)
{
    return !(bits & AXIS_X);
}

int COL_CheckSegmentAABBClsn__FRC11LineSegmentPC4VEC3T1(LineSegment *seg, VEC3 *min, VEC3 *max)
{
    int startIn = 0;
    int endIn = 0;
    int forward = 0;
    int bothIn;
    AxisCounts counts;

    if (seg->delta.x >= 0.0f) {
        if (seg->start.x > max->x) {
            return 0;
        }
        if (seg->end.x < min->x) {
            return 0;
        }
        if (seg->start.x >= min->x) {
            startIn |= AXIS_X;
        }
        if (seg->end.x <= max->x) {
            endIn |= AXIS_X;
        }
        forward |= AXIS_X;
    } else {
        if (seg->start.x < min->x) {
            return 0;
        }
        if (seg->end.x > max->x) {
            return 0;
        }
        if (seg->start.x <= max->x) {
            startIn |= AXIS_X;
        }
        if (seg->end.x >= min->x) {
            endIn |= AXIS_X;
        }
    }

    if (seg->delta.z >= 0.0f) {
        if (seg->start.z > max->z) {
            return 0;
        }
        if (seg->end.z < min->z) {
            return 0;
        }
        if (seg->start.z >= min->z) {
            startIn |= AXIS_Z;
        }
        if (seg->end.z <= max->z) {
            endIn |= AXIS_Z;
        }
        forward |= AXIS_Z;
    } else {
        if (seg->start.z < min->z) {
            return 0;
        }
        if (seg->end.z > max->z) {
            return 0;
        }
        if (seg->start.z <= max->z) {
            startIn |= AXIS_Z;
        }
        if (seg->end.z >= min->z) {
            endIn |= AXIS_Z;
        }
    }

    if (seg->delta.y >= 0.0f) {
        if (seg->start.y > max->y) {
            return 0;
        }
        if (seg->end.y < min->y) {
            return 0;
        }
        if (seg->start.y >= min->y) {
            startIn |= AXIS_Y;
        }
        if (seg->end.y <= max->y) {
            endIn |= AXIS_Y;
        }
        forward |= AXIS_Y;
    } else {
        if (seg->start.y < min->y) {
            return 0;
        }
        if (seg->end.y > max->y) {
            return 0;
        }
        if (seg->start.y <= max->y) {
            startIn |= AXIS_Y;
        }
        if (seg->end.y >= min->y) {
            endIn |= AXIS_Y;
        }
    }

    if (startIn == AXIS_ALL) {
        return 1;
    }
    if (endIn == AXIS_ALL) {
        return 1;
    }

    bothIn = startIn & endIn;
    counts = D_L01_002BA888;
    if (counts.count[bothIn] == 2) {
        return 1;
    }
    if (counts.count[bothIn] == 1) {
        float slope;
        float pos;

        if (bothIn == AXIS_X) {
            slope = seg->delta.z / seg->delta.y;
            pos = slope * (min->y - seg->start.y) + seg->start.z;
            if (pos >= min->z && pos <= max->z) {
                return 1;
            }
            pos = slope * (max->y - seg->start.y) + seg->start.z;
            if (pos >= min->z && pos <= max->z) {
                return 1;
            }
            slope = 1.0f / slope;
            pos = slope * (min->z - seg->start.z) + seg->start.y;
            if (pos >= min->y && pos <= max->y) {
                return 1;
            }
            pos = slope * (max->z - seg->start.z) + seg->start.y;
            if (pos >= min->y && pos <= max->y) {
                return 1;
            }
        } else if (bothIn == AXIS_Y) {
            slope = seg->delta.x / seg->delta.z;
            pos = slope * (min->z - seg->start.z) + seg->start.x;
            if (pos >= min->x && pos <= max->x) {
                return 1;
            }
            pos = slope * (max->z - seg->start.z) + seg->start.x;
            if (pos >= min->x && pos <= max->x) {
                return 1;
            }
            slope = 1.0f / slope;
            pos = slope * (min->x - seg->start.x) + seg->start.z;
            if (pos >= min->z && pos <= max->z) {
                return 1;
            }
            pos = slope * (max->x - seg->start.x) + seg->start.z;
            if (pos >= min->z && pos <= max->z) {
                return 1;
            }
        } else {
            slope = seg->delta.x / seg->delta.y;
            pos = slope * (min->y - seg->start.y) + seg->start.x;
            if (pos >= min->x && pos <= max->x) {
                return 1;
            }
            pos = slope * (max->y - seg->start.y) + seg->start.x;
            if (pos >= min->x && pos <= max->x) {
                return 1;
            }
            slope = 1.0f / slope;
            pos = slope * (min->x - seg->start.x) + seg->start.y;
            if (pos >= min->y && pos <= max->y) {
                return 1;
            }
            pos = slope * (max->x - seg->start.x) + seg->start.y;
            if (pos >= min->y && pos <= max->y) {
                return 1;
            }
            return 0;
        }
    } else {
        VEC4 hit;
        float inv;

        inv = 1.0f / seg->delta.x;
        if (IsClearX(startIn & forward) && (IsClearX(endIn) || (forward & AXIS_X))) {
            Scale(&hit, &seg->delta, (min->x - seg->start.x) * inv);
            Add(&hit, &hit, &seg->start);
            if (hit.y >= min->y && hit.y <= max->y && hit.z >= min->z && hit.z <= max->z) {
                return 1;
            }
        }
        if ((IsClearX(startIn) || (forward & AXIS_X)) && IsClearX(endIn & forward)) {
            Scale(&hit, &seg->delta, (max->x - seg->start.x) * inv);
            Add(&hit, &hit, &seg->start);
            if (hit.y >= min->y && hit.y <= max->y && hit.z >= min->z && hit.z <= max->z) {
                return 1;
            }
        }
        inv = 1.0f / seg->delta.z;
        if (!(startIn & forward & AXIS_Z) && (!(endIn & AXIS_Z) || (forward & AXIS_Z))) {
            Scale(&hit, &seg->delta, (min->z - seg->start.z) * inv);
            Add(&hit, &hit, &seg->start);
            if (hit.x >= min->x && hit.x <= max->x && hit.y >= min->y && hit.y <= max->y) {
                return 1;
            }
        }
        if ((!(startIn & AXIS_Z) || (forward & AXIS_Z)) && !(endIn & forward & AXIS_Z)) {
            Scale(&hit, &seg->delta, (max->z - seg->start.z) * inv);
            Add(&hit, &hit, &seg->start);
            if (hit.x >= min->x && hit.x <= max->x && hit.y >= min->y && hit.y <= max->y) {
                return 1;
            }
        }
        inv = 1.0f / seg->delta.y;
        if (!(startIn & forward & AXIS_Y) && (!(endIn & AXIS_Y) || (forward & AXIS_Y))) {
            Scale(&hit, &seg->delta, (min->y - seg->start.y) * inv);
            Add(&hit, &hit, &seg->start);
            if (hit.x >= min->x && hit.x <= max->x && hit.z >= min->z && hit.z <= max->z) {
                return 1;
            }
        }
        if ((!(startIn & AXIS_Y) || (forward & AXIS_Y)) && !(endIn & forward & AXIS_Y)) {
            Scale(&hit, &seg->delta, (max->y - seg->start.y) * inv);
            Add(&hit, &hit, &seg->start);
            if (hit.x >= min->x && hit.x <= max->x && hit.z >= min->z && hit.z <= max->z) {
                return 1;
            }
        }
    }
    return 0;
}
