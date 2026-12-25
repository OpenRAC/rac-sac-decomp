/* KudzuTentacle_CheckSphereCollision__FP4MobyPC4VEC3f -- 544 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a sphere against the segment along a tentacle. Returns whether it touches,
 * and notes in the state when it only comes near.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct TentacleState {
    float scale; /* 0x00 */
    float invScale; /* 0x04 */
    unsigned char unk_08; /* 0x08 */
    unsigned char sphereNear; /* 0x09 */
} TentacleState;

typedef struct Moby {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
    char pad_40[0x18];
    TentacleState *state; /* 0x58 */
} Moby;

static __inline__ void AddScaled(VEC4 *out, const VEC4 *a, const VEC4 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Scale(VEC4 *out, const VEC4 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static __inline__ void Subtract(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float DistanceSquared(const VEC4 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ float Square(float x)
{
    return x * x;
}

static __inline__ float DistanceSquaredXZ(const VEC3 *a, const VEC4 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

int KudzuTentacle_CheckSphereCollision__FP4MobyPC4VEC3f(Moby *self, const VEC3 *center, float radius)
{
    TentacleState *state = self->state;
    VEC4 base;
    VEC4 offset;
    VEC4 axis;
    VEC4 closest;
    float t;
    float dist2;

    if (DistanceSquaredXZ(center, &self->pos) >= Square(state->scale * 3.25f + radius)) {
        return 0;
    }
    AddScaled(&base, &self->pos, &self->right, 0.5f);
    AddScaled(&base, &base, &self->up, 0.25f);
    Subtract(&offset, center, &base);
    Scale(&axis, &self->up, -3.25f);
    t = Dot(&axis, &offset) / Dot(&axis, &axis);
    if (t <= 0.0f || t >= 1.0f) {
        return 0;
    }
    AddScaled(&closest, &base, &axis, t);
    dist2 = DistanceSquared(&closest, center);
    if (dist2 <= Square(radius + state->scale * 0.4f)) {
        return 1;
    }
    if (dist2 <= Square(radius + state->scale * 0.85f)) {
        state->sphereNear = 1;
    }
    return 0;
}
