/* ExplosiveBee_CanAttack__FP4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Tells whether a bee may attack: its timer has passed 25 and it is not of kind 1
 * or 3.
 */

typedef struct BeeState {
    char pad_00[0xB0];
    int kind;                       /* 0xB0 */
} BeeState;

typedef struct Moby {
    char pad_00[0x58];
    BeeState *state;                /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

/* A one-byte truth value. */
typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ int IsNot(int kind, int other)
{
    return kind != other;
}

int ExplosiveBee_CanAttack__FP4Moby(Moby *self)
{
    int kind = self->state->kind;
    Bool canAttack;

    canAttack.value = 0;
    if (self->timer > 25.0f && IsNot(kind, 3))
        canAttack.value = IsNot(kind, 1);
    return canAttack.value;
}
