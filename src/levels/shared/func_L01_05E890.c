/* func_L01_05E890 -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the box given by its two corners into a centre and a half extent, and
 * passes them on to compute bounds that hold for any turn about the vertical axis.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

extern void func_L01_05E7C0(VEC3 *lo, VEC3 *hi, const VEC3 *center, const VEC3 *extent);

void func_L01_05E890(VEC3 *lo, VEC3 *hi, const VEC3 *min, const VEC3 *max)
{
    VEC3 center;
    VEC3 extent;

    center.x = (min->x + max->x) * 0.5f;
    center.y = (min->y + max->y) * 0.5f;
    center.z = (min->z + max->z) * 0.5f;
    extent.x = center.x - min->x;
    extent.y = center.y - min->y;
    extent.z = center.z - min->z;
    func_L01_05E7C0(lo, hi, &center, &extent);
}
