/* EnemyController_UpdateMoveAway__FP4MobyUiPC14NavigateParams -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves one controlled enemy away along its stored direction: it turns
 * towards the direction first, then walks along the floor. Returns 1 when
 * the walk reports a result; the game first reduces that result to a yes/no
 * value and then tests it.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_16CB60.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct SpringParams {
    float field_00;
    float field_04;
} SpringParams;

typedef struct NavigateParams {
    char pad_00[0xC];
    SpringParams turn; /* 0x0C */
} NavigateParams;

typedef struct Navigate {
    char pad_00[0x8];
    float field_08; /* 0x08 */
    VEC3 field_0C;  /* 0x0C */
} Navigate;

typedef struct EnemySlot {
    MATRIX4 *matrix;    /* 0x00 */
    Navigate *navigate; /* 0x04 */
    float dirX;         /* 0x08 */
    float dirZ;         /* 0x0C */
    char pad_10[0x10];
} EnemySlot;

typedef struct Moby {
    char pad_00[0x58];
    EnemySlot *state; /* 0x58 */
} Moby;

extern void GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(MATRIX4 *matrix, float *speed, void *turn,
                                                                    const VEC3 *dir, const SpringParams *spring);
extern int Navigate_MoveAlongFloor__FP8NavigateP7MATRIX4PC14NavigateParamsPC4VEC3Ui(
    Navigate *navigate, MATRIX4 *matrix, const NavigateParams *params, const VEC3 *dir, unsigned int flags);

int EnemyController_UpdateMoveAway__FP4MobyUiPC14NavigateParams(Moby *moby, unsigned int index,
                                                                const NavigateParams *params)
{
    EnemySlot *slot;
    MATRIX4 *matrix;
    Navigate *navigate;
    VEC3 *forward;
    VEC3 dir;
    float dot;

    slot = &moby->state[index];
    matrix = slot->matrix;
    navigate = slot->navigate;
    forward = (VEC3 *)&matrix->row[2];
    dir.x = slot->dirX;
    dir.z = slot->dirZ;
    dir.y = 0.0f;
    dot = dir.x * forward->x + forward->y * dir.y + dir.z * forward->z;
    if (dot < 0.8f) {
        GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(matrix, &navigate->field_08, &navigate->field_0C, &dir,
                                                                &params->turn);
    } else {
        int moved = Navigate_MoveAlongFloor__FP8NavigateP7MATRIX4PC14NavigateParamsPC4VEC3Ui(navigate, matrix, params,
                                                                                             forward, 0) != 0;

        if (moved) {
            return 1;
        }
    }
    return 0;
}
