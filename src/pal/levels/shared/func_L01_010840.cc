/* func_L01_010840 -- 2260 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the free camera for one frame: finds the direction in which the target is pushed away
 * from the camera, moves the wanted angles and distance toward their targets, limits the step to
 * sixty units and stores the result. Returns the result of the target search.
 * The pointer to the up axis starts as null and is set where it is used: the first value is
 * never read. The raised last target and the difference between the two camera places are also
 * stored on the stack and not read back.
 */

extern "C" {

struct VEC3 {
    float x;
    float y;
    float z;
};

struct MATRIX33 {
    VEC3 row[3];
};

struct CameraTarget {
    float field_00;                 /* 0x00 */
    float field_04;                 /* 0x04 */
    float yaw;                      /* 0x08 */
    float pitch;                    /* 0x0C */
    float distance;                 /* 0x10 */
    float speed;                    /* 0x14 */
    unsigned char reset;            /* 0x18 */
};

struct Camera {
    char pad_000[0x40];
    unsigned long flags;            /* 0x040 */
    char pad_048[0xC];
    MATRIX33 axes;                  /* 0x054 */
    float side;                     /* 0x078 */
    char pad_07C[0x10];
    float height;                   /* 0x08C */
    char pad_090[0x10];
    float yaw;                      /* 0x0A0 */
    char pad_0A4[0x10];
    float pitch;                    /* 0x0B4 */
    char pad_0B8[0x14];
    float distance;                 /* 0x0CC */
    float baseDistance;             /* 0x0D0 */
    float field_0D4;
    float speed;                    /* 0x0D8 */
    float field_0DC;                /* 0x0DC */
    char pad_0E0[0x8C];
    VEC3 target;                    /* 0x16C */
    char pad_178[0x20];
    VEC3 lastTarget;                /* 0x198 */
    VEC3 lastMove;                  /* 0x1A4 */
    char pad_1B0[0xC0];
    float turn;                     /* 0x270 */
    char pad_274[0x10];
    float field_284;                /* 0x284 */
    float field_288;                /* 0x288 */
    char pad_28C[0x1C];
    float yawSpeed;                 /* 0x2A8 */
    float pitchSpeed;               /* 0x2AC */
    float field_2B0;
    float minDistance;              /* 0x2B4 */
    char pad_2B8[0xA4];
    VEC3 field_35C;                 /* 0x35C */
    VEC3 pushDirection;             /* 0x368 */
};

extern Camera D_L01_002D5BA0;
void func_L01_00B538(VEC3 *result, VEC3 *direction, const VEC3 *target, float yaw, float pitch, float distance);
void func_L01_00AD50(VEC3 *result, const MATRIX33 *axes, const VEC3 *target, float yaw, float pitch, float side, float height);
int func_L01_00FE50(CameraTarget *target);
float sqrtf(float value);

static __inline__ void VEC3_Subtract(VEC3 *result, const VEC3 *a, const VEC3 *b)
{
    result->x = a->x - b->x;
    result->y = a->y - b->y;
    result->z = a->z - b->z;
}

static __inline__ void VEC3_AddScaled(VEC3 *result, const VEC3 *a, const VEC3 *b, float scale)
{
    result->x = a->x + b->x * scale;
    result->y = a->y + b->y * scale;
    result->z = a->z + b->z * scale;
}

static __inline__ void VEC3_Scale(VEC3 *result, const VEC3 *a, float scale)
{
    result->x = scale * a->x;
    result->y = scale * a->y;
    result->z = scale * a->z;
}

static __inline__ float VEC3_Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float VEC3_DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    VEC3 delta;

    VEC3_Subtract(&delta, a, b);
    return VEC3_Dot(&delta, &delta);
}

static __inline__ float Sqrt(float value)
{
    float root = sqrtf(value);

    return root;
}

