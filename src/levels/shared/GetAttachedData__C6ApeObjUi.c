/* GetAttachedData__C6ApeObjUi -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the data attached to the object under a key, or null.
 */

typedef struct AttachedData {
    unsigned int key;               /* 0x00 */
    void *data;                     /* 0x04 */
} AttachedData;

typedef struct ApeObj {
    char pad_00[0x100];
    AttachedData attached;          /* 0x100 */
} ApeObj;

void *GetAttachedData__C6ApeObjUi(const ApeObj *self, unsigned int key)
{
    const AttachedData *attached = &self->attached;
    void *data = 0;

    if (attached->key == key) {
        data = attached->data;
    }
    return data;
}
