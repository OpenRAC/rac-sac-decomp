/* Drone_EmitMuzzleFlash__FP4MobyP4VEC4 -- 72 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Shows a short red flash at the muzzle of a drone.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

struct Moby;

extern void SimpleFlash_Spawn__FiPC4VEC3fUiffUi16ParticleTexturesT1(int count, const void *pos, float size, unsigned int color, float delay, float life, unsigned int flags, int texture, int extra);

void Drone_EmitMuzzleFlash__FP4MobyP4VEC4(struct Moby *self, VEC4 *pos)
{
    SimpleFlash_Spawn__FiPC4VEC3fUiffUi16ParticleTexturesT1(2, pos, 2.0f, 0xFF0000FF, 0.0f, 5.0f / 25.0f, 0, 0x7E, 0);
}
