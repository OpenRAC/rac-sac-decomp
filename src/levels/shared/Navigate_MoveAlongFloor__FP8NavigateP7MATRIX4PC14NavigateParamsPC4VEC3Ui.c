/* Navigate_MoveAlongFloor__FP8NavigateP7MATRIX4PC14NavigateParamsPC4VEC3Ui -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Eases the navigator's along-floor speed toward its target with the
 * navigation parameters, then moves the matrix along the floor.
 * Returns the result of the move.
 */

typedef struct VEC3 VEC3;
typedef struct MATRIX4 MATRIX4;

typedef struct NavigateParams {
    float v00;                  /* 0x00 */
    float v04;                  /* 0x04 */
    float v08;                  /* 0x08 */
    char pad_0C[0xC];
    float v18;                  /* 0x18 */
} NavigateParams;

typedef struct Navigate {
    char pad_00[0x1C];
    float speed_1C;             /* 0x1C */
    float accel_20;             /* 0x20 */
} Navigate;

extern void GU_AccelDescelFrameCorrect__FPffT0fff(float, float, float, float, void *, void *);
extern int Navigate_TransAlongFloor__FP8NavigateP7MATRIX4PC4VEC3fUi(Navigate *self, MATRIX4 *mtx, const VEC3 *vec, float amount, unsigned int flags);

int Navigate_MoveAlongFloor__FP8NavigateP7MATRIX4PC14NavigateParamsPC4VEC3Ui(Navigate *self, MATRIX4 *mtx, const NavigateParams *params, const VEC3 *vec, unsigned int flags)
{
    GU_AccelDescelFrameCorrect__FPffT0fff(params->v18, params->v00, params->v04, params->v08, &self->speed_1C, &self->accel_20);
    return Navigate_TransAlongFloor__FP8NavigateP7MATRIX4PC4VEC3fUi(self, mtx, vec, self->speed_1C, flags);
}
