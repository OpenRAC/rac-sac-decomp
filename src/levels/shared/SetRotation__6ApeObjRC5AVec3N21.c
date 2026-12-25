/* SetRotation__6ApeObjRC5AVec3N21 -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the three axes of the local matrix of the object and marks the object
 * dirty.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AMtx {
    u128 row[4];
} AMtx;

typedef struct ApeObj {
    char pad_00[0x10];
    AMtx mtx;                       /* 0x10 */
} ApeObj;

extern void Dirty__6ApeObj(ApeObj *self);

void SetRotation__6ApeObjRC5AVec3N21(ApeObj *self, const u128 *right, const u128 *up, const u128 *at)
{
    self->mtx.row[0] = *right;
    self->mtx.row[1] = *up;
    self->mtx.row[2] = *at;
    Dirty__6ApeObj(self);
}
