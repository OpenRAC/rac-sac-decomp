/* MAGNABOOTS_UpdateHeading__FP6PLAYERP4VEC4 -- 1132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the player's heading towards the wanted direction with an eased speed,
 * keeps it in the plane of the given up vector and returns the angle left.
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

typedef struct EasedValue {
    float value;                /* 0x00 */
    float target;               /* 0x04 */
    float speed;                /* 0x08 */
    float accel;                /* 0x0C */
    float decel;                /* 0x10 */
    float maxSpeed;             /* 0x14 */
} EasedValue;

typedef struct PLAYER {
    char pad_000[0x20];
    VEC4 forward;               /* 0x020 */
    char pad_030[0xC8];
    VEC4 heading;               /* 0x0F8 */
    VEC4 wanted;                /* 0x108 */
    float turnSpeed;            /* 0x118 */
    char pad_11C[0xC];
    float turnAccel;            /* 0x128 */
    float turnDecel;            /* 0x12C */
    float turnMaxSpeed;         /* 0x130 */
    char pad_134[0x18];
    EasedValue turn;            /* 0x14C */
    float stick;                /* 0x164 */
    char pad_168[0x4];
    float side;                 /* 0x16C */
} PLAYER;

extern float sqrtf(float x);
extern float VEC_AngleBetweenVectors__FPC4VEC3T0b(const VEC3 *a, const VEC3 *b, int n);
extern void GU_AccelDescel__FPffT0fff(float *value, float target, float *speed, float accel, float decel, float maxSpeed);
extern void GU_AccelDescel_Ang__FPffT0fff(float *value, float target, float *speed, float accel, float decel, float maxSpeed);
extern void VEC_RotateVecTowardsVec__FP4VEC4PC4VEC4T1f(VEC4 *out, const VEC4 *from, const VEC4 *to, float angle);

static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *in, const VEC3 *other)
{
    float square = in->x * in->x + in->y * in->y + in->z * in->z;
    float scale;

    if (square < 9.5367431640625e-07f) {
        out->x = other->x;
        out->y = other->y;
        out->z = other->z;
    } else {
        scale = 1.0f / sqrtf(square);
        out->x = scale * in->x;
        out->y = scale * in->y;
        out->z = scale * in->z;
    }
}

static __inline__ void Normalize(VEC4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 9.5367431640625e-07f) {
        return;
    }
    scale = 1.0f / sqrtf(square);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

static __inline__ void Offset(VEC4 *out, const VEC4 *v, float amount)
{
    out->x = v->x + amount;
    out->y = v->y + amount;
    out->z = v->z + amount;
    out->w = 0.0f;
}

static __inline__ float Dot(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC4 *v, float k)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static __inline__ void Subtract(VEC4 *out, const VEC3 *v)
{
    out->x = out->x - v->x;
    out->y = out->y - v->y;
    out->z = out->z - v->z;
}

float MAGNABOOTS_UpdateHeading__FP6PLAYERP4VEC4(PLAYER *player, VEC4 *up)
{
    VEC4 heading;
    VEC4 wanted;
    VEC4 nudged;
    VEC4 along;
    float step;
    float angle;
    float size;
    float speed;
    VEC4 *from;

    NormalizeOr((VEC3 *)&heading, (VEC3 *)&player->heading, (VEC3 *)&player->forward);
    NormalizeOr((VEC3 *)&wanted, (VEC3 *)&player->wanted, (VEC3 *)&player->forward);
    angle = VEC_AngleBetweenVectors__FPC4VEC3T0b((VEC3 *)&heading, (VEC3 *)&wanted, 1);
    from = &player->heading;
    size = __builtin_fabsf(angle);
    if (size < 0.017f || player->stick <= 0.0001f) {
        player->turn.speed = 0.0f;
        player->turnSpeed = 0.0f;
        return angle;
    }

    if (size > 3.12413931f) {
        Offset(&nudged, &player->heading, 0.001f);
        from = &nudged;
    }
    player->side = -(player->heading.x * player->wanted.z - player->heading.z * player->wanted.x);

    speed = 1.0f;
    if (player->stick < 1.0f) {
        speed = 0.1f;
        if (size > 1.5707964f) {
            speed = 0.3f;
        }
    }
    GU_AccelDescel__FPffT0fff(&player->turn.value, speed, &player->turn.speed,
        player->turn.accel, player->turn.decel, player->turn.maxSpeed);
    speed = player->turn.value;
    step = 0.0f;
    GU_AccelDescel_Ang__FPffT0fff(&step, angle, &player->turnSpeed,
        speed * player->turnAccel, player->turnDecel, player->turnMaxSpeed);
    VEC_RotateVecTowardsVec__FP4VEC4PC4VEC4T1f(&player->heading, from, &player->wanted, step);

    Scale((VEC3 *)&along, up, Dot(&player->heading, up));
    Subtract(&player->heading, (VEC3 *)&along);
    player->heading.w = 0.0f;
    Normalize(&player->heading);
    return size - __builtin_fabsf(step);
}
