/* AddNode__22ApeAnimAddOperatorNodeP15ApeAnimTreeNodef -- 92 bytes. FE.REL 0x097020 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x8; 6 of 23 words differ.
 * The function body is identical in shape to retail, but the compiler
 * stores the node argument to its stack local first, whereas retail spills
 * the return address and the float weight first, loads the old count, and
 * only then stores the node local. The count load also lands after the
 * first call setup instead of before it. This is an instruction scheduling
 * and store-order mismatch with all registers agreeing.
 *
 * Appends a child animation node to the operator's node array, sets the
 * node's parent link to the operator when the node pointer is non-null,
 * appends the float weight to a second array, and returns the node count
 * read before the append.
 *
 * Reopen with a source form that changes when the node local is created
 * relative to the count read, for example reading the count before
 * declaring or assigning the local that holds the node, or routing the
 * append through a small inline wrapper like the original templated array
 * code likely used.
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

unsigned short AddNode__22ApeAnimAddOperatorNodeP15ApeAnimTreeNodef(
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
