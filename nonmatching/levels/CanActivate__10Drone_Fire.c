/* CanActivate__10Drone_Fire -- 72 bytes. LEVEL16.REL 0x0E1940 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x20; 6 of 18 words differ. The compiled body
 * is 68 bytes.
 * Retail passes the comparison result through v0 and then into the join
 * register, while the compiled code writes it directly to the final
 * register, so the compiled body is one instruction shorter and the earlier
 * skip branch lands one slot short. Mismatch class: result copy and
 * register allocation.
 *
 * Returns whether the chained state type is 3 and the nested fire-with-turn
 * activation check passes, otherwise zero.
 *
 * Reopen with an explicit else assigning zero, or with the nested check
 * returned through a differently typed value, so the join variable is
 * separate from the compare result.
 */
struct CA_Type {
    unsigned char pad00[0x30];
    int type;                   /* 0x30 */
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

int CanActivate__10Drone_Fire(struct CA_Self *self)
{
    int result = 0;

    if (self->link->link->type->type == 3)
        result = CanActivate__22FireProjectileWithTurn(self) != 0;
    return result;
}
