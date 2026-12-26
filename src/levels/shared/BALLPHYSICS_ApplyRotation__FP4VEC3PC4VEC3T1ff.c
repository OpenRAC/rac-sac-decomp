/* BALLPHYSICS_ApplyRotation__FP4VEC3PC4VEC3T1ff -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns a vector about a unit axis: builds the nine elements of the rotation
 * matrix from the axis, the sine and the cosine, and writes the product of the
 * matrix and the vector.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

void BALLPHYSICS_ApplyRotation__FP4VEC3PC4VEC3T1ff(VEC3 *out, const VEC3 *v, const VEC3 *axis, float s, float c)
{
    float t = 1.0f - c;
    float x = axis->x;
    float y = axis->y;
    float z = axis->z;
    float vx = v->x;
    float vy = v->y;
    float vz = v->z;

    float tx = t * x;
    float ty = t * y;
    float tz = t * z;
    float xz = tx * z;
    float xy = tx * y;
    float yz = ty * z;
    float xs = s * x;
    float ys = s * y;
    float zs = s * z;

    float m01 = xy + zs;
    float m02 = xz - ys;
    float m10 = xy - zs;
    float m12 = yz + xs;
    float m20 = xz + ys;
    float m21 = yz - xs;
    float m00 = tx * x + c;
    float m11 = ty * y + c;
    float m22 = tz * z + c;

    out->x = vx * m00 + vy * m10 + vz * m20;
    out->y = vx * m01 + vy * m11 + vz * m21;
    out->z = vx * m02 + vy * m12 + vz * m22;
}
