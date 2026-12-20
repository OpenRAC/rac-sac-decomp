/* func_FE_03ED28 -- 248 bytes. FE.REL 0x03ED28 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xD4; 9 of 62 words differ. The compiled body
 * is 252 bytes.
 * Constant materialization in the final byte merge. The mask value ends up
 * the same as retail, but the compiled code builds it from all-ones with a
 * pair of 16-bit shifts and two immediates, while retail builds it with a
 * high-half load, an immediate, a one-bit shift and a final immediate, so
 * the compiled form costs one extra instruction. Frame, table lookups and
 * the earlier merge steps match. Class: constant folding and
 * materialization in a struct-return merge.
 *
 * Builds a four-byte colour-style entry from a table index and a selector.
 * Two bytes come from the index (shifted and masked nibble) and the other
 * two are looked up in one of two tables hung off a global pointer, chosen
 * by the selector.
 *
 * Reopen with the entry returned through a union of the four bytes and an
 * unsigned word, or with the merge written explicitly as an unsigned word
 * mask operation, so the compiler folds the constant the way retail did; a
 * sibling function with the same struct-return shape that already matches
 * would settle it.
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

struct Col func_FE_03ED28(unsigned char idx, unsigned char sel)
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
