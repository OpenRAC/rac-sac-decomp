/* func_00166A90 -- 48 bytes.
 *
 * A function of the boot executable at 0x00166A90; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the number of sync points of one entry, 0 when the entry has no table
 * of them. Returns 0.
 */

typedef struct SyncData {
    int unk_00;                 /* 0x00 */
    int count;                  /* 0x04 */
} SyncData;

typedef struct Codec {
    char pad_00[0x150];
    SyncData **syncData;        /* 0x150 */
} Codec;

int func_00166A90(Codec *self, int index, int *count)
{
    SyncData *data = self->syncData[index];

    if (!data) {
        *count = 0;
        return 0;
    }
    *count = data->count;
    return 0;
}
