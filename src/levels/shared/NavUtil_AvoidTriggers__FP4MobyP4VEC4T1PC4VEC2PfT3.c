/* NavUtil_AvoidTriggers__FP4MobyP4VEC4T1PC4VEC2PfT3 -- 792 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Goes through the triggers a collection moby links to and steers a direction along the
 * edge of each one the position is in. Gives up on an unknown shape. The retail code
 * tests whether a trigger is level but does the same thing in both cases, and it has the
 * same normalization in both branches of the test for a wanted distance.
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

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct Trigger {
    char pad_00[0x4];
    MATRIX4 matrix; /* 0x04 */
    char pad_44[0x44];
    unsigned char shape; /* 0x88 */
} Trigger;

typedef struct TriggerCollection {
    Trigger *triggers[0]; /* as many as the moby tells */
} TriggerCollection;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x5];
    unsigned char mode; /* 0x45, number of triggers */
    char pad_46[0xE];
    TriggerCollection *params; /* 0x54 */
} Moby;

extern float sqrtf(float x);
extern int TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(const Trigger *trigger, float *x, float *z);
extern void NavUtil_AvoidCubeTrigger__FPC7TriggerP4VEC4T1PC4VEC2Pf(const Trigger *trigger, VEC4 *direction, VEC4 *pos, const VEC2 *side, float *distance);

static __inline__ float Dot2(const VEC2 *a, const VEC2 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ float NormalizeLength(VEC2 *v)
{
    float scale = v->x * v->x + v->z * v->z;
    float length;
    float one = 1.0f;

    if (scale < 9.5367431640625e-07f) {
        return 0.0f;
    }
    length = sqrtf(scale);
    scale = one / length;
    v->x = scale * v->x;
    v->z = scale * v->z;
    return length;
}

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsNearZero(float value)
{
    Bool result;

    result.value = __builtin_fabsf(value) <= 9.99999975e-06f;
    return result;
}

/* Steers along the edge of a round trigger. */
static __inline__ void AvoidRound(const Trigger *trigger, VEC4 *direction, VEC4 *pos, float *distance, const VEC2 *heading)
{
    VEC2 offset;
    VEC2 tangent;
    float along;

    if (!(unsigned char)TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(trigger, &pos->x, &pos->z)) {
        return;
    }
    offset.x = pos->x - trigger->matrix.pos.x;
    offset.z = pos->z - trigger->matrix.pos.z;
    tangent.x = offset.z;
    tangent.z = -offset.x;
    if (distance != 0) {
        *distance = NormalizeLength(&tangent);
    } else {
        NormalizeLength(&tangent);
    }
    along = tangent.x * direction->x + tangent.z * direction->z;
    if (heading != 0 && along >= -0.15f && along <= 0.15f) {
        along = Dot2(&tangent, heading);
    }
    if (along < 0.0f) {
        direction->x = -tangent.x;
        direction->z = -tangent.z;
    } else {
        direction->x = tangent.x;
        direction->z = tangent.z;
    }
    direction->y = 0.0f;
}

int NavUtil_AvoidTriggers__FP4MobyP4VEC4T1PC4VEC2PfT3(Moby *collection, VEC4 *direction, VEC4 *pos, const VEC2 *side, float *distance, const VEC2 *heading)
{
    unsigned int count = collection->mode;
    unsigned int i;

    if (distance != 0) {
        *distance = 0.0f;
    }
    for (i = 0; i < count; i++) {
        Trigger *trigger = collection->params->triggers[i];

        if (trigger != 0) {
            unsigned int shape;

            if (IsNearZero(trigger->matrix.up.x).value) {
                shape = trigger->shape;
            } else {
                shape = trigger->shape;
            }
            if (shape == 2) {
                AvoidRound(trigger, direction, pos, distance, heading);
            } else if (shape == 0) {
                NavUtil_AvoidCubeTrigger__FPC7TriggerP4VEC4T1PC4VEC2Pf(trigger, direction, pos, side, distance);
            } else {
                return 0;
            }
        }
    }
    return 1;
}
