/* CanActivate__23AlertMoveToValidFirePos -- 68 bytes. LEVEL1.REL 0x239930 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x1C; 6 of 17 words differ. The compiled body
 * is 64 bytes.
 * Retail's skip branch is one instruction further, and it normalises the
 * inner result with sltu into the return register and then copies it to the
 * result register. The attempt writes the normalised value straight to the
 * result register. Mismatch class: join copy / register allocation;
 * if-form, logical-and, ternary and narrow-return variants all gave the
 * same result.
 *
 * Reports whether the move-to-valid-fire-position step can activate; the
 * inner check is consulted only when the attached state's type (via a
 * reference at offset 0x28) equals 3.
 *
 * Reopen by checking the inner callee's declared return type against its
 * definition, then re-running the join with that exact type.
 */
struct AlertStateType {
    unsigned char pad00[0x10];
    int type;                   /* 0x10 */
};

struct AlertStateRef {
    struct AlertStateType *state;       /* 0x00 */
};

struct AlertMoveToValidFirePos {
    unsigned char pad00[0x28];
    struct AlertStateRef *ref;  /* 0x28 */
};

extern int CanActivate__18MoveToValidFirePos(void *self);

int CanActivate__23AlertMoveToValidFirePos(struct AlertMoveToValidFirePos *self)
{
    int result = 0;

    if (self->ref->state->type == 3)
        result = CanActivate__18MoveToValidFirePos(self) != 0;
    return result;
}
