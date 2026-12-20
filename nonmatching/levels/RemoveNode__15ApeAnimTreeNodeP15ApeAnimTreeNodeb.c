/* RemoveNode__15ApeAnimTreeNodeP15ApeAnimTreeNodeb -- 140 bytes. FE.REL 0x0E77C8 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x3D; 2 of 35 words differ.
 * Everything matches except the add that forms the address of the array
 * element: the compiled code uses the opposite operand order from retail,
 * and the following load uses the other register. This is an operand-order
 * mismatch in address arithmetic.
 *
 * Searches a node's child array for a given child and deletes it when
 * found, then, if the flag is set and a node was supplied, calls that
 * node's virtual hook with a this-adjusted pointer.
 *
 * Reopen with the array modelled as a template-style array class with an
 * inline indexing accessor (matching the Delete helper's owner type), or
 * with a pointer-walking loop, since the operand order of the element
 * address add depends on how the index scaling is expressed.
 */
struct ApeArray {
    void **items;          /* 0x00 */
    unsigned short count;  /* 0x04 */
};

extern void Delete__t9ApeTArray1ZP15ApeAnimTreeNodei(struct ApeArray *self, int index);

struct ApeAnimTreeNodeOps {
    unsigned char pad_00[0x10];          /* 0x00 */
    short thisOffset;                    /* 0x10 */
    unsigned char pad_12[0x2];           /* 0x12 */
    void (*hook)(void *self, int arg);   /* 0x14 */
};

struct ApeAnimTreeNode {
    unsigned char pad_00[0x0C];                /* 0x00 */
    struct ApeArray children;                  /* 0x0C */
    unsigned char pad_14[0x10];                /* 0x14 */
    struct ApeAnimTreeNodeOps *ops;            /* 0x24 */
};

void RemoveNode__15ApeAnimTreeNodeP15ApeAnimTreeNodeb(struct ApeAnimTreeNode *self,
                                                      struct ApeAnimTreeNode *child,
                                                      int flag)
{
    struct ApeArray *children = &self->children;
    unsigned int i;

    for (i = 0; i < children->count; i++) {
        if (((void **)self->children.items)[i] == child) {
            Delete__t9ApeTArray1ZP15ApeAnimTreeNodei(children, i);
            break;
        }
    }
    if (flag) {
        if (child)
            child->ops->hook((char *)child + child->ops->thisOffset, 3);
    }
}
