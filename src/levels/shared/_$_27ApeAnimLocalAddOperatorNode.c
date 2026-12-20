/* _$_27ApeAnimLocalAddOperatorNode -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Restores the local add operator node's virtual table, destroys its
 * embedded array, then runs the base tree-node destructor.
 *
 * Adapted from rac-sac-decomp src/levels/shared/_$_24ApeAnimJointModifierNode.c.
 */

struct ApeAnimOperatorNode {
    char pad_00[0x24];
    const void *vtable;         /* 0x24 */
    char array_28[0x14];        /* 0x28: embedded ApeArrayBase */
};

extern unsigned char _vt$27ApeAnimLocalAddOperatorNode[];
extern void Destroy__12ApeArrayBase(void *array);
extern void _$_15ApeAnimTreeNode(struct ApeAnimOperatorNode *self, int flags);

void _$_27ApeAnimLocalAddOperatorNode(struct ApeAnimOperatorNode *self, int flags)
{
    self->vtable = _vt$27ApeAnimLocalAddOperatorNode;
    Destroy__12ApeArrayBase(self->array_28);
    _$_15ApeAnimTreeNode(self, flags);
}
