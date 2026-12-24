/* func_00166AC0 -- 108 bytes.
 *
 * A function of the boot executable at 0x00166AC0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the name and the offset of one sync point of an entry. Entries with the
 * mode bit 0x4000 store offsets only, so the name is null. Returns 0.
 */

typedef struct SyncPoint {
    int offset;                 /* 0x000 */
    char name[0x100];           /* 0x004 */
} SyncPoint;

typedef struct Entry {
    char pad_00[0x30];
    unsigned int mode;          /* 0x30 */
} Entry;

typedef struct Codec {
    char pad_00[0x138];
    Entry **entries;            /* 0x138 */
    char pad_13C[0x14];
    int **syncData;             /* 0x150: two words of header, then the sync points */
} Codec;

int func_00166AC0(Codec *self, int index, int point, char **name, int *offset)
{
    int *data = self->syncData[index];

    data += 2;
    if (self->entries[index]->mode & 0x4000) {
        *name = 0;
        *offset = data[point];
    } else {
        SyncPoint *entry = (SyncPoint *)data + point;

        *name = entry->name;
        *offset = entry->offset;
    }
    return 0;
}
