/* SetPart__24ApeAnimJointModifierNodeUi -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up a part by its identifier and keeps it, converted to the type the node
 * works with.
 */

typedef struct NodePart NodePart;
typedef struct PartOwner PartOwner;

typedef struct NodePartVTable {
    unsigned char pad_00[0x30];
    short castOffset;           /* 0x30 */
    short castIndex;            /* 0x32 */
    NodePart *(*cast)(void *self, unsigned int type); /* 0x34 */
} NodePartVTable;

struct NodePart {
    unsigned char pad_00[0x2C];
    const NodePartVTable *vtable; /* 0x2C */
};

typedef struct PartOwnerVTable {
    unsigned char pad_00[0x50];
    short findOffset;           /* 0x50 */
    short findIndex;            /* 0x52 */
    NodePart *(*find)(void *self, unsigned int id); /* 0x54 */
} PartOwnerVTable;

struct PartOwner {
    unsigned char pad_00[0x24];
    const PartOwnerVTable *vtable; /* 0x24 */
};

typedef struct ApeAnimJointModifierNode {
    void *parent;               /* 0x00 */
    PartOwner *owner;            /* 0x04 */
    unsigned char pad_08[0x38];
    NodePart *part;              /* 0x40 */
    NodePart *parentPart;        /* 0x44 */
} ApeAnimJointModifierNode;

void SetPart__24ApeAnimJointModifierNodeUi(ApeAnimJointModifierNode *self, unsigned int id)
{
    PartOwner *owner = self->owner;
    NodePart *part = owner->vtable->find((char *)owner + owner->vtable->findOffset, id);

    self->part = part;
    if (part)
        self->part = part->vtable->cast((char *)part + part->vtable->castOffset, 0x13DB7);
}
