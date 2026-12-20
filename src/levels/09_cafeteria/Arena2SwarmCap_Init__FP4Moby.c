/* Arena2SwarmCap_Init__FP4Moby -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises the arena swarm capsule: clears the word at offset 0x40 of the nested
 * record at 0x58, sets the enable byte at 0x45 and the link word at 0x6C, then copies
 * the sixteen floats of the object's matrix block into the nested record, the middle
 * rows first.
 *
 * Adapted from rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_1CA8D0.c.
 */
typedef struct {
    float f[16];
} Vec;

int Arena2SwarmCap_Init__FP4Moby(unsigned char *self)
{
    Vec *d = *(Vec **)(self + 0x58);
    Vec *s = (Vec *)self;

    *(int *)((unsigned char *)d + 0x40) = 0;
    self[0x45] = 1;
    *(unsigned int *)(self + 0x6C) = 0xFFFFFFFFU;

    d->f[8] = s->f[8];
    d->f[9] = s->f[9];
    d->f[10] = s->f[10];
    d->f[11] = s->f[11];
    d->f[0] = s->f[0];
    d->f[1] = s->f[1];
    d->f[2] = s->f[2];
    d->f[3] = s->f[3];
    d->f[4] = s->f[4];
    d->f[5] = s->f[5];
    d->f[6] = s->f[6];
    d->f[7] = s->f[7];
    d->f[12] = s->f[12];
    d->f[13] = s->f[13];
    d->f[14] = s->f[14];
    d->f[15] = s->f[15];
    return 1;
}
