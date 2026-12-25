/* func_00179FF8 -- 260 bytes.
 *
 * A function of the boot executable at 0x00179FF8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Builds the matrix that takes view coordinates to screen coordinates from the
 * distance of the screen, the aspect scales, the screen centre and the ranges of
 * the depth buffer and of the view depth.
 */

extern void func_001790F0(float (*out)[4], float (*a)[4], float (*b)[4]);
extern void func_00179998(float (*out)[4]);

void func_00179FF8(float (*out)[4], float distance, float scale_x, float scale_y,
                   float center_x, float center_y, float z_min, float z_max,
                   float near_z, float far_z)
{
    float screen[4][4] __attribute__((aligned(16)));
    float depth_scale;
    float depth_offset;

    depth_offset = (-z_max * near_z + z_min * far_z) / (-near_z + far_z);
    depth_scale = far_z * near_z * (-z_min + z_max) / (-near_z + far_z);

    func_00179998(out);
    out[0][0] = distance;
    out[1][1] = distance;
    out[2][2] = 0.0f;
    out[3][3] = 0.0f;
    out[3][2] = 1.0f;
    out[2][3] = 1.0f;

    func_00179998(screen);
    screen[0][0] = scale_x;
    screen[1][1] = scale_y;
    screen[2][2] = depth_scale;
    screen[3][0] = center_x;
    screen[3][1] = center_y;
    screen[3][2] = depth_offset;
    func_001790F0(out, screen, out);
}
