/* func_001763F8 -- 80 bytes.
 *
 * A function of the boot executable at 0x001763F8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks through a list of records in the memory seen at 0xBC000000 for the one
 * with the given number. The word at 0xBC0003F0 locates the list, and a record
 * with a zero first word ends it. Returns the record, or 0.
 */

typedef struct Record {
    unsigned short value;       /* 0x00 */
    unsigned char id;           /* 0x02 */
    unsigned char count;        /* 0x03: words after the first one */
    unsigned int words[1];      /* 0x04 */
} Record;

Record *func_001763F8(int id)
{
    Record *record = (Record *)(*(unsigned int *)0xBC0003F0 | 0xBC000000);

    while (*(unsigned int *)record != 0) {
        if (record->id == id)
            return record;
        record = (Record *)((unsigned int *)record + record->count + 1);
    }
    return 0;
}
