/* SetRotation__6ApeObjRC4AMtx -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the three rotation rows of a matrix into the local matrix of the
 * object and marks the object dirty.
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

void SetRotation__6ApeObjRC4AMtx(ApeObj *self, const AMtx *rotation)
{
    self->mtx.row[0] = rotation->row[0];
    self->mtx.row[1] = rotation->row[1];
    self->mtx.row[2] = rotation->row[2];
    Dirty__6ApeObj(self);
}
