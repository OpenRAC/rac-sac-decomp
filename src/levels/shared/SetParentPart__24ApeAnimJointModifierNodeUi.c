/* SetParentPart__24ApeAnimJointModifierNodeUi -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the channel of the parent part by its hash in the parent node and keeps
 * the channel of that part that has the semantic the node works with.
 */

typedef struct ApeAnimChannel ApeAnimChannel;
typedef struct ApeAnimTreeNode ApeAnimTreeNode;

typedef struct ApeAnimChannelVTable {
    unsigned char pad_00[0x30];
    short findSemanticDelta;    /* 0x30 */
    short findSemanticIndex;    /* 0x32 */
    ApeAnimChannel *(*FindSemantic)(void *self, unsigned int semantic); /* 0x34 */
} ApeAnimChannelVTable;

struct ApeAnimChannel {
    unsigned char pad_00[0x2C];
    const ApeAnimChannelVTable *vtable; /* 0x2C */
};

typedef struct ApeAnimTreeNodeVTable {
    unsigned char pad_00[0x50];
    short getChannelFromHashDelta; /* 0x50 */
    short getChannelFromHashIndex; /* 0x52 */
    ApeAnimChannel *(*GetChannelFromHash)(void *self, unsigned int hash); /* 0x54 */
} ApeAnimTreeNodeVTable;

struct ApeAnimTreeNode {
    unsigned int label;         /* 0x00 */
    ApeAnimTreeNode *parent;    /* 0x04 */
    unsigned char pad_08[0x1C];
    const ApeAnimTreeNodeVTable *vtable; /* 0x24 */
};

typedef struct ApeAnimJointModifierNode {
    ApeAnimTreeNode node;       /* 0x00 */
    unsigned char pad_28[0x18];
    ApeAnimChannel *part;       /* 0x40 */
    ApeAnimChannel *parentPart; /* 0x44 */
} ApeAnimJointModifierNode;

void SetParentPart__24ApeAnimJointModifierNodeUi(ApeAnimJointModifierNode *self, unsigned int hash)
{
    ApeAnimTreeNode *parent = self->node.parent;
    ApeAnimChannel *channel = parent->vtable->GetChannelFromHash((char *)parent + parent->vtable->getChannelFromHashDelta, hash);

    self->parentPart = channel;
    if (channel)
        self->parentPart = channel->vtable->FindSemantic((char *)channel + channel->vtable->findSemanticDelta, 0x13DB7);
}
