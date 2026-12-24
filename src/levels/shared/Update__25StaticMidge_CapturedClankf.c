/* Update__25StaticMidge_CapturedClankf -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the midge turned towards the captured Clank.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct MATRIX4 MATRIX4;

typedef struct SpringParams SpringParams;

typedef struct TurnData {
    float speed;                    /* 0x00 */
    float angle;                    /* 0x04 */
} TurnData;

typedef struct StateContext {
    char pad_00[0xC];
    TurnData *data;                 /* 0x0C */
    MATRIX4 *matrix;                /* 0x10, the midge itself: its matrix comes first */
} StateContext;

typedef struct StaticMidge_CapturedClank {
    char pad_00[4];
    StateContext *context;          /* 0x04 */
} StaticMidge_CapturedClank;

extern const SpringParams D_L19_002BC454;

extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, VEC3 *pos);
extern float GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(MATRIX4 *matrix, float *speed, float *angle, const VEC3 *target, const SpringParams *spring);

void Update__25StaticMidge_CapturedClankf(StaticMidge_CapturedClank *self, float dt)
{
    MATRIX4 *matrix = self->context->matrix;
    TurnData *data = self->context->data;
    VEC3 target;

    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
    GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(matrix, &data->speed, &data->angle, &target, &D_L19_002BC454);
}
