/* Update__18ExpatGondola_Meleef -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the expat inside the enemy bounds of its gondola, then runs the common
 * melee update.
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

typedef struct ExpatGondola_Melee {
    char pad_00[0x4];
    StateMachine *machine;      /* 0x04 */
} ExpatGondola_Melee;

extern int Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(Moby *gondola, VEC3 *position, int clamp);
extern void Update__16ConditionalMeleef(ExpatGondola_Melee *self, float dt);

void Update__18ExpatGondola_Meleef(ExpatGondola_Melee *self, float dt)
{
    Moby *moby = self->machine->moby;

    Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(moby->state->gondola, &moby->pos, 1);
    Update__16ConditionalMeleef(self, dt);
}
