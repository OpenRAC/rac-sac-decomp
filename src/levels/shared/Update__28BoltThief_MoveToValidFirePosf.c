/* Update__28BoltThief_MoveToValidFirePosf -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks the breakable objects around the enemy, then runs the common
 * move to fire position update.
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

typedef struct BoltThief_MoveToValidFirePos {
    char pad_00[0x4];
    StateMachine *machine;          /* 0x04 */
} BoltThief_MoveToValidFirePos;

extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC3 *pos, float radius, unsigned int flags);
extern void Update__21MoveToValidFirePosLOSf(void *self, float dt);

void Update__28BoltThief_MoveToValidFirePosf(BoltThief_MoveToValidFirePos *self, float dt)
{
    GU_DamageBreakables__FPC4VEC3fUi(&self->machine->moby->pos, 0.75f, 0);
    Update__21MoveToValidFirePosLOSf(self, dt);
}
