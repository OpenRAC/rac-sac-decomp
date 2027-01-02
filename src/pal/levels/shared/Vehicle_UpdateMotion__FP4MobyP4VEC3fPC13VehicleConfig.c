/* Vehicle_UpdateMotion__FP4MobyP4VEC3fPC13VehicleConfig -- 1440 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Steers a vehicle towards an angle and moves it: turns the heading with a
 * spring, returns the direction it looks in, pulls the impulse towards that
 * direction at the current speed and lets it slide on slopes. The up row of the
 * basis is filled in but never read. Two stores are overwritten: the z of the
 * slope acceleration is computed and then set to zero, and the new impulse speed
 * is stored and then cleared when the spring has reached its goal.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX3 { VEC3 left, up, at; } MATRIX3;

typedef struct Vehicle {
    VEC3 up;                                /* 0x00 */
    char pad_0C[0x12];
    unsigned char onGround;                 /* 0x1E */
    float yaw;                              /* 0x20 */
    float targetYaw;                        /* 0x24 */
    float yawVel;                           /* 0x28 */
    float speed;                            /* 0x2C */
    float speedVel;                         /* 0x30 */
    VEC3 impulse;                           /* 0x34 */
    float impulseVel;                       /* 0x40 */
    VEC3 velocity;                          /* 0x44 */
    float gravityVel;                       /* 0x50 */
    VEC3 slide;                             /* 0x54 */
} Vehicle;

typedef struct Moby {
    char pad_00[0x58];
    Vehicle *state;                         /* 0x58 */
} Moby;

typedef struct VehicleConfig {
    char pad_00[0xC];
    float impulseStiffness;                 /* 0x0C */
    float yawStiffness;                     /* 0x10 */
    float maxTurn;                          /* 0x14 */
    float speedDamping;                     /* 0x18 */
    float impulseDamping;                   /* 0x1C */
    float yawDamping;                       /* 0x20 */
} VehicleConfig;

#define SLIDE_GRAVITY (10.0f * (1.0f / 25.0f) * (1.0f / 25.0f))

extern float cosf(float x);
extern float sqrtf(float x);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(VEC3 *left, VEC3 *at, const VEC3 *up);

static __inline__ void Vec3Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Vec3Add(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void Vec3Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

/* Sum of two scaled vectors. */
static __inline__ void Vec3Combine(VEC3 *out, const VEC3 *a, float scaleA, const VEC3 *b, float scaleB)
{
    float x = scaleA * a->x;
    float y = scaleA * a->y;
    float z = scaleA * a->z;

    Vec3Set(out, x + b->x * scaleB, y + b->y * scaleB, z + b->z * scaleB);
}

static __inline__ void Vec3ScaleBy(VEC3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    else if (angle < -3.1415927f)
        angle += 6.2831855f;
    return angle;
}

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    if (*value < *low)
        return low;
    if (*high < *value)
        return high;
    return value;
}

/* Moves an angle towards its goal with a damped spring. */
static __inline__ void SpringAngle(float *angle, float goal, float *vel, float stiffness, float damping)
{
    float delta = WrapAngle(*angle - goal);
    float next;

    *vel = (*vel + delta * stiffness) * damping;
    next = *vel + delta * damping;
    *vel -= next * stiffness;
    *angle = WrapAngle(next + goal);
}

/* Moves a vector towards its goal with a damped spring along the difference. */
static __inline__ void SpringVector(VEC3 *v, const VEC3 *goal, float *vel, float stiffness, float damping)
{
    float goalX = goal->x;
    float goalY = goal->y;
    float goalZ = goal->z;
    float x = v->x - goalX;
    float y = v->y - goalY;
    float z = v->z - goalZ;
    float length = sqrtf(x * x + y * y + z * z);
    float next;

    *vel = (*vel + length * stiffness) * damping;
    next = *vel + length * damping;
    *vel -= next * stiffness;
    if (next <= 0.0f) {
        *vel = 0.0f;
        Vec3Set(v, goalX, goalY, goalZ);
    } else {
        float scale;

        scale = next / length;
        Vec3Set(v, goalX + x * scale, goalY + y * scale, goalZ + z * scale);
    }
}

static __inline__ void BuildBasis(MATRIX3 *m, const VEC3 *up)
{
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(&m->left, &m->at, up);
    Vec3Copy(&m->up, up);
}

static __inline__ void SinCos(float angle, float *s, float *c)
{
    *c = cosf(angle);
    *s = sqrtf(1.0f - *c * *c);
    if (angle < 0.0f)
        *s = -*s;
}

void Vehicle_UpdateMotion__FP4MobyP4VEC3fPC13VehicleConfig(Moby *moby, VEC3 *look, float steer, const VehicleConfig *config)
{
    Vehicle *vehicle = moby->state;
    MATRIX3 basis;
    VEC3 goal;
    float turn;
    float low;
    float s;
    float c;

    turn = WrapAngle(steer - vehicle->targetYaw);
    low = -config->maxTurn;
    vehicle->targetYaw = WrapAngle(vehicle->targetYaw + *Clamp(&turn, &low, &config->maxTurn));
    SpringAngle(&vehicle->yaw, vehicle->targetYaw, &vehicle->yawVel, config->yawStiffness, config->yawDamping);
    BuildBasis(&basis, &vehicle->up);
    SinCos(vehicle->yaw, &s, &c);
    Vec3Combine(look, &basis.at, c, &basis.left, s);
    Vec3Scale(&goal, look, vehicle->speed);
    SpringVector(&vehicle->impulse, &goal, &vehicle->impulseVel, config->impulseStiffness, config->impulseDamping);
    Vec3Add(&vehicle->velocity, &vehicle->impulse);
    if (vehicle->onGround) {
        VEC3 slope;

        Vec3Scale(&slope, &vehicle->up, vehicle->up.y * SLIDE_GRAVITY);
        if (slope.y > 0.0f) {
            slope.y -= SLIDE_GRAVITY;
            slope.z = 0.0f;
            Vec3Add(&vehicle->slide, &slope);
        } else {
            vehicle->slide.y -= SLIDE_GRAVITY;
        }
        Vec3ScaleBy(&vehicle->slide, 0.98f);
        Vec3Add(&vehicle->velocity, &vehicle->slide);
    }
}
