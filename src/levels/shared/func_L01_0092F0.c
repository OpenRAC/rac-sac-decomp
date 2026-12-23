/* func_L01_0092F0 -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether something steep stands between two points: the line raised by
 * the step height must hit a triangle that is not walkable. Hits inside the
 * object's trigger volumes do not count, unless the flags ask for them.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct LineSegment {
    VEC3 start;                     /* 0x00 */
    VEC3 end;                       /* 0x0C */
    VEC3 delta;                     /* 0x18 */
} LineSegment;

typedef struct ColFileTriangle {
    char pad_00[8];
    VEC3 normal;                    /* 0x08 */
    char pad_14[0x38];
} ColFileTriangle;

typedef struct CollisionMesh {
    char pad_00[0x0C];
    ColFileTriangle *triangles;     /* 0x0C */
} CollisionMesh;

typedef struct NavObject {
    char pad_00[0x18];
    void *triggers;                 /* 0x18 */
} NavObject;

#define STEP_HEIGHT 0.400000006f
#define FLOOR_SLOPE 0.707106769f

extern CollisionMesh *COL_GetActiveMesh__Fv(void);
extern int COL_FindFirstIntersectingTri__FRC11LineSegmentPf(const LineSegment *segment, float *t);
extern int TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(void *triggers, const VEC3 *point);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

int func_L01_0092F0(NavObject *self, const VEC3 *from, const VEC3 *to, int flags)
{
    LineSegment segment;
    VEC3 point;
    float t;
    int triangle;

    Copy(&segment.start, from);
    segment.start.y += STEP_HEIGHT;
    Copy(&segment.end, to);
    segment.end.y += STEP_HEIGHT;
    Sub(&segment.delta, &segment.end, &segment.start);
    triangle = COL_FindFirstIntersectingTri__FRC11LineSegmentPf(&segment, &t);
    if (triangle != -1 && COL_GetActiveMesh__Fv()->triangles[triangle].normal.y < FLOOR_SLOPE) {
        if (self->triggers != 0 && !(flags & 2)) {
            AddScaled(&point, &segment.start, &segment.delta, t);
            return TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(self->triggers, &point) == 0;
        }
        return 1;
    }
    return 0;
}