static __inline__ void VEC3_NormalizeNegative(VEC3 *result, const VEC3 *a, float lengthSquared)
{
    float scale = -1.0f / Sqrt(lengthSquared);

    VEC3_Scale(result, a, scale);
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.1415927f) {
        angle -= 6.2831855f;
    } else if (angle < -3.1415927f) {
        angle += 6.2831855f;
    }
    return angle;
}

static __inline__ float MaxF(float a, float b)
{
    return (a + b + __builtin_fabsf(b - a)) * 0.5f;
}

static __inline__ float MinZero(float value)
{
    return (value - __builtin_fabsf(value)) * 0.5f;
}

static __inline__ float MaxZero(float value)
{
    return (value + __builtin_fabsf(value)) * 0.5f;
}

/* Adds a pull to a step without letting the step change its sign. */
static __inline__ float LimitStep(float step, float pull)
{
    if (step < 0.0f) {
        if (pull > 0.0f) {
            return MinZero(step + pull);
        } else {
            return step;
        }
    } else {
        if (pull < 0.0f) {
            return MaxZero(step + pull);
        } else {
            return step;
        }
    }
}

static __inline__ unsigned char Camera_GetFlag(const Camera *self, int bit)
{
    return (unsigned char)(self->flags >> bit) & 1;
}

static __inline__ int HasFreeUp(const Camera *self)
{
    int result = 0;

    if (Camera_GetFlag(self, 2)) {
        result = Camera_GetFlag(self, 6) ^ 1;
    }
    return result;
}

static __inline__ void Approach(float *value, const float *from, float part)
{
    *value = (*value - *from) * part + *from;
}

/* Keeps the part of a that runs along the axis. */
static __inline__ void VEC3_ProjectOn(VEC3 *result, const VEC3 *a, const VEC3 *axis)
{
    VEC3_Scale(result, axis, VEC3_Dot(a, axis));
}

static __inline__ void PlaceCamera(VEC3 *result, const VEC3 *target, float yaw, float pitch, float distance, float height)
{
    float ratio = distance / D_L01_002D5BA0.baseDistance;

    func_L01_00AD50(result, &D_L01_002D5BA0.axes, target, yaw, pitch, D_L01_002D5BA0.side * ratio, height * ratio);
}

}

/* The longest step of the camera in one update. */
#define STEP_LIMIT (1500.0f * (1.0f / 25.0f))

