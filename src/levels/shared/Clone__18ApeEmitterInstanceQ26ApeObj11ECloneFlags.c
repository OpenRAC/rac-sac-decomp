/* Clone__18ApeEmitterInstanceQ26ApeObj11ECloneFlags -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a new emitter instance from this instance's definition, copies
 * the instance state into it, and clones the child instances. When the
 * flags request a definition clone, a cloned definition is created and then
 * released through its virtual destructor.
 */

struct ApeObjVtbl {
    char pad_00[0x10];
    short adj;                     /* +0x10 */
    char pad_12[2];
    void (*fn)(void *self);        /* +0x14 */
};

struct ApeEmitterDef {
    char pad_00[0xC];
    struct ApeObjVtbl *vtbl;       /* +0x0C */
};

struct ApeEmitterInstance {
    char pad_00[0xCC];
    struct ApeEmitterDef *def;     /* +0xCC */
};

extern struct ApeEmitterDef *Clone__13ApeEmitterDef(struct ApeEmitterDef *def);
extern struct ApeEmitterInstance *Create__21ApeEmitterInstanceMgrP13ApeEmitterDef(struct ApeEmitterDef *def);
extern void Copy__18ApeEmitterInstanceRC18ApeEmitterInstanceQ26ApeObj10ECopyFlags(
    struct ApeEmitterInstance *dst, const struct ApeEmitterInstance *src, int flags);
extern void CloneChildren__11ApeInstanceQ26ApeObj11ECloneFlagsP11ApeInstance(
    struct ApeEmitterInstance *self, unsigned int flags, struct ApeEmitterInstance *dst);

struct ApeEmitterInstance *Clone__18ApeEmitterInstanceQ26ApeObj11ECloneFlags(struct ApeEmitterInstance *self, unsigned int flags)
{
    struct ApeEmitterInstance *copy;
    struct ApeEmitterDef *def;
    struct ApeEmitterDef *src;

    src = self->def;
    if ((flags & 6) != 0) {
        def = Clone__13ApeEmitterDef(src);
        copy = Create__21ApeEmitterInstanceMgrP13ApeEmitterDef(def);
        def->vtbl->fn((char *)def + def->vtbl->adj);
        Copy__18ApeEmitterInstanceRC18ApeEmitterInstanceQ26ApeObj10ECopyFlags(copy, self, 1);
    } else {
        copy = Create__21ApeEmitterInstanceMgrP13ApeEmitterDef(src);
        Copy__18ApeEmitterInstanceRC18ApeEmitterInstanceQ26ApeObj10ECopyFlags(copy, self, 0);
    }
    CloneChildren__11ApeInstanceQ26ApeObj11ECloneFlagsP11ApeInstance(self, flags, copy);
    return copy;
}
