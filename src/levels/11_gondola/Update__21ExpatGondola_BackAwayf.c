/* Update__21ExpatGondola_BackAwayf -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the expat inside the bounds of its gondola and breaks what it runs into,
 * then runs the basic back-away movement.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct ExpatState {
    char pad_00[0xF0];
    Moby *gondola;                  /* 0xF0 */
} ExpatState;

struct Moby {
    char pad_00[0x30];
    VEC3 position;                  /* 0x30 */
    char pad_3C[0x1C];
    ExpatState *state;              /* 0x58 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatGondola_BackAway {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} ExpatGondola_BackAway;

extern int Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(Moby *gondola, VEC3 *position,
                                                             int clamp);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float radius, float height,
                                                 unsigned int flags);
extern void Update__8BackAwayf(ExpatGondola_BackAway *self, float dt);

void Update__21ExpatGondola_BackAwayf(ExpatGondola_BackAway *self, float dt)
{
    Moby *moby = self->machine->moby;

    Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(moby->state->gondola, &moby->position, 1);
    GU_DamageBreakables__FPC7MATRIX4ffUi(moby, 0.1f, 0.45f, 0);
    Update__8BackAwayf(self, dt);
}
