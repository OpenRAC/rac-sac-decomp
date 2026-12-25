/* func_00105A90 -- 200 bytes.
 *
 * A function of the boot executable at 0x00105A90; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Packs a unit quaternion into one 32-bit word: x and z in eleven bits, y in
 * ten. The signs are first changed where needed so that w, which is not
 * stored, is not negative.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Quat_Pack__FPC4QUAT.c.
 */

typedef struct {
    float x, y, z, w;
} QUAT;

unsigned int func_00105A90(const QUAT *q)
{
    QUAT t = *q;
    int x, y, z;

    if (t.w < 0.0f) {
        t.x = -t.x;
        t.y = -t.y;
        t.z = -t.z;
    }

    x = (int)(t.x * 1023.9f);
    y = (int)(t.y * 1023.9f * 0.5f);
    z = (int)(t.z * 1023.9f);

    return (unsigned int)(x + 0x400)
         | ((unsigned int)(y + 0x200) << 11)
         | ((unsigned int)(z + 0x400) << 21);
}
