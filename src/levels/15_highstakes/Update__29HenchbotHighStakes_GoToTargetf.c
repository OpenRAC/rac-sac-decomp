/* Update__29HenchbotHighStakes_GoToTargetf -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks towards the target and breaks the breakable objects on the way.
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
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} State;

extern void Update__18HenchbotGoToTargetf(State *self, float dt);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const MATRIX4 *matrix, float radius, float height, unsigned int flags);

void Update__29HenchbotHighStakes_GoToTargetf(State *self, float dt)
{
    Moby *moby = self->machine->moby;

    Update__18HenchbotGoToTargetf(self, dt);
    GU_DamageBreakables__FPC7MATRIX4ffUi(&moby->matrix, 0.4f, 0.4f, 0);
}
