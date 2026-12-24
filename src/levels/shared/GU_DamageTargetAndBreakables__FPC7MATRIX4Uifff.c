/* GU_DamageTargetAndBreakables__FPC7MATRIX4Uifff -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages the breakable objects inside a cylinder, then the target of the attack.
 * Returns the result for the target.
 */

typedef struct MATRIX4 MATRIX4;

extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const MATRIX4 *matrix, float height, float radius, unsigned int flags);
extern int GU_DamageTarget__FPC7MATRIX4Uifff(const MATRIX4 *matrix, unsigned int damageType, float height,
    float radiusSq, float damage);

int GU_DamageTargetAndBreakables__FPC7MATRIX4Uifff(const MATRIX4 *matrix, unsigned int damageType, float height,
    float radius, float damage)
{
    GU_DamageBreakables__FPC7MATRIX4ffUi(matrix, height, radius, 0);
    return GU_DamageTarget__FPC7MATRIX4Uifff(matrix, damageType, height, radius * radius, damage);
}
