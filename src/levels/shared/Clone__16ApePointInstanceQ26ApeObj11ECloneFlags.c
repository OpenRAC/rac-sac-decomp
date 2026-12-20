/* Clone__16ApePointInstanceQ26ApeObj11ECloneFlags -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a new point instance from the same definition and copies this
 * instance into it.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Clone__15AglMaterialBase.c.
 */

typedef struct ApeIDefBase ApeIDefBase;

typedef struct ApePointInstance {
    char pad_00[0xCC];
    ApeIDefBase *def;           /* 0xCC */
} ApePointInstance;

extern ApePointInstance *Create__19ApePointInstanceMgrP11ApeIDefBase(ApeIDefBase *def);
extern void Copy__16ApePointInstanceRC16ApePointInstance(ApePointInstance *self,
                                                         const ApePointInstance *other);

ApePointInstance *Clone__16ApePointInstanceQ26ApeObj11ECloneFlags(ApePointInstance *self, int flags)
{
    ApePointInstance *inst = Create__19ApePointInstanceMgrP11ApeIDefBase(self->def);

    Copy__16ApePointInstanceRC16ApePointInstance(inst, self);
    return inst;
}
