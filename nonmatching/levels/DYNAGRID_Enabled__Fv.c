/* DYNAGRID_Enabled__Fv -- 40 bytes. LEVEL1.REL 0x018F38 (30 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0.
 * This form links exactly at every placement,
 * but only through a construct the rules do not accept:
 * disguised local / redundant copy: 'struct { unsigned char ready; }
 * result; result.ready = 0; if (valid) result.ready = initialized == 0;
 * return result.ready;' (a one-member anonymous struct standing in for a
 * bool local).
 * Without it: all natural forms (return a && !b; int/unsigned char local;
 * inline helper taking State*) give 36 bytes vs 40; first difference at
 * body byte 0xC.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_06_0133A8.c
 * (commit 3470a58cb).
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
typedef struct {
    unsigned char initialized;
    unsigned char valid;
} State;

extern State D_L01_0031A7A8;

int DYNAGRID_Enabled__Fv(void)
{
    struct { unsigned char ready; } result;

    result.ready = 0;
    if (D_L01_0031A7A8.valid)
        result.ready = D_L01_0031A7A8.initialized == 0;
    return result.ready;
}
