/* GetAABBFromOBBLocal__FP4VEC3PC4VEC3N31 -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_11B348.c (commit 3470a58cb).
 */

void GetAABBFromOBBLocal__FP4VEC3PC4VEC3N31(float *out, const float *extent,
                 const float *first, const float *second, const float *third)
{
    float a0 = __builtin_fabsf(first[0]);
    float a1 = __builtin_fabsf(first[1]);
    float a2 = __builtin_fabsf(first[2]);
    float b0 = __builtin_fabsf(second[0]);
    float b1 = __builtin_fabsf(second[1]);
    float b2 = __builtin_fabsf(second[2]);
    float e0 = extent[0];
    float e1 = extent[1];
    float c0 = __builtin_fabsf(third[0]);
    float partial_x = a0 * e0 + b0 * e1;
    float c1 = __builtin_fabsf(third[1]);
    float c2 = __builtin_fabsf(third[2]);
    float e2 = extent[2];

    out[0] = partial_x + c0 * e2;
    out[1] = a1 * e0 + b1 * e1 + c1 * e2;
    out[2] = a2 * e0 + b2 * e1 + c2 * e2;
}
