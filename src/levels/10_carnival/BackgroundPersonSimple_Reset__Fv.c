/* BackgroundPersonSimple_Reset__Fv -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the animation tables and accumulators of all background people.
 */

typedef struct LWANIM_Table {
    void *first_00;         /* 0x00 */
    int count_04;           /* 0x04 */
} LWANIM_Table;

typedef struct Person {
    char pad_00[0x1C];
    int accumulator;        /* 0x1C */
    LWANIM_Table table;     /* 0x20 */
    char pad_28[0x38];
} Person;

typedef struct PersonManager {
    char pad_00[0x1C];
    Person *persons;        /* 0x1C */
    int count;              /* 0x20 */
    int unk_24;             /* 0x24 */
} PersonManager;

extern PersonManager D_L10_003B6768;
extern void LWANIM_TableReset__FP12LWANIM_Table(LWANIM_Table *table);
extern void LWANIM_AccumulatorReset__FP18LWANIM_Accumulator(void *accumulator);

void BackgroundPersonSimple_Reset__Fv(void)
{
    int i;

    D_L10_003B6768.unk_24 = 0;
    for (i = 0; i < D_L10_003B6768.count; i++) {
        Person *person = &D_L10_003B6768.persons[i];

        LWANIM_TableReset__FP12LWANIM_Table(&person->table);
        LWANIM_AccumulatorReset__FP18LWANIM_Accumulator(&person->accumulator);
    }
}
