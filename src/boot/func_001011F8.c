/* func_001011F8 -- 64 bytes.
 *
 * Waits until the drawing hardware is done. When the wait returns -1, the
 * program stops at a breakpoint, then resets the DMA controller and the graphics
 * path.
 */

extern int func_00176290(int mode, int timeout);
extern void func_001761F0(void);
extern int func_00177688(int mode);

/* Stops at a breakpoint, with the code that the retail holds. */
static __inline__ void EeBreak(void)
{
    __asm__ __volatile__("break 0,1");
}

void func_001011F8(void)
{
    if (func_00176290(0, 0) == -1) {
        EeBreak();
        func_00177688(1);
        func_001761F0();
    }
}
