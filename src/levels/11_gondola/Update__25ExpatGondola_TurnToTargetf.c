/* Update__25ExpatGondola_TurnToTargetf -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the expat inside the bounds of its gondola, if it is on one, then runs the basic
 * turn to the target. The result of the bounds check is not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct Moby;

typedef struct ExpatData {
    char pad_00[0xF0];
    struct Moby *gondola;           /* 0xF0 */
} ExpatData;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    ExpatData *data;                /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatGondola_TurnToTarget {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} ExpatGondola_TurnToTarget;

extern int Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(Moby *gondola, VEC3 *position, int clamp);
extern void Update__17BasicTurnToTargetf(ExpatGondola_TurnToTarget *self, float dt);

void Update__25ExpatGondola_TurnToTargetf(ExpatGondola_TurnToTarget *self, float dt)
{
    Moby *moby = self->machine->moby;
    ExpatData *data = moby->data;

    if (data->gondola != 0)
        Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(data->gondola, &moby->pos, 1);
    Update__17BasicTurnToTargetf(self, dt);
}
