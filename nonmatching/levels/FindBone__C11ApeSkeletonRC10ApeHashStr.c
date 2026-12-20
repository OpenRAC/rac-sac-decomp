/* FindBone__C11ApeSkeletonRC10ApeHashStr -- 68 bytes. FE.REL 0x0BD938 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x2; 4 of 17 words differ.
 * The loop body matches. At function entry the retail code loads the bone
 * count into a temporary, tests it, and copies it into the loop-bound
 * register just before loading the entries pointer, whereas the compiled
 * code loads the count straight into the loop-bound register and loads the
 * entries right after the test. Mismatch class: register allocation of the
 * loop bound.
 *
 * Returns the index of the first bone entry whose hash equals the one
 * passed in, or -1 when none matches.
 *
 * Reopen with the count read into a short-lived local that is tested for
 * zero and then copied into the unsigned int loop bound after the test, so
 * the copy lands between the test and the entries load as it does in
 * retail.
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
    unsigned int i = 0;
    unsigned short count = self->count;
    unsigned int value;
    const struct ApeBoneEntry *e;

    if (count != 0) {
        value = *hash;
        e = self->entries;
        do {
            if (e->bone->hash != value)
                i++;
            else
                return i;
            e++;
        } while (i < count);
    }
    return -1;
}
