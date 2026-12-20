/* TestPointWithAABBCE__FPC4VEC3N20f -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests whether a point lies inside a centre/extent box, within a tolerance:
 * the per-axis margins are folded with a branchless minimum and compared
 * against the negated tolerance.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

extern float fabsf(float x);

#define MINF(a, b) ((((a) + (b)) - fabsf((b) - (a))) * 0.5f)

int TestPointWithAABBCE__FPC4VEC3N20f(const VEC3 *point, const VEC3 *center, const VEC3 *extent, float tolerance)
{
    float px = point->x;
    float py = point->y;
    float pz = point->z;
    float cx = center->x;
    float cy = center->y;
    float cz = center->z;
    float dx = fabsf(px - cx);
    float dy = fabsf(py - cy);
    float dz = fabsf(pz - cz);
    float mx = extent->x - dx;
    float my = extent->y - dy;
    float mz = extent->z - dz;
    float m = MINF(MINF(mx, my), mz);

    if (-tolerance <= m) {
        return 1;
    }
    return 0;
}
