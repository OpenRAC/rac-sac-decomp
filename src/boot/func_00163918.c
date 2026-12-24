/* func_00163918 -- 256 bytes.
 *
 * A function of the boot executable at 0x00163918; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Copies one 0x128-byte record out of a table. Returns 33 if there is no table
 * and 37 if the index is out of range; with a count of 0, index 0 is accepted.
 */

typedef struct Record {
    char name[0x100];
    int unk_100[3];
    unsigned int length; /* 0x10C */
    int unk_110[6];
} Record;

typedef struct Table {
    int count;                               /* 0x00 */
    Record *records;                         /* 0x04 */
} Table;

int func_00163918(Table *self, int index, Record *record)
{
    if (self->records == 0) {
        return 33;
    }
    if (index < 0 || (self->count == 0 && index > 0) || (self->count > 0 && index >= self->count)) {
        return 37;
    }
    *record = self->records[index];
    return 0;
}
