/* SecurityLaserBeam_TypeInit__FP8MobyType -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises the security laser beam and builds the fixed Y-rotation
 * matrix stored in the module's data.
 */

struct MobyType;

extern void SecurityLaserBeam_Init__Fv(void);
extern void VEC_ConstructRotYMat3__FP7MATRIX3f(void *matrix, float angle);
extern char D_L01_003B26B0[];

void SecurityLaserBeam_TypeInit__FP8MobyType(struct MobyType *type)
{
    SecurityLaserBeam_Init__Fv();
    VEC_ConstructRotYMat3__FP7MATRIX3f(D_L01_003B26B0, 0.011635529808f);
}
