/* IsPlaying__17ApeAnimCompositorP15ApeAnimTreeNode -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the given node is the first child of the compositor, the one
 * being played.
 */

typedef struct ApeAnimTreeNode ApeAnimTreeNode;

typedef struct ApeAnimCompositor {
    char pad_00[0xC];
    ApeAnimTreeNode **children;     /* 0x0C */
    unsigned short childCount;      /* 0x10 */
} ApeAnimCompositor;

int IsPlaying__17ApeAnimCompositorP15ApeAnimTreeNode(ApeAnimCompositor *self, ApeAnimTreeNode *node)
{
    if (self->childCount != 0) {
        return self->children[0] == node;
    }
    return 0;
}
