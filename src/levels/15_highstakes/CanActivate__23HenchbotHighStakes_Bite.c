/* CanActivate__23HenchbotHighStakes_Bite -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The henchbot can bite when it has a target less than one unit away on the ground plane.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct HenchbotState {
    char pad_00[0x54];
    Moby *target;                   /* 0x54 */
} HenchbotState;

struct Moby {
    char pad_00[0x30];
    VEC3 position;                  /* 0x30 */
    char pad_3C[0x1C];
    HenchbotState *state;           /* 0x58 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct HenchbotHighStakes_Bite {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} HenchbotHighStakes_Bite;

int CanActivate__23HenchbotHighStakes_Bite(HenchbotHighStakes_Bite *self)
{
    Moby *moby = self->machine->moby;
    Moby *target = moby->state->target;
    float dx;
    float dz;

    if (target == 0)
        return 0;
    dx = moby->position.x - target->position.x;
    dz = moby->position.z - target->position.z;
    return dx * dx + dz * dz < 1.0f;
}
