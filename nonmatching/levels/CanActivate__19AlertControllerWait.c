/* CanActivate__19AlertControllerWait -- 68 bytes. LEVEL1.REL 0x239BB0 (2 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x1C; 6 of 17 words differ. The compiled body
 * is 64 bytes.
 * Same join-copy mismatch as the other alert checks. Retail's skip branch
 * is one instruction further and it normalises the call result with sltu
 * into the return register, then copies it to the result register; the
 * attempt normalises directly into the result register and omits the copy.
 * Mismatch class: register allocation / join copy.
 *
 * Alert-step activation check: only when the attached state's type (reached
 * via a reference at offset 0x18) equals 3 does it consult the inner
 * controller-wait check and return that result as a boolean.
 *
 * Reopen when a matching alert-step sibling is found, since several
 * variants of that shape have failed the same way; try separate return
 * statements or a different return type on the inner callee.
 */
struct AlertStateType {
    unsigned char pad00[0x10];
    int type;                   /* 0x10 */
};

struct AlertStateRef {
    struct AlertStateType *state;       /* 0x00 */
};

struct AlertOwner {
    unsigned char pad00[0x18];
    struct AlertStateRef *ref;  /* 0x18 */
};

extern int CanActivate__14ControllerWait(void *self);

int CanActivate__19AlertControllerWait(struct AlertOwner *self)
{
    int result = 0;

    if (self->ref->state->type == 3)
        result = CanActivate__14ControllerWait(self) != 0;
    return result;
}
