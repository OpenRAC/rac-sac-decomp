/* Vehicle_UpdateCollision__FP4MobyPC13VehicleConfigPb -- 2260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a vehicle by its velocity: sweeps its sphere through the world and slides along
 * what it hits a few times, lets the vehicle answer each hit, sets the vehicle on the
 * ground, breaks what it touches, and turns the distance really covered into its velocity.
 * Returns what the ground test did.
 */

/* The result of a yes or no question. */
typedef struct Bool { unsigned char value; } Bool;

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    unsigned char flags;                    /* 0x0C */
    char pad_0D[3];
    struct Moby *moby;                      /* 0x10 */
    int type;                               /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct Vehicle {
    VEC3 up;                                /* 0x00 */
    VEC3 groundNormal;                      /* 0x0C */
    float upVel;                            /* 0x18 */
    char pad_1C[0x28];
    VEC3 velocity;                          /* 0x44 */
} Vehicle;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x1C];
    Vehicle *state;                         /* 0x58 */
} Moby;

typedef struct VehicleConfig {
    float upStiffness;                      /* 0x00 */
    float upDamping;                        /* 0x04 */
    char pad_08[0x1C];
    float radius;                           /* 0x24 */
    float hoverHeight;                      /* 0x28 */
    char pad_2C[0x10];
    int maxSlides;                          /* 0x3C */
    int flags;                              /* 0x40 */
    int excluded;                           /* 0x44 */
    int (*resolve)(Moby *moby, VEC3 *pos, const VEC3 *contact, const CollSurfaceInfo *info,
        const struct VehicleConfig *config); /* 0x48 */
} VehicleConfig;

/* What a vehicle answers to a hit. */
typedef enum CollisionAnswer {
    COLLISION_SLIDE,
    COLLISION_PASS,
    COLLISION_STOP
} CollisionAnswer;

extern const VEC3 G_UpVector;
extern VEC3 D_L08_00322AD8;
extern float sqrtf(float x);
extern float fabsf(float x);
extern int VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(VEC3 *out, const VEC3 *pos, int *section, Moby **outSection);

extern int MOBYCOL_IntersectSweptSphereWithWorld__FPfP4VEC3P15CollSurfaceInfoPC4VEC3T3ffiiT1iiUib(float *distance, VEC3 *contact,
    CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir, float length, float radius, int flags, int excluded, VEC3 *velocity,
    int a, int b, unsigned int groups, int c);

extern int func_L08_0DB200(Moby *self, VEC3 *pos, VEC3 *normal, const VehicleConfig *config, unsigned int groups, unsigned char *onGround);
extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC3 *pos, float radius, unsigned int groups);
extern void MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(VEC3 *v, float *vel, const VEC3 *goal, float stiffness, float damping);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void AddTo(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

/* out = a + b * scale */
static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

/* Makes a vector one unit long and returns its old length. */
static __inline__ float Normalize(VEC3 *out, const VEC3 *v)
{
    float length = sqrtf(LengthSquared(v));

    Scale(out, v, 1.0f / length);
    return length;
}

/* The direction of a vector, or another one when it is too short to have one. */
static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *other)
{
    float lengthSquared = LengthSquared(v);

    if (lengthSquared < 1.0f / 1048576.0f)
        Copy(out, other);
    else
        Scale(out, v, 1.0f / sqrtf(lengthSquared));
}

