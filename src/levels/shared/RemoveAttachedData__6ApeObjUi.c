/* RemoveAttachedData__6ApeObjUi -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the data attached to the object when it has the given key.
 */

typedef struct AttachedData {
    unsigned int key;               /* 0x00 */
    void *data;                     /* 0x04 */
} AttachedData;

typedef struct ApeObj {
    char pad_00[0x100];
    AttachedData attached;          /* 0x100 */
} ApeObj;

void RemoveAttachedData__6ApeObjUi(ApeObj *self, unsigned int key)
{
    AttachedData *attached = &self->attached;

    if (attached->key == key) {
        attached->key = 0;
        attached->data = 0;
    }
}
