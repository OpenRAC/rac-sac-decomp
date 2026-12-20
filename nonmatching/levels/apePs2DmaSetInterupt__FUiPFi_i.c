/* apePs2DmaSetInterupt__FUiPFi_i -- 128 bytes. FE.REL 0x0A88E0 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x66; 2 of 32 words differ.
 * Everything matches except the register used for the constant minus one
 * that is stored back to the handle variable: retail uses v1 while the
 * attempt uses v0. The mismatch class is register allocation only.
 *
 * Installs or removes the DMA interrupt handler. With a non-null handler it
 * registers the handler and enables the interrupt; otherwise, if a handle
 * is currently stored (non-negative), it removes that handler, disables the
 * interrupt, and resets the stored handle to minus one.
 *
 * Reopen with the final reset written through a local that holds the handle
 * value or the minus one constant before the Remove call, or with the cause
 * computed with a conditional expression instead of the
 * default-then-override pattern, either of which changes register
 * lifetimes.
 */
extern int D_FE_0010A518;
extern int AddIntcHandler(int cause, int (*handler)(int), int arg);
extern void EnableIntc(int cause);
extern void RemoveIntcHandler(int cause, int handle);
extern void DisableIntc(int cause);

void apePs2DmaSetInterupt__FUiPFi_i(unsigned int flag, int (*handler)(int))
{
    int cause;

    cause = 5;
    if (flag != 1)
        cause = 0;
    if (handler) {
        D_FE_0010A518 = AddIntcHandler(cause, handler, -1);
        EnableIntc(cause);
    } else if (D_FE_0010A518 >= 0) {
        RemoveIntcHandler(cause, D_FE_0010A518);
        DisableIntc(cause);
        D_FE_0010A518 = -1;
    }
}
