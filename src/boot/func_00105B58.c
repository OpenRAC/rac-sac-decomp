/* func_00105B58 -- 272 bytes.
 *
 * A function of the boot executable at 0x00105B58; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Rebuilds a unit quaternion from one 32-bit word: x and z have eleven bits, y
 * has ten, and w follows from the unit length.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Quat_Unpack__FUiP4QUAT.c.
 */

typedef struct {
    float x, y, z, w;
} QUAT;

extern float sqrtf(float x);

void func_00105B58(unsigned int packed, QUAT *out)
{
    QUAT q;

    q.x = (int)((packed & 0x7FF) - 0x400) * (1.0f / 1024.0f);
    q.y = (int)(((packed >> 11) & 0x3FF) - 0x200) * (1.0f / 1024.0f) * 2.0f;
    q.z = (int)((packed >> 21) - 0x400) * (1.0f / 1024.0f);
    q.w = 1.0f - (q.x * q.x + q.y * q.y + q.z * q.z);
    if (q.w > 0.00001f)
        q.w = sqrtf(q.w);
    else
        q.w = 0.0f;
    *out = q;
}
