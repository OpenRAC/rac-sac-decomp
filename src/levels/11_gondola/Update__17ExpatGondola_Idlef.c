/* Update__17ExpatGondola_Idlef -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the idle animation and keeps the expat inside the enemy bounds of the
 * gondola it stands on.
 */

typedef struct VEC3 {
    float x;                    /* 0x0 */
    float y;                    /* 0x4 */
    float z;                    /* 0x8 */
} VEC3;

typedef struct ExpatState {
    char pad_00[0xF0];
    struct Moby *gondola;       /* 0xF0 */
} ExpatState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x1C];
    struct ExpatState *state;   /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    void *data;                 /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct ExpatGondola_Idle {
    char pad_00[0x4];
    StateMachine *machine;      /* 0x04 */
} ExpatGondola_Idle;

extern void ExpatShared_UpdateIdleAnim__FP4Mobyf(Moby *moby, float blend);
extern int Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(Moby *gondola, VEC3 *position, int clamp);

void Update__17ExpatGondola_Idlef(ExpatGondola_Idle *self, float dt)
{
    Moby *moby = self->machine->moby;
    ExpatState *state = moby->state;

    ExpatShared_UpdateIdleAnim__FP4Mobyf(moby, 0.12f);
    if (state->gondola != 0) {
        Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(state->gondola, &moby->pos, 1);
    }
}
