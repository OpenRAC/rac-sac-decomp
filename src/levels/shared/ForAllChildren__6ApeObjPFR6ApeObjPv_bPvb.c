/* ForAllChildren__6ApeObjPFR6ApeObjPv_bPvb -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls a visitor on an object, if asked, and then on each of its children, until a
 * visitor returns false.
 */

typedef struct ApeObj {
    char pad_00[0xF8];
    struct ApeObj *nextSibling;     /* 0xF8 */
    struct ApeObj *firstChild;      /* 0xFC */
} ApeObj;

typedef int (*ApeObjVisitor)(ApeObj *object, void *data);

int ForAllChildren__6ApeObjPFR6ApeObjPv_bPvb(ApeObj *self, ApeObjVisitor visit, void *data,
                                              int includeSelf)
{
    ApeObj *child;

    if (includeSelf) {
        if (!visit(self, data))
            return 0;
    }
    for (child = self->firstChild; child != 0; child = child->nextSibling) {
        if (!visit(child, data))
            return 0;
    }
    return 1;
}

/* KEEP: visitor that counts the objects it is given; it follows the walk in the same unit. */
static int func_FE_0B6A70(ApeObj *object, void *data)
{
    int *count = data;

    ++*count;
    return 1;
}
