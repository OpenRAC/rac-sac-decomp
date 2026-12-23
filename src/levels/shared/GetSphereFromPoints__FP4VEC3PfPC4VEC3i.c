/* GetSphereFromPoints__FP4VEC3PfPC4VEC3i -- 908 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds a near-minimal bounding sphere of a set of points (Ritter's method): starts from
 * the most distant pair of extreme points, then grows the sphere over every point outside.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

extern float sqrtf(float x);

void GetSphereFromPoints__FP4VEC3PfPC4VEC3i(VEC3 *center, float *radius, const VEC3 *points,
                                            int count)
{
    const VEC3 *end = points + count;
    const VEC3 *point;
    float xMinX, xMinY, xMinZ;
    float xMaxX, xMaxY, xMaxZ;
    float yMinX, yMinY, yMinZ;
    float yMaxX, yMaxY, yMaxZ;
    float zMinX, zMinY, zMinZ;
    float zMaxX, zMaxY, zMaxZ;
    float xSpan, ySpan, zSpan;
    float centerX, centerY, centerZ;
    float r, rSquared;

    xMinX = 1.0e30f;
    xMaxX = -1.0e30f;
    yMinY = 1.0e30f;
    yMaxY = -1.0e30f;
    zMinZ = 1.0e30f;
    zMaxZ = -1.0e30f;
    for (point = points; point != end; point++) {
        float x = point->x;
        float y = point->y;
        float z = point->z;

        if (x < xMinX) {
            xMinX = x;
            xMinY = y;
            xMinZ = z;
        }
        if (x > xMaxX) {
            xMaxX = x;
            xMaxY = y;
            xMaxZ = z;
        }
        if (y < yMinY) {
            yMinX = x;
            yMinY = y;
            yMinZ = z;
        }
        if (y > yMaxY) {
            yMaxX = x;
            yMaxY = y;
            yMaxZ = z;
        }
        if (z < zMinZ) {
            zMinX = x;
            zMinY = y;
            zMinZ = z;
        }
        /* The original compares x here, not z. */
        if (x > zMaxZ) {
            zMaxX = x;
            zMaxY = y;
            zMaxZ = z;
        }
    }

    xSpan = (xMaxX - xMinX) * (xMaxX - xMinX) + (xMaxY - xMinY) * (xMaxY - xMinY)
          + (xMaxZ - xMinZ) * (xMaxZ - xMinZ);
    ySpan = (yMaxX - yMinX) * (yMaxX - yMinX) + (yMaxY - yMinY) * (yMaxY - yMinY)
          + (yMaxZ - yMinZ) * (yMaxZ - yMinZ);
    zSpan = (zMaxX - zMinX) * (zMaxX - zMinX) + (zMaxY - zMinY) * (zMaxY - zMinY)
          + (zMaxZ - zMinZ) * (zMaxZ - zMinZ);

    if (xSpan > ySpan && xSpan > zSpan) {
        rSquared = xSpan * 0.25f;
        centerX = (xMinX + xMaxX) * 0.5f;
        centerY = (xMinY + xMaxY) * 0.5f;
        centerZ = (xMinZ + xMaxZ) * 0.5f;
    } else if (ySpan > zSpan) {
        rSquared = ySpan * 0.25f;
        centerX = (yMinX + yMaxX) * 0.5f;
        centerY = (yMinY + yMaxY) * 0.5f;
        centerZ = (yMinZ + yMaxZ) * 0.5f;
    } else {
        rSquared = zSpan * 0.25f;
        centerX = (zMinX + zMaxX) * 0.5f;
        centerY = (zMinY + zMaxY) * 0.5f;
        centerZ = (zMinZ + zMaxZ) * 0.5f;
    }
    r = sqrtf(rSquared);

    for (; points != end; points++) {
        float x = points->x;
        float y = points->y;
        float z = points->z;
        float dx = x - centerX;
        float dy = y - centerY;
        float dz = z - centerZ;
        float distanceSquared = dx * dx + dy * dy + dz * dz;

        if (distanceSquared > rSquared) {
            float distance = sqrtf(distanceSquared);
            float scale = 1.0f / distance;
            float rest;

            r = (r + distance) * 0.5f;
            rSquared = r * r;
            rest = distance - r;
            centerX = (r * centerX + rest * x) * scale;
            centerY = (r * centerY + rest * y) * scale;
            centerZ = (r * centerZ + rest * z) * scale;
        }
    }

    center->x = centerX;
    center->y = centerY;
    center->z = centerZ;
    *radius = r;
}
