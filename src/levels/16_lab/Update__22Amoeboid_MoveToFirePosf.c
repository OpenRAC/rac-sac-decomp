/* Update__22Amoeboid_MoveToFirePosf -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks the objects around the enemy, then moves it on to its firing position.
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

typedef struct ControlledMoveToFirePos {
    int f0;                                 /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} ControlledMoveToFirePos;

typedef struct Amoeboid_MoveToFirePos {
    ControlledMoveToFirePos base;
} Amoeboid_MoveToFirePos;

extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const MATRIX4 *matrix, float height, float length, unsigned int flags);
extern void Update__23ControlledMoveToFirePosf(ControlledMoveToFirePos *self, float dt);

void Update__22Amoeboid_MoveToFirePosf(Amoeboid_MoveToFirePos *self, float dt)
{
    GU_DamageBreakables__FPC7MATRIX4ffUi(&self->base.machine->moby->matrix, 0.9f, 0.9f, 0);
    Update__23ControlledMoveToFirePosf(&self->base, dt);
}
