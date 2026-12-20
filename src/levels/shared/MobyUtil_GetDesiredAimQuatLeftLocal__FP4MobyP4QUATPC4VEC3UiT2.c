/* MobyUtil_GetDesiredAimQuatLeftLocal__FP4MobyP4QUATPC4VEC3UiT2 -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Left axis aim quaternion in the moby's local space.
 */

typedef struct MATRIX4 { float elements[16]; } MATRIX4;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT QUAT;
typedef struct Moby Moby;

extern void MOBY_GetBoneToLocalMatrixFromComponents__FPC4MobyP7MATRIX4Ui(const Moby *self, MATRIX4 *out, unsigned int bone);
extern void MobyUtil_GetDesiredAimQuatLeft__FP4QUATPC7MATRIX4PC4VEC3T2(QUAT *q, const MATRIX4 *m, const VEC3 *pos, const VEC3 *param);

void MobyUtil_GetDesiredAimQuatLeftLocal__FP4MobyP4QUATPC4VEC3UiT2(Moby *moby, QUAT *q, const VEC3 *pos, unsigned int bone, const VEC3 *param)
{
    MATRIX4 m;

    MOBY_GetBoneToLocalMatrixFromComponents__FPC4MobyP7MATRIX4Ui(moby, &m, bone);
    MobyUtil_GetDesiredAimQuatLeft__FP4QUATPC7MATRIX4PC4VEC3T2(q, &m, pos, param);
}
