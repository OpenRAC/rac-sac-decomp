/* Update__24DroneStrafeTowardsTargetf -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the base strafe update, then damages the breakable objects around the
 * drone.
 */

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    int field_00;                   /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} State;

extern void Update__19StrafeTowardsTargetf(State *self, float dt);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const MATRIX4 *matrix, float radius, float height, unsigned int flags);

void Update__24DroneStrafeTowardsTargetf(State *self, float dt)
{
    Moby *moby = self->machine->moby;

    Update__19StrafeTowardsTargetf(self, dt);
    GU_DamageBreakables__FPC7MATRIX4ffUi(&moby->matrix, 0.5f, 0.5f, 0);
}
