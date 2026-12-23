/* Clone__15ApeGeomInstanceQ26ApeObj11ECloneFlags -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a new geometry instance from this instance's definition, copies the
 * instance state into it, and clones the child instances. When the flags
 * request a definition clone, the cloned definition is released again through
 * its virtual method once the new instance holds it.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Clone__18ApeEmitterInstanceQ26ApeObj11ECloneFlags.c.
 */

struct ApeObjVtbl {
    char pad_00[0x10];
    short adj;                     /* +0x10 */
    char pad_12[2];
    void (*fn)(void *self);        /* +0x14 */
};

struct ApeGeomDef {
    char pad_00[0xC];
    struct ApeObjVtbl *vtbl;       /* +0x0C */
};

struct ApeGeomInstance {
    char pad_00[0xCC];
    struct ApeGeomDef *def;        /* +0xCC */
};

extern struct ApeGeomDef *Clone__10ApeGeomDef(struct ApeGeomDef *def);
extern struct ApeGeomInstance *Create__18ApeGeomInstanceMgrP10ApeGeomDef(struct ApeGeomDef *def);
extern void Copy__15ApeGeomInstanceRC15ApeGeomInstanceQ26ApeObj10ECopyFlags(
    struct ApeGeomInstance *dst, const struct ApeGeomInstance *src, int flags);
extern void CloneChildren__11ApeInstanceQ26ApeObj11ECloneFlagsP11ApeInstance(
    struct ApeGeomInstance *self, int flags, struct ApeGeomInstance *dst);

/* Tests one bit of a flag word by its number. */
static __inline__ int HasFlag(int flags, int bit)
{
    return (flags >> bit) & 1;
}

struct ApeGeomInstance *Clone__15ApeGeomInstanceQ26ApeObj11ECloneFlags(struct ApeGeomInstance *self, int flags)
{
    struct ApeGeomInstance *copy;
    struct ApeGeomDef *source = self->def;

    if (HasFlag(flags, 1)) {
        struct ApeGeomDef *def = Clone__10ApeGeomDef(source);

        copy = Create__18ApeGeomInstanceMgrP10ApeGeomDef(def);
        def->vtbl->fn((char *)def + def->vtbl->adj);
        Copy__15ApeGeomInstanceRC15ApeGeomInstanceQ26ApeObj10ECopyFlags(copy, self, 1);
    } else {
        copy = Create__18ApeGeomInstanceMgrP10ApeGeomDef(source);
        Copy__15ApeGeomInstanceRC15ApeGeomInstanceQ26ApeObj10ECopyFlags(copy, self, 0);
    }
    CloneChildren__11ApeInstanceQ26ApeObj11ECloneFlagsP11ApeInstance(self, flags, copy);
    return copy;
}
