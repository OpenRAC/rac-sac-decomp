/* Navigate_CalcSpeed__FP8NavigatePC4VEC3PC14NavigateParamsUi -- 360 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Eases the speed towards the wanted one. With flag 0x40 the wanted speed drops
 * gradually over the last unit in front of the target. The retail code has the same
 * plain update in both of the other branches.
 */

typedef struct VEC2 {
    float x;
    float z;
} VEC2;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct SpringParams {
    float acceleration; /* 0x0 */
    float deceleration; /* 0x4 */
    float maxSpeed; /* 0x8 */
} SpringParams;

typedef struct NavigateParams {
    SpringParams move; /* 0x00 */
    SpringParams turn; /* 0x0C */
    float speed; /* 0x18 */
} NavigateParams;

typedef struct Navigate {
    VEC2 target; /* 0x00 */
    float turnOffset; /* 0x08 */
    float turnSpeed; /* 0x0C */
    struct Trigger *trigger; /* 0x10 */
    struct Curve *curve; /* 0x14 */
    struct Moby *avoid; /* 0x18 */
    float speed; /* 0x1C */
    float acceleration; /* 0x20 */
    char pad_24[0x4];
    const struct NavigateVTable *vtable; /* 0x28 */
    void *userData; /* 0x2C */
    unsigned char unk_30; /* 0x30 */
    unsigned char mode; /* 0x31 */
} Navigate;

extern float sqrtf(float x);
extern void GU_AccelDescelFrameCorrect__FPffT0fff(float *value, float target, float *speed, float acceleration, float deceleration, float maxSpeed);

static __inline__ float DistanceSquared(const VEC2 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ float Lerp(float from, float to, float t)
{
    return (to - from) * t + from;
}

static __inline__ void Accelerate(Navigate *self, float speed, const NavigateParams *params)
{
    GU_AccelDescelFrameCorrect__FPffT0fff(
        &self->speed, speed, &self->acceleration, params->move.acceleration, params->move.deceleration, params->move.maxSpeed);
}

void Navigate_CalcSpeed__FP8NavigatePC4VEC3PC14NavigateParamsUi(Navigate *self, const VEC3 *pos, const NavigateParams *params, unsigned int flags)
{
    if ((flags & 0x40) && params->speed > 1.0f / 25.0f) {
        float distance2 = DistanceSquared(&self->target, pos);
        float inner = self->speed + 0.075f;
        float outer = inner + 1.0f;

        if (distance2 > inner * inner && distance2 < outer * outer) {
            Accelerate(self, Lerp(1.0f / 25.0f, params->speed, sqrtf(distance2) - inner), params);
        } else {
            Accelerate(self, params->speed, params);
        }
    } else {
        GU_AccelDescelFrameCorrect__FPffT0fff(
            &self->speed, params->speed, &self->acceleration,
            params->move.acceleration, params->move.deceleration, params->move.maxSpeed);
    }
}
