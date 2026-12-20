/* CanActivate__22Amoeboid_MoveToFirePos -- 72 bytes. LEVEL16.REL 0x0BCA70 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x20; 6 of 18 words differ. The compiled body
 * is 68 bytes.
 * The skip branch is one instruction short. Retail normalises the call
 * result into the return register and copies it to the result register
 * before the join; the attempt normalises directly into the result
 * register. Mismatch class: join copy / register allocation.
 *
 * Reports whether the Amoeboid move-to-fire-position state can activate:
 * only when the owning state's mode word equals 3, and then only when the
 * controlled move-to-fire-position base check succeeds.
 *
 * Reopen when a matched same-shape sibling can supply the correct source
 * form; a two-return layout is the untried direction.
 */
/* CanActivate__22Amoeboid_MoveToFirePos -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the state can activate: only when the owning state's mode
 * word at 0x50 equals 3, and then only when the base check succeeds.
 *
 * Adapted from rac-sac-decomp src/levels/01_museum/Timestep__23AlertMoveToValidFirePosf.c.
 */

extern int CanActivate__23ControlledMoveToFirePos(char *self);

int CanActivate__22Amoeboid_MoveToFirePos(char *self)
{
    char *obj;
    int result;

    obj = *(char **)(*(char **)(self + 0x4) + 0x10);
    result = 0;
    if (*(int *)(*(char **)(obj + 0x58) + 0x50) == 3)
        result = CanActivate__23ControlledMoveToFirePos(self) != 0;
    return result;
}
