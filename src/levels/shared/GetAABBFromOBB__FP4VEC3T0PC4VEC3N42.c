/* GetAABBFromOBB__FP4VEC3T0PC4VEC3N42 -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the axis-aligned bounds of a rotated box. The center is
 * transformed by three axis vectors, and the extent along each world axis is
 * the sum of the absolute axis components times the half sizes. The lowest
 * corner goes to the first argument and the highest to the second.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/shared/LEVEL_01_11B228.c.
 */

void GetAABBFromOBB__FP4VEC3T0PC4VEC3N42(float *low, float *high, const float *center, const float *half,
                 const float *right, const float *up, const float *front)
{
    float right_x = __builtin_fabsf(right[0]);
    float right_y = __builtin_fabsf(right[1]);
    float right_z = __builtin_fabsf(right[2]);
    float up_x = __builtin_fabsf(up[0]);
    float up_y = __builtin_fabsf(up[1]);
    float up_z = __builtin_fabsf(up[2]);
    float front_x = __builtin_fabsf(front[0]);
    float front_y = __builtin_fabsf(front[1]);
    float front_z = __builtin_fabsf(front[2]);
    float x = center[0];
    float y = center[1];
    float z = center[2];
    float width = half[0];
    float height = half[1];
    float depth = half[2];
    float extent_x = right_x * width + up_x * height + front_x * depth;
    float extent_y = right_y * width + up_y * height + front_y * depth;
    float extent_z = right_z * width + up_z * height + front_z * depth;
    float middle_x = x * right[0] + y * up[0] + z * front[0];
    float middle_y = x * right[1] + y * up[1] + z * front[1];
    float middle_z = x * right[2] + y * up[2] + z * front[2];

    low[0] = middle_x - extent_x;
    low[1] = middle_y - extent_y;
    low[2] = middle_z - extent_z;
    high[0] = middle_x + extent_x;
    high[1] = middle_y + extent_y;
    high[2] = middle_z + extent_z;
}
