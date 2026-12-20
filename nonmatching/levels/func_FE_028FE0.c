/* func_FE_028FE0 -- 304 bytes. FE.REL 0x028FE0 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x100; 11 of 76 words differ. The compiled
 * body is 308 bytes.
 * Everything up to the final packing of the returned four bytes matches
 * retail. Where the return value is packed, retail forms its 64-bit mask
 * with a load-upper, an or, a one-bit shift and another or, while the
 * attempt builds the same mask value from a negative one with two 16-bit
 * shifts. That extra instruction, and the shifted position of the register
 * restores and the return, account for the remaining difference. The class
 * is constant materialization and scheduling in struct-return packing.
 *
 * Builds a four-byte palette entry from an index and a table selector. A
 * helper fills the entry first, and if it reports nothing, the entry is
 * built from the index and one of two palette tables in a global structure.
 *
 * Reopen with the entry returned directly from a single local built field
 * by field, or with the struct copied through a union or a different
 * intermediate, since the extra copy appears to steer the packing.
 */
struct Col {
    unsigned char a, b, c, d;
};

struct McpPal {
    char pad[0x1C8];
    unsigned char (*t0)[4];
    unsigned char (*t1)[4];
};

extern struct McpPal *g_pMcpGlobals;
extern int func_FE_034EE8(unsigned char idx, unsigned char *pa, unsigned char *pb,
                          unsigned char *pd, unsigned char *pc, unsigned char sel);

struct Col func_FE_028FE0(unsigned char idx, unsigned char sel)
{
    struct Col r;
    struct Col o;

    if (func_FE_034EE8(idx, &r.a, &r.b, &r.d, &r.c, sel) == 0) {
        r.a = idx << 4;
        r.b = idx & 0xF0;
        switch (sel) {
        case 0:
            r.c = g_pMcpGlobals->t0[idx][2];
            r.d = g_pMcpGlobals->t0[idx][3];
            break;
        case 1:
            r.c = g_pMcpGlobals->t1[idx][2];
            r.d = g_pMcpGlobals->t1[idx][3];
            break;
        }
    }
    o = r;
    return o;
}
