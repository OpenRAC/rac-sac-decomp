/* ForAllChildren__6ApeObjPFR6ApeObjPv_bPvb -- 156 bytes. FE.REL 0x0B69E8 (31 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0.
 * This form links exactly at every placement,
 * but only through a construct the rules do not accept:
 * One function per file, and its bounds: a second definition,
 * func_FE_0B6A70 (a counting visitor), in the same file. The unit's
 * 156-byte extent covers ForAllChildren, which ends at 0x0B6A6C, and a
 * separate 20-byte function at 0x0B6A70, so the unit needs re-bounding.
 *
 * Calls a visitor on the object (optionally) and then on each child in
 * turn, stopping at the first visitor that returns zero.
 *
 * Reopen when the unit is re-bounded at 0x0B6A70; the walk alone is then the
 * whole of this function.
 */
struct ApeObj {
    unsigned char pad_00[0xF8];
    struct ApeObj *nextSibling;   /* 0xF8 */
    struct ApeObj *firstChild;    /* 0xFC */
};

typedef int (*ApeObjVisitor)(struct ApeObj *object, void *data);

int ForAllChildren__6ApeObjPFR6ApeObjPv_bPvb(struct ApeObj *self, ApeObjVisitor visit, void *data, int includeSelf)
{
    struct ApeObj *child;

    if (includeSelf) {
        if (!visit(self, data)) {
            return 0;
        }
    }
    child = self->firstChild;
    while (child != 0) {
        if (!visit(child, data)) {
            return 0;
        }
        child = child->nextSibling;
    }
    return 1;
}

/* Visitor that counts the objects it is given; follows the walk in the same body. */
int func_FE_0B6A70(struct ApeObj *object, void *data)
{
    int *count = data;

    *count += 1;
    return 1;
}
