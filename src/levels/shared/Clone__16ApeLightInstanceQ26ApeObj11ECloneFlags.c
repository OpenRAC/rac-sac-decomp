/* Clone__16ApeLightInstanceQ26ApeObj11ECloneFlags -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a new light instance from the definition of this one, copies this
 * instance into it, clones the child instances and returns the new light instance.
 */

struct ApeLightInstance {
    char pad_00[0xCC];                  /* 0x00 */
    void *def;                          /* 0xCC light definition */
};

extern void *Create__19ApeLightInstanceMgrP11ApeIDefBase(void *def);
extern void Copy__16ApeLightInstanceRC16ApeLightInstanceQ26ApeObj10ECopyFlags(void *dst, void *src, int flags);
extern void CloneChildren__11ApeInstanceQ26ApeObj11ECloneFlagsP11ApeInstance(void *self, int flags, void *dst);

void *Clone__16ApeLightInstanceQ26ApeObj11ECloneFlags(struct ApeLightInstance *self, int flags)
{
    void *copy;

    copy = Create__19ApeLightInstanceMgrP11ApeIDefBase(self->def);
    Copy__16ApeLightInstanceRC16ApeLightInstanceQ26ApeObj10ECopyFlags(copy, self, 0);
    CloneChildren__11ApeInstanceQ26ApeObj11ECloneFlagsP11ApeInstance(self, flags, copy);
    return copy;
}
