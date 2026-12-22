/* DepenetrateCircleFromOBB__FPfT0P4VEC2fPC7MATRIX4PC4VEC2 -- 688 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes a circle out of an oriented box, both seen from above. The box is given by a
 * matrix (two axes and a center) and its half sizes. Moves the center of the circle,
 * and returns whether the two were touching. Also gives the direction of the push, except
 * for a center inside the box that leaves along the second axis: it is then not written.
 */

typedef struct OrientedBox {
    float axisUX;
    char pad_04[4];
    float axisUZ;
    char pad_0C[0x14];
    float axisVX;
    char pad_24[4];
    float axisVZ;
    char pad_2C[4];
    float centerX;
    char pad_34[4];
    float centerZ;
} OrientedBox;

extern float sqrtf(float);
extern float fabsf(float);

int DepenetrateCircleFromOBB__FPfT0P4VEC2fPC7MATRIX4PC4VEC2(float *px, float *pz, float *normal,
                                                             OrientedBox *box, float *halfSize,
                                                             float radius)
{
    float dx, dz, u, v, overU, overV, nearU, nearV;
    float awayX, awayZ, distance, scale;
    int outside;
    float halfU, halfV;
    float centerX, centerZ;

    halfU = halfSize[0];
    halfV = halfSize[1];
    centerX = box->centerX;
    centerZ = box->centerZ;
    dx = *px - centerX;
    dz = *pz - centerZ;
    u = dx * box->axisUX + dz * box->axisUZ;
    v = dx * box->axisVX + dz * box->axisVZ;
    overU = fabsf(u) - halfU;
    overV = fabsf(v) - halfV;
    if (0.0f < overU) {
        outside = 1;
        nearU = (u < 0.0f) ? -halfU : halfU;
    } else {
        outside = 0;
        nearU = u;
    }
    if (0.0f < overV) {
        outside = 1;
        nearV = (v < 0.0f) ? -halfV : halfV;
    } else {
        nearV = v;
    }
    if (!outside) {
        if (overV < overU) {
            if (u < 0.0f) {
                nearU = -(halfU + radius);
                normal[0] = -box->axisUX;
                normal[1] = -box->axisUZ;
            } else {
                nearU = halfU + radius;
                normal[0] = box->axisUX;
                normal[1] = box->axisUZ;
            }
        } else {
            nearV = (v < 0.0f) ? -(halfV + radius) : halfV + radius;
        }
        *px = centerX + box->axisUX * nearU + box->axisVX * nearV;
        *pz = centerZ + box->axisUZ * nearU + box->axisVZ * nearV;
    } else {
        if (radius * radius <= (nearU - u) * (nearU - u) + (nearV - v) * (nearV - v))
            return 0;
        awayX = (box->axisUX * nearU + box->axisVX * nearV) - dx;
        awayZ = (box->axisUZ * nearU + box->axisVZ * nearV) - dz;
        distance = sqrtf(awayX * awayX + awayZ * awayZ);
        scale = 1.0f - radius / distance;
        *px = *px + awayX * scale;
        *pz = *pz + awayZ * scale;
        normal[0] = -awayX / distance;
        normal[1] = -awayZ / distance;
    }
    return 1;
}
