/* CanActivate__10Piggy_Bite -- 376 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the piggy may bite. While it is biting, until the animation ends; otherwise, when its target is at most one unit away and in front of it.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct Moby Moby;

typedef struct PiggyState {
    char pad_00[0x68];
    Moby *target;                   /* 0x68 */
    char pad_6C[4];
    unsigned char transformed;      /* 0x70 */
} PiggyState;

struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    PiggyState *state;              /* 0x58 */
};

typedef struct Piggy_Bite Piggy_Bite;

typedef struct StateMachine {
    char pad_00[4];
    Piggy_Bite *active;             /* 0x04 */
    char pad_08[8];
    Moby *moby;                     /* 0x10 */
} StateMachine;

struct Piggy_Bite {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
};

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int check_loop);
extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern float sqrtf(float x);

/* Makes the vector one unit long and returns the length it had. */
static __inline__ float Normalize(VEC2 *v)
{
    float scale = v->x * v->x + v->y * v->y;
    float one = 1.0f;
    float length;

    if (scale < 9.5367432e-07f) {
        return 0.0f;
    }
    length = sqrtf(scale);
    scale = one / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    return length;
}

int CanActivate__10Piggy_Bite(Piggy_Bite *self)
{
    StateMachine *machine = self->machine;
    Moby *moby = machine->moby;

    if (machine->active == self) {
        return (unsigned char)(MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1) ^ 1);
    } else {
        PiggyState *state = moby->state;

        if (!state->transformed && GADGET_IsModInstalled__FUiUi(8, 0x13) && state->target != 0) {
            Moby *target = state->target;
            VEC2 dir;
            float distance;

            dir.x = target->pos.x - moby->pos.x;
            dir.y = target->pos.z - moby->pos.z;
            distance = Normalize(&dir);
            if (!(moby->forward.x * dir.x + moby->forward.z * dir.y < 0.9f) && distance <= 1.0f) {
                return 1;
            }
        }
        return 0;
    }
}
