/* func_00176358 -- 12 bytes.
 *
 * snNotifyDebugger in the table of names of the executable. A hook of the module loader for
 * a debugger, called when a module has been loaded or unloaded. It holds one empty
 * instruction, which the retail code has in front of its return.
 *
 * SYSTEM BLOCK: docs/system-blocks.md has the evidence of the one statement.
 *
 * Reference: OpenRAC/rac5-sm-decomp, src/boot/snNotifyDebugger.c.
 */

/* One empty instruction, a place for a breakpoint. */
static __inline__ void EeNop(void)
{
    __asm__ __volatile__(".set noreorder\n\tnop\n\t.set reorder");
}

void func_00176358(void)
{
    EeNop();
}
