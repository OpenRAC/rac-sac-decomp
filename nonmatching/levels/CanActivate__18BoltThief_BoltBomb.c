/* CanActivate__18BoltThief_BoltBomb -- 72 bytes. LEVEL16.REL 0x0CABF0 (3 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x20; 6 of 18 words differ. The compiled body
 * is 68 bytes.
 * The skip branch is one instruction short. Retail moves the normalised
 * call result through the return register into the result register before
 * the join; the attempt normalises straight into the result register.
 * Mismatch class: result copy / register allocation.
 *
 * Reports whether a chained state's type field (at 0x54) equals 3 and, if
 * so, whether the nested fire-projectile-with-turn activation check passes.
 *
 * Reopen when a sibling with the same shape has been matched, or try
 * restructuring into two return statements so the merge copy is generated
 * naturally.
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

extern int CanActivate__22FireProjectileWithTurn(void *self);

int CanActivate__18BoltThief_BoltBomb(struct CA_Self *self)
{
    int result = 0;

    if (self->link->link->type->type == 3)
        result = CanActivate__22FireProjectileWithTurn(self) != 0;
    return result;
}
