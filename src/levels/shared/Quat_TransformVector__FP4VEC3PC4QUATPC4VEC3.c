/* Quat_TransformVector__FP4VEC3PC4QUATPC4VEC3 -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rotates a vector by a unit quaternion: q * v * conjugate(q).
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

void Quat_TransformVector__FP4VEC3PC4QUATPC4VEC3(VEC3 *out, const QUAT *q, const VEC3 *v)
{
    float qx = q->x;
    float qy = q->y;
    float qz = q->z;
    float qw = q->w;
    float vx = v->x;
    float vy = v->y;
    float vz = v->z;
    float x = qw * vx + qy * vz - qz * vy;
    float y = qw * vy - qx * vz + qz * vx;
    float z = qw * vz + qx * vy - qy * vx;
    float w = qx * vx + qy * vy + qz * vz;

    Set(out, x * qw - y * qz + z * qy + w * qx,
        x * qz + y * qw - z * qx + w * qy,
        y * qx - x * qy + z * qw + w * qz);
}
