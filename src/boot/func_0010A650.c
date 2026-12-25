/* func_0010A650 -- 88 bytes.
 *
 * A function of the boot executable at 0x0010A650; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the length of a three-component vector.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

extern float sqrtf(float x);

float func_0010A650(VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}
