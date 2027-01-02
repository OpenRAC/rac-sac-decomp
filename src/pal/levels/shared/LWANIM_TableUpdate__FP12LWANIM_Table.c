/* LWANIM_TableUpdate__FP12LWANIM_Table -- 96 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Advances every animation state of a table by one frame of a twenty-fifth of a
 * second.
 */

typedef struct LWANIM_State {
    char pad_00[0x1C];
} LWANIM_State;

typedef struct LWANIM_Table {
    LWANIM_State *first_00;    /* 0x00 */
    int count_04;              /* 0x04 */
} LWANIM_Table;

extern void LWANIM_StateUpdate__FP12LWANIM_Statef(LWANIM_State *state, float dt);

void LWANIM_TableUpdate__FP12LWANIM_Table(LWANIM_Table *table)
{
    LWANIM_State *s = table->first_00;
    LWANIM_State *end = s + table->count_04;

    while (s != end) {
        LWANIM_StateUpdate__FP12LWANIM_Statef(s, 1.0f / 25.0f);
        s++;
    }
}
