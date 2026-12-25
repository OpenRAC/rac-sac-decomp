/* func_00176448 -- 140 bytes.
 *
 * A function of the boot executable at 0x00176448; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Fills the record at D_0028AC68: two words from record 2 and two words from
 * record 3 of the list that func_001763F8 searches. A word stays at its maximum
 * when the record is missing.
 */

typedef struct Record {
    unsigned short value;       /* 0x00 */
    unsigned char id;           /* 0x02 */
    unsigned char count;        /* 0x03 */
    unsigned int words[2];      /* 0x04 */
} Record;

typedef struct Info {
    unsigned int first[2];      /* 0x00 */
    unsigned int second[2];     /* 0x08 */
} Info;

extern Info D_0028AC68;
extern Record *func_001763F8(int id);

void func_00176448(void)
{
    Record *record;

    D_0028AC68.first[0] = D_0028AC68.first[1] = 0xFFFFFFFF;
    D_0028AC68.second[0] = D_0028AC68.second[1] = 0xFFFFFFFF;
    record = func_001763F8(2);
    if (record) {
        D_0028AC68.first[0] = record->words[0];
        D_0028AC68.first[1] = record->words[1];
    }
    record = func_001763F8(3);
    if (record) {
        D_0028AC68.second[0] = record->words[0];
        D_0028AC68.second[1] = record->words[1];
    }
}
