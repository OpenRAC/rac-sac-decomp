/* PLAYER_SetTarget__FP6PLAYERf -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the player the target of the game and, when it can be aimed at by enemies, of
 * its enemy target entry too, with the given aim height.
 */

typedef struct Moby Moby;

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float m[4][4];
} MATRIX4;

typedef union {
    MATRIX4 matrix;
    struct {
        char pad_00[0x30];
        VEC3 pos; /* 0x30 */
    } part;
} Placement;

typedef struct {
    Placement placement; /* 0x000 */
    char pad_040[0x220];
    Moby *moby;         /* 0x260 */
    unsigned int flags; /* 0x264 */
    char pad_268[0x3C];
    unsigned int enemyTarget; /* 0x2A4 */
} PLAYER;

extern void GAMETARGET_SetTargetPos__FPC4VEC3(const VEC3 *pos);
extern void GAMETARGET_SetTargetMatrix__FPC7MATRIX4(const MATRIX4 *matrix);
extern void GAMETARGET_SetTargetMoby__FP4Moby(Moby *moby);
extern void ENEMYTARGET_SetTargetPos__FUiPC4VEC3(unsigned int id, const VEC3 *pos);
extern void ENEMYTARGET_SetTargetMatrix__FUiPC7MATRIX4(unsigned int id, const MATRIX4 *matrix);
extern void ENEMYTARGET_SetTargetMoby__FUiP4Moby(unsigned int id, Moby *moby);
extern void ENEMYTARGET_SetTargetAimOffsetY__FUif(unsigned int id, float offset);

void PLAYER_SetTarget__FP6PLAYERf(PLAYER *self, float aimOffset)
{
    GAMETARGET_SetTargetPos__FPC4VEC3(&self->placement.part.pos);
    GAMETARGET_SetTargetMatrix__FPC7MATRIX4(&self->placement.matrix);
    GAMETARGET_SetTargetMoby__FP4Moby(self->moby);
    if (self->flags & 0x400) {
        ENEMYTARGET_SetTargetPos__FUiPC4VEC3(self->enemyTarget, &self->placement.part.pos);
        ENEMYTARGET_SetTargetMatrix__FUiPC7MATRIX4(self->enemyTarget, &self->placement.matrix);
        ENEMYTARGET_SetTargetMoby__FUiP4Moby(self->enemyTarget, self->moby);
        ENEMYTARGET_SetTargetAimOffsetY__FUif(self->enemyTarget, aimOffset);
    }
}
