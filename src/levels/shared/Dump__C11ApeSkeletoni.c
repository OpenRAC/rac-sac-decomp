/* Dump__C11ApeSkeletoni -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the skeleton's bone count and, while the depth is positive, dumps
 * each bone one level shallower.
 */

struct ApeBone {
    char pad_00[0x10];
};

struct ApeSkeleton {
    char pad_00[0x2C];
    unsigned short boneCount;             /* 0x2C */
    char pad_2E[0x30 - 0x2E];
    struct ApeBone *bones;                /* 0x30 */
};

extern void Printf__6ApeLogPCce(const char *format, ...);
extern void Dump__C7ApeBonei(const struct ApeBone *bone, int depth);
extern const char D_FE_00135108[];
extern const char D_FE_00135120[];

void Dump__C11ApeSkeletoni(const struct ApeSkeleton *self, int depth)
{
    unsigned int i;

    Printf__6ApeLogPCce(D_FE_00135108, self->boneCount);
    if (depth > 0) {
        for (i = 0; i < self->boneCount; i++) {
            Printf__6ApeLogPCce(D_FE_00135120, i);
            Dump__C7ApeBonei(&self->bones[i], depth - 1);
        }
    }
}
