/* SetTranslation__6ApeObjRC5AVec3 -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the position row of the local matrix of the object and marks the
 * object dirty.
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

void SetTranslation__6ApeObjRC5AVec3(ApeObj *self, const u128 *position)
{
    self->mtx.row[3] = *position;
    Dirty__6ApeObj(self);
}
