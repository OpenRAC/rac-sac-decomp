/* Begin__25ArenaAmoeboidSmall_Budded -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the looping budded animation and holds the bud on its parent for a few frames.
 */

typedef struct AnimData AnimData;

typedef struct SmallState {
    char pad_00[0x48];
    int holdFrames;                 /* 0x48 */
} SmallState;

typedef struct Moby {
    char pad_00[0x58];
    SmallState *state;              /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ArenaAmoeboidSmall_Budded {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    char pad_08[4];
    unsigned char landed;           /* 0x0C */
} ArenaAmoeboidSmall_Budded;

extern const AnimData D_L03_002D4598;

extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ArenaAmoeboidSmall_Budded *self, const AnimData *anim,
    int restart, int loop, float time);

void Begin__25ArenaAmoeboidSmall_Budded(ArenaAmoeboidSmall_Budded *self)
{
    StateMachine *machine;

    BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, &D_L03_002D4598, 0, 1, 0.0f);
    machine = self->machine;
    self->landed = 0;
    machine->moby->state->holdFrames = 12;
}
