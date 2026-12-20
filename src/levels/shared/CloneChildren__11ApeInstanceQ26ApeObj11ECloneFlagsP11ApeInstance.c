/* CloneChildren__11ApeInstanceQ26ApeObj11ECloneFlagsP11ApeInstance -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the clone flag bit 0 is set, clones each child of this instance and
 * hands every clone to the other instance's child hook. Returns this instance.
 */

struct ApeClassInfo {
    char pad_00[0x28];
    short adjust28;                       /* 0x28 */
    char pad_2A[0x2C - 0x2A];
    void (*hook2C)(void *self, void *clone, int zero);   /* 0x2C */
    char pad_30[0x50 - 0x30];
    short adjust50;                       /* 0x50 */
    char pad_52[0x54 - 0x52];
    void *(*clone54)(void *self, int flags);             /* 0x54 */
};

struct ApeInstance {
    char pad_00[0x0C];
    struct ApeClassInfo *info;            /* 0x0C */
    char pad_10[0xF8 - 0x10];
    struct ApeInstance *nextSibling;      /* 0xF8 */
    struct ApeInstance *firstChild;       /* 0xFC */
};

struct ApeInstance *CloneChildren__11ApeInstanceQ26ApeObj11ECloneFlagsP11ApeInstance(struct ApeInstance *self, int flags, struct ApeInstance *other)
{
    struct ApeInstance *child;

    if (flags & 1) {
        child = self->firstChild;
        while (child != 0) {
            struct ApeClassInfo *info = child->info;
            void *clone = info->clone54((char *)child + info->adjust50, flags);
            struct ApeClassInfo *otherInfo = other->info;

            otherInfo->hook2C((char *)other + otherInfo->adjust28, clone, 0);
            child = child->nextSibling;
        }
    }
    return self;
}
