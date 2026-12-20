/* Spitfire_ProxMobyColl__FP4Moby -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the mobys inside the spitfire's damage sphere, not counting the one
 * its owner refers to.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1B0EC8.c.
 */

extern float Spitfire_GetDamageRange__Ff(float value);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
    void *scratch, int count, void *record, int a3, int t0, int t1, int t2, float scale);

int Spitfire_ProxMobyColl__FP4Moby(char *self)
{
    int scratch[32];
    char *record = self + 0x30;
    char *state = *(char **)(self + 0x58);
    float scale = Spitfire_GetDamageRange__Ff(*(float *)(state + 0x10));
    int count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
        scratch, 0x20, record, 0x129, 0x101, 0x22, 1, scale);
    if (count > 0) {
        int *cursor = scratch;
        int remaining = count;
        int target = *(int *)(*(char **)state + 0x260);
        do {
            if (*cursor == target)
                count--;
            cursor++;
            remaining--;
        } while (remaining != 0);
    }
    return count;
}
