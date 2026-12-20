/* CanActivate__10AlertChase -- 68 bytes. LEVEL1.REL 0x239B08 (2 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x1C; 6 of 17 words differ. The compiled body
 * is 64 bytes.
 * The compiled code computes the boolean directly into the result register,
 * while retail computes it in v0 and then copies it into the join register
 * before restoring. That makes retail one instruction longer and shifts the
 * skip-branch distance. Mismatch class: register allocation and join copy.
 *
 * Returns whether the alert-chase step can activate: only when the attached
 * state has type 3 does it consult the inner chase check, otherwise it
 * returns zero.
 *
 * Reopen with an if/else that assigns the result in both arms, or a
 * conditional expression returned directly, so the boolean passes through a
 * separate join variable.
 */
struct AlertStateType {
    unsigned char pad00[0x10];
    int type;                   /* 0x10 */
};

struct AlertStateRef {
    struct AlertStateType *state;       /* 0x00 */
};

struct AlertOwner {
    unsigned char pad00[0x24];
    struct AlertStateRef *ref;  /* 0x24 */
};

extern int CanActivate__10BasicChase(void *self);

int CanActivate__10AlertChase(struct AlertOwner *self)
{
    int result = 0;

    if (self->ref->state->type == 3)
        result = CanActivate__10BasicChase(self) != 0;
    return result;
}
