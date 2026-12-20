/* func_L01_181A50 -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a rotation from a yaw and a pitch and multiplies it with the
 * object's matrix into the output.
 */
/* Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_068CF0.c. */
extern void VEC_MakeMat3FromYawPitch__FP7MATRIX3ff(void *, float, float);
extern void VEC_MultiplyMatrix3__FP7MATRIX4PC7MATRIX3T1(float *, void *, void *);

void func_L01_181A50(char *record, float *v, float a, float b)
{
    unsigned char buffer[48];
    VEC_MakeMat3FromYawPitch__FP7MATRIX3ff(buffer, a, b);
    VEC_MultiplyMatrix3__FP7MATRIX4PC7MATRIX3T1(v, buffer, record + 0x5f8);
}
