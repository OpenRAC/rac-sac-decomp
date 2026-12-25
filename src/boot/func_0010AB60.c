/* func_0010AB60 -- 160 bytes.
 *
 * A function of the boot executable at 0x0010AB60; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts three axis vectors to angles: the yaw and the pitch come from the
 * third axis, the roll from the y components of the first two.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

extern float func_0017AE18(float y, float x);
extern float func_0017AD18(float x);

void func_0010AB60(float *yaw, float *pitch, float *roll, VEC3 *axis_x, VEC3 *axis_y, VEC3 *axis_z)
{
    float a = func_0017AE18(axis_z->x, axis_z->z);
    float b = -func_0017AD18(axis_z->y);
    float c = func_0017AE18(axis_x->y, axis_y->y);

    *yaw = a;
    *pitch = b;
    *roll = c;
}
