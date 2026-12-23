/* AssignChannels__21ApePointMassBoneJointP15ApeAnimTreeNode -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the animation nodes of the joint's bone and of its parent's bone in
 * the tree, and keeps the rotation channel of each.
 */

typedef struct FindNodeEntry {
    short offset;                       /* 0x00 */
    short index;                        /* 0x02 */
    struct AnimNode *(*call)(void *self, int partId);   /* 0x04 */
} FindNodeEntry;

typedef struct FindChannelEntry {
    short offset;                       /* 0x00 */
    short index;                        /* 0x02 */
    void *(*call)(void *self, unsigned int hash);       /* 0x04 */
} FindChannelEntry;

typedef struct ApeAnimTreeNodeVtable {
    char pad_00[0x50];
    FindNodeEntry findNode;             /* 0x50 */
} ApeAnimTreeNodeVtable;

typedef struct AnimNodeVtable {
    char pad_00[0x30];
    FindChannelEntry findChannel;       /* 0x30 */
} AnimNodeVtable;

typedef struct AnimNode {
    char pad_00[0x2C];
    AnimNodeVtable *vtable;             /* 0x2C */
} AnimNode;

typedef struct ApeAnimTreeNode {
    char pad_00[0x24];
    ApeAnimTreeNodeVtable *vtable;      /* 0x24 */
} ApeAnimTreeNode;

typedef struct ParentPart {
    char pad_00[0x40];
    int partId;                         /* 0x40 */
} ParentPart;

typedef struct ParentLink {
    ParentPart *part;                   /* 0x00 */
} ParentLink;

typedef struct ApePointMassBoneJoint {
    int partId;                         /* 0x00 */
    char pad_04[0x1C];
    void *channel;                      /* 0x20 */
    void *parentChannel;                /* 0x24 */
    char pad_28[0x20];
    ParentLink *parent;                 /* 0x48 */
} ApePointMassBoneJoint;

extern const char D_FE_0012E658[];      /* "rot" */
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);

static __inline__ AnimNode *FindNode(ApeAnimTreeNode *tree, int partId)
{
    return tree->vtable->findNode.call((char *)tree + tree->vtable->findNode.offset, partId);
}

static __inline__ void *FindChannel(AnimNode *node, const char *name)
{
    FindChannelEntry *entry = &node->vtable->findChannel;

    return entry->call((char *)node + entry->offset, GenerateHash32__7ApeHashPCc(name));
}

void AssignChannels__21ApePointMassBoneJointP15ApeAnimTreeNode(ApePointMassBoneJoint *self, ApeAnimTreeNode *tree)
{
    AnimNode *node;
    void *channel;

    node = FindNode(tree, self->partId);
    if (node != 0) {
        channel = FindChannel(node, D_FE_0012E658);
        if (channel != 0) {
            self->channel = channel;
        }
    }
    if (self->parent != 0) {
        node = FindNode(tree, self->parent->part->partId);
        if (node != 0) {
            channel = FindChannel(node, D_FE_0012E658);
            if (channel != 0) {
                self->parentChannel = channel;
            }
        }
    }
}
