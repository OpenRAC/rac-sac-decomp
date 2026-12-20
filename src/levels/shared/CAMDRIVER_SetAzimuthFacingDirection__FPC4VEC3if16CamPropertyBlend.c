/* CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes an azimuth from a direction vector against two rows of a shared
 * camera basis table, then passes the angle on with the blend parameters.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0038B8.c.
 */

extern float D_L01_002D5BF4[];
extern float atan2f(float y, float x);
extern void func_L01_00C558(float angle, int index, float f, int blend);

void CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(const float *vec, int index, float f, int blend)
{
    float *p = D_L01_002D5BF4;
    float *q = p + 6;
    float x = vec[0] * p[0] + vec[1] * p[1] + vec[2] * p[2];
    float y = vec[0] * q[0] + vec[1] * q[1] + vec[2] * q[2];
    float ang = atan2f(-y, -x);

    func_L01_00C558(ang, index, f, blend);
}
