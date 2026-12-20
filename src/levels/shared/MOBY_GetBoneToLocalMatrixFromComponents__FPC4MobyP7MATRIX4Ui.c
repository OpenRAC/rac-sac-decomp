/* MOBY_GetBoneToLocalMatrixFromComponents__FPC4MobyP7MATRIX4Ui -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes the identity matrix to the output; the moby and bone index are unused.
 */

typedef struct {
    float elements[16];
} MATRIX4;

typedef struct Moby Moby;

extern const MATRIX4 g_identityMatrix;

void MOBY_GetBoneToLocalMatrixFromComponents__FPC4MobyP7MATRIX4Ui(const Moby *self, MATRIX4 *out, unsigned int bone)
{
    *out = g_identityMatrix;
}
