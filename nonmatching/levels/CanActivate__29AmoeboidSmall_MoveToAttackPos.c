/* CanActivate__29AmoeboidSmall_MoveToAttackPos -- 72 bytes. LEVEL16.REL 0x0C1040 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x20; 6 of 18 words differ. The compiled body
 * is 68 bytes.
 * Retail's skip branch is one instruction further and the normalised
 * base-call result passes through the return register before being copied
 * into the result register; the attempt writes the result register
 * directly. Mismatch class: result copy / register allocation, despite many
 * source variants.
 *
 * Reports whether the small Amoeboid's move-to-attack-position state can
 * activate: only when the chained state's mode word equals 3 does it defer
 * to the controlled move-to-attack-position base check.
 *
 * Reopen with the callee's declared return type checked against its
 * definition and the join copy re-examined under that type; the do-while,
 * ternary, unsigned and logical-and forms are already exhausted.
 */
struct AmoeboidMoveCA_Type {
    unsigned char pad00[0x50];
    int type;                   /* 0x50 */
};

struct AmoeboidMoveCA_Link2 {
    unsigned char pad00[0x58];
    struct AmoeboidMoveCA_Type *type;   /* 0x58 */
};

struct AmoeboidMoveCA_Link1 {
    unsigned char pad00[0x10];
    struct AmoeboidMoveCA_Link2 *link;  /* 0x10 */
};

struct AmoeboidMoveCA_Self {
    unsigned char pad00[0x4];
    struct AmoeboidMoveCA_Link1 *link;  /* 0x04 */
};

extern int CanActivate__25ControlledMoveToAttackPos(void *self);

int CanActivate__29AmoeboidSmall_MoveToAttackPos(struct AmoeboidMoveCA_Self *self)
{
    int result = 0;

    if (self->link->link->type->type == 3) {
        int child = CanActivate__25ControlledMoveToAttackPos(self);
        result = child != 0;
    }
    return result;
}
