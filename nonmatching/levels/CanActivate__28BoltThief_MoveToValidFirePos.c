/* CanActivate__28BoltThief_MoveToValidFirePos -- 72 bytes. LEVEL16.REL 0x0C88D0 (3 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x20; 6 of 18 words differ. The compiled body
 * is 68 bytes.
 * The skip branch is one instruction short. Retail routes the normalised
 * call result through the return register into the result register before
 * the join; the attempt normalises straight into the result register,
 * omitting the copy. Mismatch class: result copy / register allocation.
 *
 * Reports whether a chained state's type field (at 0x54) equals 3 and, if
 * so, whether the nested move-to-valid-fire-position line-of-sight check
 * passes.
 *
 * Reopen when a matched sibling with the same chained-state test is
 * available, or try a two-exit return layout, which no recorded attempt for
 * this function has used.
 */
struct CA_Type {
    unsigned char pad00[0x54];
    int type;                   /* 0x54 */
};

struct CA_Link2 {
    unsigned char pad00[0x58];
    struct CA_Type *type;       /* 0x58 */
};

struct CA_Link1 {
    unsigned char pad00[0x10];
    struct CA_Link2 *link;      /* 0x10 */
};

struct CA_Self {
    unsigned char pad00[0x4];
    struct CA_Link1 *link;      /* 0x04 */
};

extern int CanActivate__21MoveToValidFirePosLOS(void *self);

int CanActivate__28BoltThief_MoveToValidFirePos(struct CA_Self *self)
{
    int result = 0;

    if (self->link->link->type->type == 3)
        result = CanActivate__21MoveToValidFirePosLOS(self) != 0;
    return result;
}
