/* GU_ConvertNormalToS8__FPScPC4VEC3 -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Packs a unit normal into three signed bytes, each component scaled by 127.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

void GU_ConvertNormalToS8__FPScPC4VEC3(signed char *out, const VEC3 *normal)
{
    out[0] = (signed char)(normal->x * 127.0f);
    out[1] = (signed char)(normal->y * 127.0f);
    out[2] = (signed char)(normal->z * 127.0f);
}
