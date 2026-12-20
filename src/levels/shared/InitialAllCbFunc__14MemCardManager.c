/* InitialAllCbFunc__14MemCardManager -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the memory card manager's callback table and then points each
 * table slot at the matching entry of the static task table.
 */

typedef struct MemCardManager {
    unsigned char pad_00[0x64];  /* 0x00 */
    int table[1];
} MemCardManager;

extern void *memset(void *, int, unsigned int);
extern unsigned char _14MemCardManager$s_taskTable[];

void InitialAllCbFunc__14MemCardManager(MemCardManager *self)
{
    unsigned char *p;
    unsigned char *end;

    memset(self->table, 0, 0x70);
    p = _14MemCardManager$s_taskTable;
    end = p + 0xF0;
    do {
        self->table[*(int *)p] = (int)p;
        p += 0x14;
    } while (p < end);
}
