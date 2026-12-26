/* func_00176368 -- 12 bytes.
 *
 * snAllBreaksOut in the table of names of the executable. A hook of the module loader for a
 * debugger, called before the loader changes the code of a module. It holds one empty
 * instruction, which the retail code has in front of its return.
 *
 * SYSTEM BLOCK: docs/system-blocks.md has the evidence of the one statement.
 *
 * Reference: OpenRAC/rac5-sm-decomp, src/boot/snAllBreaksOut.c.
 */

/* One empty instruction, a place for a breakpoint. */
static __inline__ void EeNop(void)
{
    __asm__ __volatile__(".set noreorder\n\tnop\n\t.set reorder");
}

void func_00176368(void)
{
    EeNop();
}
