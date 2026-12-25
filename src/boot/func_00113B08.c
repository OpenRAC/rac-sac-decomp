/* func_00113B08 -- 60 bytes.
 *
 * A function of the boot executable at 0x00113B08; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Construction of the static objects of its source file, run with (1, 0xFFFF)
 * at the start of the program: sets an object of four floats to 0, 0, 0, 1,
 * which would be the identity if it is a quaternion.
 */

typedef struct {
    float x, y, z, w;
} Quat;

extern Quat D_002864A0;

static __inline__ void Set(Quat *q, float x, float y, float z, float w)
{
    q->x = x;
    q->y = y;
    q->z = z;
    q->w = w;
}

void func_00113B08(int initialize, unsigned int priority)
{
    if (priority == 0xFFFF && initialize != 0)
        Set(&D_002864A0, 0.0f, 0.0f, 0.0f, 1.0f);
}
