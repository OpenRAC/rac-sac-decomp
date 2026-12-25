/* CalcBBox__C6ApeObjR8ApeAABox -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the bounding box of the object: the box of its definition,
 * transformed by the matrix of the object.
 */

typedef struct ApeAABox {
    float min[4];                   /* 0x00 */
    float max[4];                   /* 0x10 */
} ApeAABox;

typedef struct ApeIDefBase {
    char pad_00[0x10];
    ApeAABox box;                   /* 0x10 */
} ApeIDefBase;

typedef struct ApeObj {
    char pad_00[0x50];
    float ltm[4][4];                /* 0x50 */
    char pad_90[0x3C];
    ApeIDefBase *def;               /* 0xCC */
} ApeObj;

extern void Transform__8ApeAABoxRC8ApeAABoxRC4AMtx(ApeAABox *output, const ApeAABox *source, const float (*transform)[4]);

ApeAABox *CalcBBox__C6ApeObjR8ApeAABox(const ApeObj *self, ApeAABox *box)
{
    Transform__8ApeAABoxRC8ApeAABoxRC4AMtx(box, &self->def->box, self->ltm);
    return box;
}
