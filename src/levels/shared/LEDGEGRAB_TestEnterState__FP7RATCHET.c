/* LEDGEGRAB_TestEnterState__FP7RATCHET -- 2144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for a ledge the player can grab: a wall in front, flat ground at one
 * height on both sides above it, room overhead and a free way to the edge. It
 * then stores the ledge, asks for the ledge state and returns 1, otherwise 0.
 *
 * The test after the probe above the player repeats the flags of the previous
 * ground hit instead of reading the new one, as the original does. The original
 * also copies the fourth component of the ledge offset without ever setting it.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_04F420.c.
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec3 normal;
    unsigned short flags;
    unsigned short material;
    void *moby;
    int kind;
} Hit;

typedef struct {
    Vec3 start;
    Vec3 end;
    Vec3 delta;
} Segment;

typedef struct {
    int value;
} Counter;

typedef struct {
    char pad_00[0xC];
    float floor;
} Bounds;

typedef struct {
    Vec4 right;                /* 0x000 */
    char pad_010[0x20];
    Vec4 position;             /* 0x030 */
    char pad_040[0xF8 - 0x40];
    Vec4 forward;              /* 0x0F8 */
    char pad_108[0x260 - 0x108];
    long long flags;           /* 0x260 */
    char pad_268[0xAB6 - 0x268];
    short nextState;           /* 0xAB6 */
    char pad_AB8[0xC50 - 0xAB8];
    Vec4 ledgeForward;         /* 0xC50 */
    Vec4 ledgeOffset;          /* 0xC60 */
    Vec4 ledgeRight;           /* 0xC70 */
    char pad_C80[0xC94 - 0xC80];
    float ledgeHeight;         /* 0xC94 */
    float ledgeDistance;       /* 0xC98 */
    float ledgeDelay;          /* 0xC9C */
    char pad_CA0[0xCB8 - 0xCA0];
    void *ledgeMoby;           /* 0xCB8 */
} RATCHET;

extern Counter D_L03_00296A38;
extern float D_L03_002D8BC0[5];
extern Vec3 G_UpVector;
extern Bounds G_dynaGrid;

