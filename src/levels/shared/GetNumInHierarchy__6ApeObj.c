/* GetNumInHierarchy__6ApeObj -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the objects of the hierarchy that starts at this object. The
 * result of the walk itself is not used.
 */

struct ApeObj;

typedef int (*ApeObjVisitor)(struct ApeObj *object, void *data);

extern int D_FE_000B6A70(struct ApeObj *object, void *data);
extern int ForAllInHierarchy__6ApeObjPFR6ApeObjPv_bPvb(struct ApeObj *self, ApeObjVisitor visit, void *data, int includeSelf);

int GetNumInHierarchy__6ApeObj(struct ApeObj *self)
{
    int count = 0;

    ForAllInHierarchy__6ApeObjPFR6ApeObjPv_bPvb(self, D_FE_000B6A70, &count, 1);
    return count;
}
