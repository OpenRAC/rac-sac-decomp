/* _$_21ApeAnimBlendInOutNode -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor for the animation blend in/out node. It sets the node's own
 * virtual table, then the merge-operator base's table (which sits over the
 * same word), destroys the child array, runs the tree-node base destructor,
 * and releases the object to the pool when the delete flag is set.
 */

extern char _vt$21ApeAnimBlendInOutNode[];
extern char _vt$24ApeAnimMergeOperatorNode[];
extern void Destroy__12ApeArrayBase(void *self);
extern void _$_15ApeAnimTreeNode(void *self, int flags);
extern void BucketFree__6ApeMemPvUi(void *object, unsigned int size);

void _$_21ApeAnimBlendInOutNode(char *self, int flags)
{
    char *base;

    *(const char **)(self + 0x28) = _vt$21ApeAnimBlendInOutNode;
    base = self + 4;
    *(const char **)(base + 0x24) = _vt$24ApeAnimMergeOperatorNode;
    Destroy__12ApeArrayBase(self + 0x2C);
    _$_15ApeAnimTreeNode(base, 0);
    if (flags & 1)
        BucketFree__6ApeMemPvUi(self, 0x54);
}
