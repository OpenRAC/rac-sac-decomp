/* MAGNABOOTS_UpdateOrientation__FP6PLAYER -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the player's orientation vectors from its spare vector and
 * publishes the transform block to the camera record.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_054F38.c.
 */

extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(void *a, void *b, void *c, void *d, void *e);

static __inline__ void Copy3(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

void MAGNABOOTS_UpdateOrientation__FP6PLAYER(char *o)
{
    char *cam;

    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(o, o + 0x10, o + 0xF8, o + 0x1EC, o);
    Copy3((float *)(o + 0x20), (float *)(o + 0xF8));
    cam = *(char **)(o + 0x260);
    *(float *)(cam + 0x20) = *(float *)(o + 0x20);
    *(float *)(cam + 0x24) = *(float *)(o + 0x24);
    *(float *)(cam + 0x28) = *(float *)(o + 0x28);
    *(float *)(cam + 0x2C) = *(float *)(o + 0x2C);
    *(float *)(cam + 0x00) = *(float *)(o + 0x00);
    *(float *)(cam + 0x04) = *(float *)(o + 0x04);
    *(float *)(cam + 0x08) = *(float *)(o + 0x08);
    *(float *)(cam + 0x0C) = *(float *)(o + 0x0C);
    *(float *)(cam + 0x10) = *(float *)(o + 0x10);
    *(float *)(cam + 0x14) = *(float *)(o + 0x14);
    *(float *)(cam + 0x18) = *(float *)(o + 0x18);
    *(float *)(cam + 0x1C) = *(float *)(o + 0x1C);
    *(float *)(cam + 0x30) = *(float *)(o + 0x30);
    *(float *)(cam + 0x34) = *(float *)(o + 0x34);
    *(float *)(cam + 0x38) = *(float *)(o + 0x38);
    *(float *)(cam + 0x3C) = *(float *)(o + 0x3C);
}
