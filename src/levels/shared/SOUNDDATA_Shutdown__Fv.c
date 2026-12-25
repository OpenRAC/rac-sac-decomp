/* SOUNDDATA_Shutdown__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Empties the two sound configuration maps and clears the number of sound
 * configuration entries in use and the word that follows it.
 */

/* Sorted map from a name hash to a value; it remembers the last index found. */
typedef struct BankMap {
    unsigned short count;       /* 0x00 */
    unsigned short capacity;    /* 0x02 */
    char pad_04[0x18];
    int last;                   /* 0x1C */
} BankMap;

extern BankMap g_soundConfigTable;
extern BankMap g_soundBankTableMap;
extern int D_FE_000F4EF4;
extern int D_FE_000F4EF8;

static __inline__ void Clear(BankMap *map)
{
    map->count = 0;
    map->last = 0;
}

void SOUNDDATA_Shutdown__Fv(void)
{
    Clear(&g_soundConfigTable);
    Clear(&g_soundBankTableMap);
    D_FE_000F4EF4 = 0;
    D_FE_000F4EF8 = 0;
}
