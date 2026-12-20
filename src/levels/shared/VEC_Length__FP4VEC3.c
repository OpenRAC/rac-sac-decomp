/* VEC_Length__FP4VEC3 -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the length of a 3D vector: the square root of the sum of the
 * squared components.
 */

typedef struct VEC3 {
    float x;   /* 0x00 */
    float y;   /* 0x04 */
    float z;   /* 0x08 */
} VEC3;

extern float sqrtf(float x);

float VEC_Length__FP4VEC3(VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}
