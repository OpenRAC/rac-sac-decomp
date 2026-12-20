/* GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the position of an enemy target and rotates the matrix towards it.
 */

struct MATRIX4;
struct VEC3;
struct SpringParams;

extern struct VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int target);
extern void GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(struct MATRIX4 *mtx, float *angle,
                                                                       float *speed, const struct VEC3 *pos,
                                                                       const struct SpringParams *params);

void GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(struct MATRIX4 *mtx, float *angle, float *speed,
                                                              unsigned int target,
                                                              const struct SpringParams *params)
{
    GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(mtx, angle, speed,
                                                               ENEMYTARGET_GetTargetPos__FUi(target), params);
}
