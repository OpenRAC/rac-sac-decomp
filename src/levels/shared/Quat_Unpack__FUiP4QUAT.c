/* Quat_Unpack__FUiP4QUAT -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rebuilds a unit quaternion from one 32-bit word: x and z have eleven bits, y
 * has ten, and w follows from the unit length.
 */

typedef struct QUAT { float x, y, z, w; } QUAT;

extern float sqrtf(float x);

void Quat_Unpack__FUiP4QUAT(unsigned int packed, QUAT *out)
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