extern "C" int func_L01_010840(float yaw)
{
    const MATRIX33 *axes = &D_L01_002D5BA0.axes;
    VEC3 target;
    int result;

    VEC3_AddScaled(&target, &D_L01_002D5BA0.target, &axes->row[1], 0.3f);
    {
        VEC3 position;
        VEC3 direction;
        VEC3 wanted;
        VEC3 last;
        VEC3 move;
        VEC3 gap;
        float ratio;
        float moveLength;
        float gapLength;
        const VEC3 *up = 0;

        func_L01_00B538(&position, &direction, &target, D_L01_002D5BA0.yaw, D_L01_002D5BA0.pitch, D_L01_002D5BA0.distance);
        ratio = D_L01_002D5BA0.distance / D_L01_002D5BA0.baseDistance;
        func_L01_00AD50(&wanted, &D_L01_002D5BA0.axes, &target, yaw, D_L01_002D5BA0.pitch, D_L01_002D5BA0.side * ratio, (D_L01_002D5BA0.height - 0.3f) * ratio);
        VEC3_AddScaled(&last, &D_L01_002D5BA0.lastTarget, &D_L01_002D5BA0.axes.row[1], 0.3f);
        VEC3_Subtract(&move, &target, &last);
        VEC3_Subtract(&move, &move, &D_L01_002D5BA0.lastMove);
        VEC3_Subtract(&gap, &position, &wanted);
        moveLength = VEC3_Dot(&move, &move);
        gapLength = VEC3_Dot(&gap, &gap);
        if (gapLength < moveLength) {
            if (moveLength > 1.0000001e-6f) {
                VEC3_NormalizeNegative(&D_L01_002D5BA0.pushDirection, &move, moveLength);
            }
        } else if (gapLength > 1.0000001e-6f) {
            VEC3_NormalizeNegative(&D_L01_002D5BA0.pushDirection, &gap, gapLength);
        }
        if (!HasFreeUp(&D_L01_002D5BA0)) {
            VEC3 *push = &D_L01_002D5BA0.pushDirection;

            up = &D_L01_002D5BA0.axes.row[1];
            VEC3_ProjectOn(push, push, up);
        }
        D_L01_002D5BA0.field_35C = direction;
    }
    {
        CameraTarget goal;
        float oldYaw;
        float distance;
        float oldPitch;
        float step;
        float pitchStep;
        float turnStep;
        float turn;

        goal.reset = 0;
        oldYaw = D_L01_002D5BA0.yaw;
        distance = D_L01_002D5BA0.distance;
        oldPitch = D_L01_002D5BA0.pitch;
        goal.field_00 = D_L01_002D5BA0.field_284;
        goal.field_04 = D_L01_002D5BA0.field_288;
        goal.distance = distance;
        goal.speed = D_L01_002D5BA0.speed;
        goal.yaw = oldYaw;
        goal.pitch = oldPitch;
        result = func_L01_00FE50(&goal);
        step = LimitStep(WrapAngle(goal.yaw - oldYaw), D_L01_002D5BA0.yawSpeed);
        goal.yaw = oldYaw + step;
        D_L01_002D5BA0.yawSpeed = (D_L01_002D5BA0.yawSpeed + step) * 0.8f;
        pitchStep = LimitStep(goal.pitch - oldPitch, D_L01_002D5BA0.pitchSpeed);
        goal.pitch = oldPitch + pitchStep;
        D_L01_002D5BA0.pitchSpeed = (D_L01_002D5BA0.pitchSpeed + pitchStep) * 0.8f;
        turnStep = WrapAngle(goal.yaw - oldYaw);
        turn = D_L01_002D5BA0.turn;
        D_L01_002D5BA0.yaw -= turn;
        if (turn < 0.0f) {
            if (turnStep > 0.0f) {
                turn = MinZero(turn + turnStep);
            }
        } else if (turnStep < 0.0f) {
            turn = MaxZero(turn + turnStep);
        }
        D_L01_002D5BA0.yaw += turn;

        {
            float height = D_L01_002D5BA0.height - 0.3f;
            VEC3 from;
            VEC3 to;
            float length;

            PlaceCamera(&from, &target, D_L01_002D5BA0.yaw, D_L01_002D5BA0.pitch, D_L01_002D5BA0.distance, height);
            PlaceCamera(&to, &target, goal.yaw, goal.pitch, goal.distance, height);
            length = VEC3_DistanceSquared(&to, &from);
            if (length > STEP_LIMIT * STEP_LIMIT) {
                float part = STEP_LIMIT / Sqrt(length);

                goal.yaw = WrapAngle(D_L01_002D5BA0.yaw + WrapAngle(goal.yaw - D_L01_002D5BA0.yaw) * part);
                Approach(&goal.pitch, &D_L01_002D5BA0.pitch, part);
                Approach(&goal.distance, &D_L01_002D5BA0.distance, part);
            }
        }
        D_L01_002D5BA0.field_284 = goal.field_00;
        D_L01_002D5BA0.field_288 = goal.field_04;
        D_L01_002D5BA0.yaw = goal.yaw;
        D_L01_002D5BA0.pitch = goal.pitch;
        D_L01_002D5BA0.distance = MaxF(goal.distance, D_L01_002D5BA0.minDistance);
        D_L01_002D5BA0.speed = goal.speed;
        if (goal.reset) {
            D_L01_002D5BA0.speed = 0.0f;
            D_L01_002D5BA0.field_0DC = 12.5f;
        }
    }
    return result;
}
