/* PirateCannoneer_Init__FP4Moby -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a cannoneer: its animation callback, an empty particle count and the
 * model scale. The object's scale is first
 * copied to a local that is overwritten before it is read; the original code does
 * this too.
 *
 * Adapted from rac-sac-decomp src/levels/23_qwark/PirateMelee_Init__FP4Moby.c.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct Moby Moby;

typedef union AVec3 {
    u128 q;
    struct {
        float x;                /* 0x00 */
        float y;                /* 0x04 */
        float z;                /* 0x08 */
    } v;
} AVec3;

typedef struct ApeObj {
    char pad_00[0x90];
    AVec3 scale;                /* 0x90 */
    unsigned long long unk_A0_0 : 34;   /* 0xA0 */
    unsigned long long scaled : 1;
    unsigned long long unk_A0_35 : 29;
} ApeObj;

typedef struct Sub {
    char pad_00[0xB0];
    void (*postAnim)(Moby *moby);   /* 0xB0 */
} Sub;

typedef struct ParticleGroup {
    char pad_00[0x28];
    int unk_28;                 /* 0x28 */
} ParticleGroup;

struct Moby {
    char pad_00[0x48];
    Sub *sub;                   /* 0x48 */
    ApeObj *object;             /* 0x4C */
    char pad_50[8];
    ParticleGroup *state;       /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags;   /* 0x74 */
};

extern const AVec3 _10AVec3Const$ONE;
extern void PirateCannoneer_PostAnimCallback__FP4Moby(Moby *self);
extern void Dirty__6ApeObj(ApeObj *object);

static __inline__ void SetVec(AVec3 *a, float x, float y, float z)
{
    a->v.x = x;
    a->v.y = y;
    a->v.z = z;
}

static __inline__ unsigned char IsNear(float a, float b, float epsilon)
{
    if (!(__builtin_fabsf(a - b) < epsilon))
        return 0;
    return 1;
}

static __inline__ void SetUnitScale(ApeObj *object, unsigned char unit)
{
    object->scaled = !unit;
}

/* Notes whether the scale is anything but one. */
static __inline__ void UpdateUnitScale(ApeObj *object, const AVec3 *a, const AVec3 *b, float epsilon)
{
    SetUnitScale(object, IsNear(a->v.x, b->v.x, epsilon) && IsNear(a->v.y, b->v.y, epsilon)
        && IsNear(a->v.z, b->v.z, epsilon));
}

static __inline__ void SetScale(ApeObj *object, const AVec3 *scale)
{
    object->scale.q = scale->q;
    UpdateUnitScale(object, &object->scale, &_10AVec3Const$ONE, 0.00001f);
    Dirty__6ApeObj(object);
}

int PirateCannoneer_Init__FP4Moby(Moby *self)
{
    ParticleGroup *group = self->state;

    self->drawFlags = 0xFFF8;
    self->sub->postAnim = PirateCannoneer_PostAnimCallback__FP4Moby;
    group->unk_28 = 0;
    if (self->object != 0) {
        AVec3 scale;
        AVec3 value;

        scale.q = self->object->scale.q;
        SetVec(&value, 1.6f, 1.6f, 1.6f);
        scale.q = value.q;
        SetScale(self->object, &scale);
    }
    return 1;
}
