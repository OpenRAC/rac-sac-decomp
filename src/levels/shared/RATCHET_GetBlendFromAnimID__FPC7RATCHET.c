/* RATCHET_GetBlendFromAnimID__FPC7RATCHET -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns a scaled distance between the blend mixer's current animation
 * record and the record for the animation id, or -1 when no blend is running.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_04DAD0.c.
 */

extern int ANIM_IsBlending__FPC10ANIM_Mixer(char *mixer);

int RATCHET_GetBlendFromAnimID__FPC7RATCHET(char *self)
{
    char *s0;
    char *s1;
    char *entry;
    char *base;
    unsigned int flag;
    int off;

    s0 = *(char **)(self + 0x260);
    s1 = *(char **)(s0 + 0x48);
    if (ANIM_IsBlending__FPC10ANIM_Mixer(s1) == 0) {
        return -1;
    }
    base = s1 + 0x48;
    entry = *(char **)((unsigned char)s0[0x44] * 0x34 + *(int *)(*(char **)(s0 + 0x40) + 4) + 8);
    flag = (*(unsigned int *)(s0 + 0x64) >> 8) & 1;
    off = (flag ^ 1) << 5;
    return (*(int *)(base + off) - *(int *)entry) >> 6;
}
