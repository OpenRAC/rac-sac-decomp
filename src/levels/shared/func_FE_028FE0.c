/* func_FE_028FE0 -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the four parts of a colour entry: from the lookup when it knows the entry, otherwise
 * from one of the two tables of the globals.
 */

typedef struct {
    unsigned char c[4];
} Entry;

typedef struct McpGlobals {
    char pad_000[0x1C8];
    Entry *table0;                          /* 0x1C8 */
    Entry *table1;                          /* 0x1CC */
} McpGlobals;

extern McpGlobals *g_pMcpGlobals;

extern int func_FE_034EE8(unsigned char index, unsigned char *a, unsigned char *b, unsigned char *c, unsigned char *d,
    unsigned char table);

Entry func_FE_028FE0(unsigned char index, unsigned char table)
{
    unsigned char c[4];
    Entry entry;

    if (func_FE_034EE8(index, &c[0], &c[1], &c[3], &c[2], table)) {
        entry = *(Entry *)c;
        return entry;
    }
    c[0] = index << 4;
    c[1] = index & 0xF0;
    switch (table) {
    case 0:
        c[2] = g_pMcpGlobals->table0[index].c[2];
        c[3] = g_pMcpGlobals->table0[index].c[3];
        break;
    case 1:
        c[2] = g_pMcpGlobals->table1[index].c[2];
        c[3] = g_pMcpGlobals->table1[index].c[3];
        break;
    }
    entry = *(Entry *)c;
    return entry;
}
