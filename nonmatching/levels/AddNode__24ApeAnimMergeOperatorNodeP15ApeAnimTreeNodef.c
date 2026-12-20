/* AddNode__24ApeAnimMergeOperatorNodeP15ApeAnimTreeNodef -- 92 bytes. FE.REL 0x096690 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x8; 6 of 23 words differ.
 * The compiler stores the node argument into its stack local before the
 * weight spill and before the count load. Retail spills the return address
 * and weight first, loads the count, and stores the node local last before
 * the call. Registers match; only store and load ordering differs, so this
 * is an instruction scheduling mismatch.
 *
 * Appends a child node to the merge operator's node array at offset 0xC,
 * sets the child's parent pointer to the operator when the child pointer is
 * non-null, appends the float weight to the weight array at offset 0x28,
 * and returns the node count from before the append.
 *
 * Reopen with a source form that delays creating the node local until after
 * the count has been read, or that spills the weight earlier, such as
 * taking the weight address before the node address, since the retail order
 * suggests the weight local is materialized first.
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

unsigned short AddNode__24ApeAnimMergeOperatorNodeP15ApeAnimTreeNodef(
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
