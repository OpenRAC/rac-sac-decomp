/* Vehicle_Init__FP7Vehicle -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets a vehicle: upright, on the ground, without speed or steering.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Vehicle {
    VEC3 up;                                /* 0x00 */
    VEC3 groundNormal;                      /* 0x0C */
    int unk_18;
    short unk_1C;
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

extern const VEC3 G_UpVector;

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Vec3Zero(VEC3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

void Vehicle_Init__FP7Vehicle(Vehicle *self)
{
    Vec3Copy(&self->up, &G_UpVector);
    Vec3Copy(&self->groundNormal, &G_UpVector);
    self->unk_18 = 0;
    self->unk_1C = 0;
    self->onGround = 1;
    self->yaw = 0.0f;
    self->targetYaw = 0.0f;
    self->yawVel = 0.0f;
    self->speedVel = 0.0f;
    self->speed = 0.0f;
    self->gravityVel = 0.0f;
    self->impulseVel = 0.0f;
    Vec3Zero(&self->impulse);
    Vec3Zero(&self->velocity);
    Vec3Zero(&self->slide);
}
