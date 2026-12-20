/* CanActivate__18SpiderBot_FireShot -- 72 bytes. LEVEL29.REL 0x10D938 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x20; 6 of 18 words differ. The compiled body
 * is 68 bytes.
 * The skip branch is one instruction short. Retail copies the normalised
 * call result through the return register into the result register before
 * the join; the attempt writes directly into the result register and omits
 * the copy. Mismatch class: result copy / register allocation.
 *
 * Reports whether a chained state's type field (at 0x68) equals 3 and, if
 * so, whether the nested fire-projectile-with-turn activation check passes.
 *
 * Reopen with a two-exit return layout (the callee's boolean returned in
 * one statement and zero in another), which no recorded attempt for this
 * function has used.
 */
struct CA_Type {
    unsigned char pad00[0x68];
    int type;                   /* 0x68 */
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

extern int CanActivate__22FireProjectileWithTurn(void *self);

int CanActivate__18SpiderBot_FireShot(struct CA_Self *self)
{
    int result = 0;

    if (self->link->link->type->type == 3)
        result = CanActivate__22FireProjectileWithTurn(self) != 0;
    return result;
}
