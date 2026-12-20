/* CanActivate__16Amoeboid_Retreat -- 72 bytes. LEVEL16.REL 0x0BC2D0 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x20; 6 of 18 words differ. The compiled body
 * is 68 bytes.
 * The skip branch is one instruction short. Retail computes the sltu
 * normalisation into the return register and then copies it into the result
 * register at the join; the attempt normalises directly into the result
 * register and omits the copy. Mismatch class: join-copy / register
 * allocation.
 *
 * Returns the base back-away check's result as a boolean, but only when the
 * owning state's mode word equals 3; otherwise returns zero.
 *
 * Reopen once a matched sibling with the same mode-word test is available
 * to copy its source form; the double-negation and temporary-variable forms
 * already failed, so a structurally different shape (separate return
 * statements) is the untried direction.
 */
/* CanActivate__16Amoeboid_Retreat -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the retreat state can activate: only when the owning
 * state's mode word at 0x50 equals 3, and then only when the base back-away
 * check succeeds.
 *
 * Adapted from rac-sac-decomp src/levels/01_museum/Timestep__23AlertMoveToValidFirePosf.c.
 */

extern int CanActivate__8BackAway(char *self);

int CanActivate__16Amoeboid_Retreat(char *self)
{
    char *obj;
    int result;

    obj = *(char **)(*(char **)(self + 0x4) + 0x10);
    result = 0;
    if (*(int *)(*(char **)(obj + 0x58) + 0x50) == 3)
        result = !!CanActivate__8BackAway(self);
    return result;
}
