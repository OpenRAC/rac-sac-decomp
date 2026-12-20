/* func_L03_151870 -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves dst a given distance away from src along the normalised direction
 * from src to dst (no move when the two points coincide).
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1D8FD8.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

extern float sqrtf(float);

void func_L03_151870(VEC3 *dst, VEC3 *src, float scale)
{
    VEC3 d;
    float len2;

    d.x = dst->x - src->x;
    d.y = dst->y - src->y;
    d.z = dst->z - src->z;
    len2 = d.x * d.x + d.y * d.y + d.z * d.z;
    if (!(len2 < 9.5367431640625e-07f)) {
        float inv = 1.0f / sqrtf(len2);
        d.x *= inv;
        d.y *= inv;
        d.z *= inv;
    }
    d.x *= scale;
    d.y *= scale;
    d.z *= scale;
    dst->x = src->x + d.x;
    dst->y = src->y + d.y;
    dst->z = src->z + d.z;
}
