/* Clone__20ApeCollisionInstance -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a new collision instance from the same definition through the
 * instance manager, copies this instance into it and returns it.
 */

struct ApeIDefBase;

struct ApeCollisionInstance {
    char pad_00[0x10];
    struct ApeIDefBase *def;     /* 0x10 */
};

extern struct ApeCollisionInstance *Create__23ApeCollisionInstanceMgrP11ApeIDefBase(
    struct ApeIDefBase *def);
extern void Copy__20ApeCollisionInstanceRC20ApeCollisionInstance(
    struct ApeCollisionInstance *self, const struct ApeCollisionInstance *other);

struct ApeCollisionInstance *Clone__20ApeCollisionInstance(struct ApeCollisionInstance *self)
{
    struct ApeCollisionInstance *clone;

    clone = Create__23ApeCollisionInstanceMgrP11ApeIDefBase(self->def);
    Copy__20ApeCollisionInstanceRC20ApeCollisionInstance(clone, self);
    return clone;
}
