/* CanActivate__26AlertMoveToValidFirePosLOS -- 68 bytes. LEVEL1.REL 0x239A10 (2 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x1C; 6 of 17 words differ. The compiled body
 * is 64 bytes.
 * Same join-copy mismatch: retail takes the skip branch one instruction
 * further and normalises the call result into the return register before
 * copying it to the result register; the attempt normalises directly into
 * the result register. Mismatch class: register allocation / join copy.
 *
 * Alert-step activation check: when the attached state's type (via a
 * reference at offset 0x20) equals 3, it returns the inner
 * move-to-valid-fire-position line-of-sight check as a boolean; otherwise
 * zero.
 *
 * Reopen with a ternary or separate-return layout on this function, since
 * no such attempt is recorded for it.
 */
struct AlertStateType {
    unsigned char pad00[0x10];
    int type;                   /* 0x10 */
};

struct AlertStateRef {
    struct AlertStateType *state;       /* 0x00 */
};

struct AlertOwner {
    unsigned char pad00[0x20];
    struct AlertStateRef *ref;  /* 0x20 */
};

extern int CanActivate__21MoveToValidFirePosLOS(void *self);

int CanActivate__26AlertMoveToValidFirePosLOS(struct AlertOwner *self)
{
    int result = 0;

    if (self->ref->state->type == 3)
        result = CanActivate__21MoveToValidFirePosLOS(self) != 0;
    return result;
}
