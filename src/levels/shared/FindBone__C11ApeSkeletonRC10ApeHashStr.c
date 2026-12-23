/* FindBone__C11ApeSkeletonRC10ApeHashStr -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the index of the bone with the given name hash, or -1.
 */
struct ApeBone {
    unsigned char pad_00[0x40];
    unsigned int hash;          /* 0x40 */
};

struct ApeBoneEntry {
    struct ApeBone *bone;       /* 0x00 */
    unsigned char pad_04[0xC];
};

struct ApeSkeleton {
    unsigned char pad_00[0x2C];
    unsigned short count;       /* 0x2C */
    unsigned char pad_2E[0x2];
    struct ApeBoneEntry *entries; /* 0x30 */
};

int FindBone__C11ApeSkeletonRC10ApeHashStr(const struct ApeSkeleton *self,
                                           const unsigned int *hash)
{
    unsigned int i;

    for (i = 0; i < self->count; i++) {
        if (self->entries[i].bone->hash == *hash) {
            return i;
        }
    }
    return -1;
}