static __inline__ void ScaleBy(VEC3 *v, float scale)
{
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

/* Is a value too small to matter? */
static __inline__ Bool IsNearZero(float value)
{
    Bool near;

    near.value = fabsf(value) <= 0.00001f;
    return near;
}

/* Moves a vehicle by the way between two positions and makes that way its velocity. */
static __inline__ void Advance(Moby *self, Vehicle *vehicle, const VEC3 *from, const VEC3 *to)
{
    VEC3 moved;

    Sub(&moved, to, from);
    AddTo(&self->pos, &moved);
    Copy(&vehicle->velocity, &moved);
}

int Vehicle_UpdateCollision__FP4MobyPC13VehicleConfigPb(Moby *self, const VehicleConfig *config, unsigned char *onGround)
{
    VEC3 pos;
    VEC3 start;
    VEC3 contact;
    CollSurfaceInfo info;
    VEC3 normal;
    VEC3 dir;
    int section;
    float distance;                         /* how far the sphere gets */
    float remaining;                        /* what is left of the movement */
    float advance;                          /* the way to just before the surface */
    float travel;                           /* the movement before the hit */
    float into;                             /* the part of the movement against the surface */
    float push;                             /* turns the movement away from the surface */
    float reach;                            /* breaks things this far around */
    int flags, excluded;
    unsigned int groups;
    int i;
    int hit;
    int answer;
    int result;
    Vehicle *vehicle;

    AddScaled(&pos, &self->pos, &self->state->up, config->hoverHeight);
    vehicle = self->state;
    VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(&start, &pos, &section, 0);
    flags = config->flags;
    excluded = config->excluded;
    groups = 1 << section;
    Copy(&pos, &start);
    remaining = Normalize(&dir, &vehicle->velocity);
    i = 0;
    if (config->maxSlides > 0) {
        do {
            VEC3 newPos;
            VEC3 pushed;
            VEC3 left;

            hit = MOBYCOL_IntersectSweptSphereWithWorld__FPfP4VEC3P15CollSurfaceInfoPC4VEC3T3ffiiT1iiUib(&distance, &contact, &info,
                &pos, &dir, remaining, config->radius, flags, excluded, &D_L08_00322AD8, 500, 0, groups, 1);
            if (hit) {
                advance = distance - 0.1f;
                AddScaled(&pos, &pos, &dir, advance);
                if (info.normal.y < 0.0f) {
                    info.normal.y = 0.0f;
                    NormalizeOr(&info.normal, &info.normal, &G_UpVector);
                }
                Copy(&newPos, &pos);
                answer = config->resolve(self, &newPos, &contact, &info, config);
                if (answer == COLLISION_PASS) {
                    AddScaled(&pos, &pos, &dir, remaining);
                    break;
                }
                if (answer == COLLISION_STOP)
                    break;
                into = Dot(&info.normal, &dir);
                Sub(&pushed, &newPos, &pos);
                remaining -= distance;
                if (fabsf(into) <= 0.01f) {
                    AddScaled(&pos, &pos, &dir, -(distance - 0.1f));
                    travel = remaining + distance;
                    Scale(&left, &dir, travel);
                    AddScaled(&left, &left, &info.normal, 0.05f);
                    AddTo(&left, &pushed);
                    remaining = Normalize(&dir, &left);
                } else if (into < 0.0f) {
                    push = -into * 1.1f;
                    AddScaled(&dir, &dir, &info.normal, push);
                    Normalize(&dir, &dir);
                    Copy(&left, &dir);
                    ScaleBy(&left, remaining);
                    AddTo(&left, &pushed);
                    remaining = Normalize(&dir, &left);
                } else {
                    if (IsNearZero(pushed.x).value && IsNearZero(pushed.y).value && IsNearZero(pushed.z).value)
                        break;
                    Copy(&left, &dir);
                    ScaleBy(&left, remaining);
                    AddTo(&left, &pushed);
                    remaining = Normalize(&dir, &left);
                }
            } else {
                AddScaled(&pos, &pos, &dir, remaining);
                break;
            }
            i++;
        } while (i < config->maxSlides);
    }
    result = func_L08_0DB200(self, &pos, &normal, config, groups, onGround);
    reach = config->radius * 3.0f;
    GU_DamageBreakables__FPC4VEC3fUi(&pos, reach, 1 << section);
    Copy(&vehicle->groundNormal, &normal);
    MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(&vehicle->up, &vehicle->upVel, &normal, config->upStiffness, config->upDamping);
    Advance(self, vehicle, &start, &pos);
    return result;
}
