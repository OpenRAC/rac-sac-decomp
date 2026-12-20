/* _$_13ApeAnimIKNode -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Restores the IK node's virtual table, destroys its embedded point-mass
 * solver and array, then runs the base tree-node destructor.
 *
 * Adapted from rac-sac-decomp src/levels/shared/_$_24ApeAnimMergeOperatorNode.c.
 */

struct ApeAnimIKNode {
    char pad_00[0x24];
    const void *vtable_24;      /* 0x24 */
    char solver_28[0x68];       /* 0x28: embedded ApePointMassSolver */
    char array_90[0x14];        /* 0x90: embedded ApeArrayBase */
};

extern unsigned char _vt$13ApeAnimIKNode[];
extern void Destroy__12ApeArrayBase(void *array);
extern void _$_18ApePointMassSolver(void *self, int flags);
extern void _$_15ApeAnimTreeNode(struct ApeAnimIKNode *self, int flags);

void _$_13ApeAnimIKNode(struct ApeAnimIKNode *self, int flags)
{
    self->vtable_24 = _vt$13ApeAnimIKNode;
    Destroy__12ApeArrayBase(self->array_90);
    _$_18ApePointMassSolver(self->solver_28, 2);
    _$_15ApeAnimTreeNode(self, flags);
}
