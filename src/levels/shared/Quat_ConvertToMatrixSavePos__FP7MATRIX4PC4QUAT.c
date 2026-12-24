/* Quat_ConvertToMatrixSavePos__FP7MATRIX4PC4QUAT -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes the rotation of a quaternion into a 4x4 matrix, keeping its
 * position row, and clears the fourth column.
 */

typedef struct {
    char pad0[0xC];
    float f0C;
    char pad1[0xC];
    float f1C;
    char pad2[0xC];
    float f2C;
    char pad3[0xC];
    float f3C;
} MATRIX4;

extern void Quat_ConvertToMatrixInternal__H1Z7MATRIX4_PX01PC4QUAT_v(MATRIX4 *m, const void *q);

void Quat_ConvertToMatrixSavePos__FP7MATRIX4PC4QUAT(MATRIX4 *m, const void *q)
{
    Quat_ConvertToMatrixInternal__H1Z7MATRIX4_PX01PC4QUAT_v(m, q);
    m->f0C = 0.0f;
    m->f1C = 0.0f;
    m->f2C = 0.0f;
    m->f3C = 1.0f;
}
