/* Update__21StaticMidge_Defensivef -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks the breakable objects around the enemy, then runs the common
 * defensive update.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct StaticMidge_Defensive {
    char pad_00[0x4];
    StateMachine *machine;          /* 0x04 */
} StaticMidge_Defensive;

extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC3 *pos, float radius, unsigned int flags);
extern void Update__14AlertDefensivef(void *self, float dt);

void Update__21StaticMidge_Defensivef(StaticMidge_Defensive *self, float dt)
{
    GU_DamageBreakables__FPC4VEC3fUi(&self->machine->moby->pos, 0.5f, 0);
    Update__14AlertDefensivef(self, dt);
}
