/* func_FE_03F200 -- 248 bytes. FE.REL 0x03F200 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xD4; 9 of 62 words differ. The compiled body
 * is 252 bytes.
 * Identical to its twin: constant materialization in the final byte merge.
 * The mask value is the same as retail, but the compiled code constructs it
 * with a different shift and immediate sequence, costing one extra
 * instruction. Everything before the merge matches.
 *
 * Builds a four-byte colour-style entry from a table index and a selector,
 * using the same logic as its neighbouring twin: two bytes derived from the
 * index, two looked up from one of two tables behind a global pointer.
 *
 * Reopen with the same union or explicit unsigned mask form as the twin;
 * whichever source form matches one should be applied to both, since the
 * bodies are the same code at different addresses.
 */
struct Col {
    unsigned char a, b, c;
    unsigned char d;
};

struct McpPal {
    char pad0[0x1C8];
    unsigned char (*t0)[4];
    unsigned char (*t1)[4];
};

extern struct McpPal *g_pMcpGlobals;

struct Col func_FE_03F200(unsigned char idx, unsigned char sel)
{
    struct Col r;
    struct Col o;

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
    o = r;
    return o;
}
