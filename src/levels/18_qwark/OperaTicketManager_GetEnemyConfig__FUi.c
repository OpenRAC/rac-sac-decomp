/* OperaTicketManager_GetEnemyConfig__FUi -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scans the eight-entry enemy table for a matching key and returns the
 * matching entry, or NULL when none matches.
 */

struct OperaEnemyEntry {
    unsigned int key;               /* 0x00 */
    char pad_04[4];                 /* 0x04 */
};

extern struct OperaEnemyEntry D_L18_0024D1D8[8];

void *OperaTicketManager_GetEnemyConfig__FUi(unsigned int key)
{
    struct OperaEnemyEntry *entry = D_L18_0024D1D8;
    unsigned int i;

    for (i = 0; i < 8; i++, entry++) {
        if (entry->key == key)
            return entry;
    }
    return 0;
}
