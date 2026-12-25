/* func_001059C0 -- 208 bytes.
 *
 * A function of the boot executable at 0x001059C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Rotates a vector by a unit quaternion: q * v * conjugate(q).
 *
 * Adapted from rac-sac-decomp src/levels/shared/Quat_TransformVector__FP4VEC3PC4QUATPC4VEC3.c.
 */

typedef struct {
    float x, y, z, w;
} QUAT;

typedef struct {
    float x, y, z;
} VEC3;

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

void func_001059C0(VEC3 *out, const QUAT *q, const VEC3 *v)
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
