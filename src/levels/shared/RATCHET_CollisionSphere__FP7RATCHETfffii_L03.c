/* RATCHET_CollisionSphere__FP7RATCHETfffii -- 732 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collides a sphere placed above Ratchet's feet with the world and moves him to the
 * result, keeping his height along the up axis unless the ground pushed him up.
 * The branch for state 0x19 has the same body as the last one; the retail code
 * tests that state separately and runs one body for both.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Sphere {
    VEC3 centre;
    float radius;
} Sphere;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    int pad_0C;
    void *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
    int pad_18[2];
} CollSurfaceInfo;

typedef struct EasedValue {
    float value;
    float target;
    float velocity;
} EasedValue;

typedef struct RATCHET {
    char pad_000[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x198];
    EasedValue easedHeight;         /* 0x1D4 */
    char pad_1E0[0xC];
    VEC3 up;                        /* 0x1EC */
    char pad_1F8[0x8BC];
    short state;                    /* 0xAB4 */
    char pad_AB6[0x52];
    int field_B08;                  /* 0xB08 */
} RATCHET;

extern int MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
    VEC3 *pos, VEC3 *push, VEC3 *point, VEC3 *normal, float *depth, CollSurfaceInfo *info,
    const VEC3 *from, float radius, int a, int b, int c, unsigned int d, int e);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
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

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void RATCHET_CollisionSphere__FP7RATCHETfffii(RATCHET *self, float offset, float radius,
                                              float extraRadius, int flags, int mask)
{
    Sphere sphere;
    VEC3 lift;
    VEC3 oldAlong;
    VEC3 newAlong;
    VEC3 normal;
    CollSurfaceInfo info;
    float depth;
    float oldHeight;
    float newHeight;

    Copy(&sphere.centre, &self->pos);
    Scale(&lift, &self->up, offset);
    Add(&sphere.centre, &sphere.centre, &lift);
    sphere.radius = radius;
    if (self->field_B08 != 0) {
        sphere.radius = radius + extraRadius;
    }
    if (self->state == 0x42) {
        sphere.radius = 0.8f;
    }
    MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
        &sphere.centre, &oldAlong, &newAlong, &normal, &depth, &info, &sphere.centre,
        sphere.radius, flags, mask, 0, 0, 1);

    oldHeight = Dot(&self->pos, &self->up);
    Scale(&oldAlong, &self->up, oldHeight);
    newHeight = Dot(&sphere.centre, &self->up);
    Scale(&newAlong, &self->up, newHeight);
    Sub(&self->pos, &sphere.centre, &newAlong);
    if (self->state == 0x19) {
        Add(&self->pos, &self->pos, &oldAlong);
        return;
    }
    if (self->field_B08 != 0) {
        Scale(&newAlong, &self->up, newHeight - offset);
        Add(&self->pos, &self->pos, &newAlong);
    } else if (newHeight - offset > oldHeight) {
        Scale(&newAlong, &self->up, newHeight - offset);
        Add(&self->pos, &self->pos, &newAlong);
        self->easedHeight.velocity = 0.0f;
        self->easedHeight.target = self->easedHeight.value = self->pos.y;
    } else {
        Add(&self->pos, &self->pos, &oldAlong);
    }
}
