/* LWANIM_TableReset__FP12LWANIM_Table -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets every state record of a table of 0x1C-byte records, using the
 * record count stored in the table header.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1CAC10.c.
 */

typedef struct LWANIM_State {
    char pad_00[0x1C];
} LWANIM_State;

typedef struct LWANIM_Table {
    LWANIM_State *first_00;    /* 0x00 */
    int count_04;              /* 0x04 */
} LWANIM_Table;

extern void LWANIM_StateReset__FP12LWANIM_State(LWANIM_State *state);

void LWANIM_TableReset__FP12LWANIM_Table(LWANIM_Table *table)
{
    LWANIM_State *s = table->first_00;
    LWANIM_State *end = s + table->count_04;

    while (s != end) {
        LWANIM_StateReset__FP12LWANIM_State(s);
        s++;
    }
}
