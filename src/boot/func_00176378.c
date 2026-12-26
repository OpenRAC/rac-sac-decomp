/* func_00176378 -- 12 bytes.
 *
 * snAllBreaksIn in the table of names of the executable. A hook of the module loader for a
 * debugger, called after the loader has changed the code of a module. It holds one empty
 * instruction, which the retail code has in front of its return. Its callers declare a
 * result, which they do not read; the function sets none.
 *
 * SYSTEM BLOCK: docs/system-blocks.md has the evidence of the one statement.
 *
 * Ported from OpenRAC/rac5-sm-decomp, src/boot/snAllBreaksIn.c.
 */

/* One empty instruction, a place for a breakpoint. */
static __inline__ void EeNop(void)
{
    __asm__ __volatile__(".set noreorder\n\tnop\n\t.set reorder");
}

int func_00176378(void)
{
    EeNop();
}
