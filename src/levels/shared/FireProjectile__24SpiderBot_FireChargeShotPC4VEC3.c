/* FireProjectile__24SpiderBot_FireChargeShotPC4VEC3 -- 540 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires the charged shot: it keeps the heading of the spider bot and takes its
 * slope from the direction to a point just above the target.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct SpiderBotState {
    char pad_000[0x464];
    unsigned int chargeSound;       /* 0x464 */
} SpiderBotState;

typedef struct Moby {
    char pad_00[0x20];
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    SpiderBotState *state;          /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct SpiderBot_FireChargeShot {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    char pad_08[0x18];
    Moby *shot;                     /* 0x20 */
} SpiderBot_FireChargeShot;

extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void ArenaSpiderbotShot_FireCharge__FP4MobyPC4VEC3T1(Moby *shot, const VEC3 *position, const VEC3 *direction);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern float sqrtf(float x);

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, float scale, const VEC3 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

/* Returns whether the vector was long enough to be normalized. */
static __inline__ unsigned char Normalize(VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;

    if (len2 < 9.5367431640625e-07f) {
        return 0;
    }
    length = sqrtf(len2);
    Scale(v, 1.0f / length, v);
    return 1;
}

void FireProjectile__24SpiderBot_FireChargeShotPC4VEC3(SpiderBot_FireChargeShot *self, const VEC3 *position)
{
    Moby *moby = self->machine->moby;
    SpiderBotState *state = moby->state;

    if (self->shot != 0) {
        VEC3 forward;
        VEC3 direction;

        Copy3(&forward, (const VEC3 *)&moby->forward);
        Subtract(&direction, ENEMYTARGET_GetTargetPos__FUi(0), position);
        direction.y += 0.35f;
        if (Normalize(&forward) && Normalize(&direction)) {
            forward.y = direction.y;
            ArenaSpiderbotShot_FireCharge__FP4MobyPC4VEC3T1(self->shot, position, &forward);
            self->shot = 0;
        }
        MOBY_StopSound__FUi(state->chargeSound);
    }
}
