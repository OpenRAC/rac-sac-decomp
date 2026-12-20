/* func_FE_061198 -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rotates the first, second and third columns of a 4x4 source matrix about
 * the Y axis (cosine c, sine s) and writes the six affected elements of the
 * 3x3 destination matrix.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_13A840.c.
 */

void func_FE_061198(float *out, const float *m, float c, float s)
{
    float m0 = m[0];
    float m2 = m[2];
    float m4 = m[4];
    float m6 = m[6];
    float m8 = m[8];
    float m10 = m[10];

    out[0] = m0 * s + m2 * c;
    out[2] = m2 * s - m0 * c;
    out[3] = m4 * s + m6 * c;
    out[5] = m6 * s - m4 * c;
    out[6] = m8 * s + m10 * c;
    out[8] = m10 * s - m8 * c;
}
