/* Update__29AmoeboidSmall_MoveToAttackPosf -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks the objects around the small enemy, then moves it on to its attack position.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct ControlledMoveToAttackPos {
    int f0;                                 /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} ControlledMoveToAttackPos;

typedef struct AmoeboidSmall_MoveToAttackPos {
    ControlledMoveToAttackPos base;
} AmoeboidSmall_MoveToAttackPos;

extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const MATRIX4 *matrix, float height, float length, unsigned int flags);
extern void Update__25ControlledMoveToAttackPosf(ControlledMoveToAttackPos *self, float dt);

void Update__29AmoeboidSmall_MoveToAttackPosf(AmoeboidSmall_MoveToAttackPos *self, float dt)
{
    GU_DamageBreakables__FPC7MATRIX4ffUi(&self->base.machine->moby->matrix, 0.3f, 0.3f, 0);
    Update__25ControlledMoveToAttackPosf(&self->base, dt);
}
