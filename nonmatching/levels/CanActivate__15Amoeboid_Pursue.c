/* CanActivate__15Amoeboid_Pursue -- 72 bytes. LEVEL16.REL 0x0BC9C8 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x20; 6 of 18 words differ. The compiled body
 * is 68 bytes.
 * The skip branch is one instruction short. Retail normalises the base
 * call's result with sltu into the return register and then moves it into
 * the result register before the join; the attempt writes the normalised
 * value straight into the result register, so it is one instruction
 * smaller. Mismatch class: join-copy / register allocation.
 *
 * Reports whether the Amoeboid pursue state can activate: only when the
 * owning state's mode word equals 3, and then only when the base chase
 * check succeeds.
 *
 * Reopen after the sibling functions of this exact shape (same mode-word
 * test, different callee) are matched, then apply the winning form here;
 * alternatively try a source with the call in a separate return path rather
 * than a shared result variable.
 */
/* CanActivate__15Amoeboid_Pursue -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the state can activate: only when the owning state's mode
 * word at 0x50 equals 3, and then only when the base check succeeds.
 *
 * Adapted from rac-sac-decomp src/levels/01_museum/Timestep__23AlertMoveToValidFirePosf.c.
 */

extern int CanActivate__10BasicChase(char *self);

int CanActivate__15Amoeboid_Pursue(char *self)
{
    char *obj;
    int result;

    obj = *(char **)(*(char **)(self + 0x4) + 0x10);
    result = 0;
    if (*(int *)(*(char **)(obj + 0x58) + 0x50) == 3)
        result = CanActivate__10BasicChase(self) != 0;
    return result;
}
