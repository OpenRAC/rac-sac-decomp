/* FireProjectile__19LizardThug_FireShotPC4VEC3 -- 684 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires a shot from the given point: straight ahead of the enemy, but pitched towards
 * the target's position on the floor, and alerts the homing beacon if one is active.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby Moby;

typedef struct {
    char pad_00[0xA4];
    Moby *beacon;               /* 0xA4 */
} LizardThugState;

struct Moby {
    char pad_00[0x20];
    VEC3 forward;               /* 0x20 */
    char pad_2C[0x45 - 0x2C];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x58 - 0x46];
    LizardThugState *state;     /* 0x58 */
};

typedef struct {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct {
    void *vtable;
    StateMachine *machine;      /* 0x04 */
} LizardThug_FireShot;

extern float sqrtf(float x);
extern void ENEMYTARGET_GetAimPos__FUiP4VEC3(unsigned int index, VEC3 *out);
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *position, float height, float *floor, int snap);
extern void ArenaLizardThugShot_Fire__FP4MobyPC4VEC3T1(Moby *moby, const VEC3 *origin, const VEC3 *dir);
extern void ArenaLizardThugHomingBeacon_AlertShot__FP4Moby(Moby *beacon);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ unsigned char TryNormalize(VEC3 *out, const VEC3 *in)
{
    float lengthSq = in->x * in->x + in->y * in->y + in->z * in->z;
    float length;

    if (lengthSq < 9.53674316e-07f)
        return 0;
    length = sqrtf(lengthSq);
    Scale(out, in, 1.0f / length);
    return 1;
}

static __inline__ int IsInMode(const Moby *moby, int mode)
{
    return moby->mode == mode;
}

void FireProjectile__19LizardThug_FireShotPC4VEC3(LizardThug_FireShot *self, const VEC3 *origin)
{
    Moby *moby = self->machine->moby;
    LizardThugState *state = moby->state;
    VEC3 dir;
    VEC3 toTarget;
    VEC3 target;
    VEC3 aim;

    Copy(&dir, &moby->forward);
    ENEMYTARGET_GetAimPos__FUiP4VEC3(0, &aim);
    Copy(&target, ENEMYTARGET_GetTargetPos__FUi(0));
    GU_ClampToFloor__FP4VEC3fPfb(&target, 6.0f, 0, 1);
    Add(&target, &target, &aim);
    Subtract(&target, &target, ENEMYTARGET_GetTargetPos__FUi(0));
    Subtract(&toTarget, &target, origin);
    if (TryNormalize(&dir, &dir) && TryNormalize(&toTarget, &toTarget)) {
        dir.y = toTarget.y;
        ArenaLizardThugShot_Fire__FP4MobyPC4VEC3T1(moby, origin, &dir);
        if (state->beacon != 0 && IsInMode(state->beacon, 3))
            ArenaLizardThugHomingBeacon_AlertShot__FP4Moby(state->beacon);
    }
}
