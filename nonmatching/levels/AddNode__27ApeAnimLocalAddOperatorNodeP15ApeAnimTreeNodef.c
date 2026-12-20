/* AddNode__27ApeAnimLocalAddOperatorNodeP15ApeAnimTreeNodef -- 92 bytes. FE.REL 0x097620 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x8; 6 of 23 words differ.
 * Same result as the other operator variants sharing this retail body: the
 * compiled code stores the node local first, while retail spills the weight
 * and return address first, loads the count, and stores the node local
 * afterwards. Registers agree; this is a store-order and scheduling
 * mismatch.
 *
 * Appends a child node to the operator's node array, sets that node's
 * parent pointer to the operator when the node pointer is non-null, appends
 * the float weight to the weight array, and returns the node count read
 * before the append.
 *
 * Reopen together with the identical Add and Merge variants, since one
 * source form must satisfy all three; try reading the count before the node
 * local exists or reordering which local has its address taken first.
 */
typedef struct ApeAnimMergeOperatorNode ApeAnimMergeOperatorNode;
typedef struct ApeAnimTreeNode ApeAnimTreeNode;

struct ApeArray {
    void *items;
    unsigned short count;
    unsigned short capacity;
};

extern int Append__t9ApeTArray1ZP15ApeAnimTreeNodeRCP15ApeAnimTreeNode(struct ApeArray *list, ApeAnimTreeNode **elem);
extern int Append__t9ApeTArray1ZfRCf(struct ApeArray *list, float *elem);

struct ApeAnimTreeNode {
    unsigned char prefix[4];
    ApeAnimMergeOperatorNode *parent;   /* 0x04 */
};

struct ApeAnimMergeOperatorNode {
    char               pad_00[0x0C];
    struct ApeArray    m_nodes;       /* 0x0C */
    char               pad_0E[0x28 - 0x0C - sizeof(struct ApeArray)];
    struct ApeArray    m_weights;     /* 0x28 */
};

unsigned short AddNode__27ApeAnimLocalAddOperatorNodeP15ApeAnimTreeNodef(
    ApeAnimMergeOperatorNode *self, ApeAnimTreeNode *node, float weight)
{
    unsigned short index;
    ApeAnimTreeNode *entry;
    struct ApeArray *list;

    list = &self->m_nodes;
    index = list->count;
    entry = node;
    Append__t9ApeTArray1ZP15ApeAnimTreeNodeRCP15ApeAnimTreeNode(list, &entry);
    if (entry != 0) {
        entry->parent = self;
    }
    Append__t9ApeTArray1ZfRCf(&self->m_weights, &weight);
    return index;
}