extern float fabsf(float x);
extern float sqrtf(float x);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *distance, Hit *hit, const Vec4 *position, float depth, int mask, int value);
extern int MOBYCOLL_FindFirstIntersectingTri__FRC11LineSegmentPfP15CollSurfaceInfo(const Segment *segment, float *fraction, Hit *hit);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy4(Vec4 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ void Copy3(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ void Negate(Vec3 *out, const Vec3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ void Multiply(Vec3 *out, float scale, const Vec3 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 9.53674316e-07f)) {
        float length = Sqrt(square);
        float inverse = 1.0f / length;

        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void PlaceCorners(Vec4 *right, Vec4 *left, const Vec4 *position, const Vec3 *side, const Vec3 *forward,
                                     float reach, Vec3 *sideOffset, Vec3 *forwardOffset)
{
    float x = position->x;
    float y = position->y;
    float z = position->z;

    right->w = position->w;
    left->w = position->w;
    Scale(sideOffset, side, 0.3f);
    Multiply(forwardOffset, reach, forward);
    right->x = x + sideOffset->x + forwardOffset->x;
    right->z = z + sideOffset->z + forwardOffset->z;
    left->x = x - sideOffset->x + forwardOffset->x;
    left->y = y - sideOffset->y + forwardOffset->y + 1.6f;
    left->z = z - sideOffset->z + forwardOffset->z;
    right->y = left->y;
}

static __inline__ void Raise(Vec4 *out, const Vec4 *v, float height)
{
    out->x = v->x;
    out->y = v->y + height;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ void MakeSegment(Segment *segment, const Vec3 *start, const Vec3 *end, const Vec3 *delta, float height)
{
    segment->start.x = start->x;
    segment->start.z = start->z;
    segment->start.y = height;
    segment->end.x = end->x;
    segment->end.z = end->z;
    segment->end.y = height;
    Copy3(&segment->delta, delta);
}

static __inline__ void MakeLevelSegment(Segment *segment, const Vec3 *start, const Vec3 *end, float height)
{
    segment->start.x = start->x;
    segment->start.z = start->z;
    segment->start.y = height;
    segment->end.x = end->x;
    segment->end.z = end->z;
    segment->end.y = height;
    Subtract(&segment->delta, &segment->end, &segment->start);
}

static __inline__ int ProbeGround(const Vec4 *position, float *distance, Hit *hit)
{
    return (unsigned char)MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(distance, hit, position, position->y - G_dynaGrid.floor, 0x2078, 0);
}

int LEDGEGRAB_TestEnterState__FP7RATCHET(RATCHET *self)
{
    Hit hit;
    Segment front;
    Vec3 side;
    Vec3 normal;
    Vec4 right;
    Vec4 left;
    Vec3 sideOffset;
    Vec3 forwardOffset;
    Vec4 above;
    Hit aboveHit;
    Segment wall;
    Vec4 offset;
    Segment gap;
    float fraction;
    float drop;
    float aboveDrop;
    float distance;
    float gapDistance;
    float reach;

    if (self->ledgeDelay > 0.0f) {
        self->ledgeDelay -= 1.0f;
        return 0;
    }
    if (!(self->flags & (1LL << 38)))
        return 0;
    self->ledgeMoby = 0;
    reach = 0.8f;
    Copy3(&front.start, (Vec3 *)&self->position);
    front.start.y += 1.6f;
    Scale(&front.delta, (Vec3 *)&self->forward, 1.8f);
    front.end.x = front.delta.x + front.start.x;
    front.end.y = front.start.y;
    front.end.z = front.delta.z + front.start.z;
    Copy3(&side, (Vec3 *)&self->right);
    if (MOBYCOLL_FindFirstIntersectingTri__FRC11LineSegmentPfP15CollSurfaceInfo(&front, &fraction, &hit)) {
        float length;
        float inverse;

        Copy3(&normal, &hit.normal);
        reach = fraction * 1.8f - D_L03_002D8BC0[D_L03_00296A38.value];
        if (fabsf(normal.y) > 0.95f)
            return 0;
        normal.y = 0.0f;
        Cross(&side, &G_UpVector, &normal);
        length = Sqrt(side.x * side.x + side.y * side.y + side.z * side.z);
        inverse = 1.0f / length;
        side.x = inverse * side.x;
        side.y = inverse * side.y;
        side.z = inverse * side.z;
    } else {
        reach -= D_L03_002D8BC0[D_L03_00296A38.value];
    }
    D_L03_00296A38.value = (D_L03_00296A38.value + 1) % 5;
    PlaceCorners(&right, &left, &self->position, &side, (Vec3 *)&self->forward, reach, &sideOffset, &forwardOffset);
    if (!ProbeGround(&right, &drop, &hit))
        return 0;
    if (hit.flags & 1)
        return 0;
    normal = hit.normal;
    if (fabsf(normal.y - 1.0f) >= 0.01f)
        return 0;
    if (drop >= 0.4f)
        return 0;
    if (ProbeGround(&left, &drop, &hit)) {
        if (hit.flags & 1)
            return 0;
        if (fabsf(left.y - right.y) >= 0.01f)
            return 0;
        normal = hit.normal;
        if (fabsf(normal.y - 1.0f) >= 0.01f)
            return 0;
        if (drop >= 0.4f)
            return 0;
        left.y -= drop;
    } else {
        return 0;
    }
    self->ledgeHeight = right.y - drop;
    Raise(&above, &self->position, 1.6f);
    if (ProbeGround(&above, &aboveDrop, &aboveHit)) {
        if (hit.flags & 1)
            return 0;
        if (self->ledgeHeight - (above.y - aboveDrop) < 1.75f)
            return 0;
    }
    Add(&forwardOffset, (Vec3 *)&self->position, (Vec3 *)&self->forward);
    MakeSegment(&wall, (Vec3 *)&self->position, &forwardOffset, (Vec3 *)&self->forward, self->ledgeHeight - 0.2f);
    if (!MOBYCOLL_FindFirstIntersectingTri__FRC11LineSegmentPfP15CollSurfaceInfo(&wall, &distance, &hit))
        return 0;
    if (distance <= 0.0001f)
        distance = 0.01f;
    offset.x = distance * wall.delta.x;
    offset.y = distance * wall.delta.y;
    offset.z = distance * wall.delta.z;
    Negate((Vec3 *)&self->ledgeForward, &hit.normal);
    if (fabsf(self->ledgeForward.y) >= 0.01f)
        return 0;
    MakeLevelSegment(&gap, (Vec3 *)&self->position, (Vec3 *)&left, left.y + 0.02f);
    if (MOBYCOLL_FindFirstIntersectingTri__FRC11LineSegmentPfP15CollSurfaceInfo(&gap, &gapDistance, 0))
        return 0;
    Cross((Vec3 *)&self->ledgeRight, &G_UpVector, (Vec3 *)&self->ledgeForward);
    Normalize((Vec3 *)&self->ledgeRight);
    self->nextState = 0x16;
    self->ledgeDistance = distance;
    Copy4(&self->ledgeOffset, &offset);
    self->ledgeMoby = hit.moby;
    return 1;
}
