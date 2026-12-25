/* CanActivate__23ControlledMoveToFirePos -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the state has both an enemy and an attack to work with.
 */

typedef struct ControlledMoveToFirePos {
    char pad_00[0x14];
    struct Moby *enemy; /* 0x14 */
    unsigned int *attack; /* 0x18 */
} ControlledMoveToFirePos;

/* The form a C++ bool result takes in C. */
typedef struct Bool {
    unsigned char value; /* 0x00 */
} Bool;

static __inline__ Bool HasAttack(ControlledMoveToFirePos *self)
{
    Bool result;

    result.value = self->enemy != 0 && self->attack != 0;
    return result;
}

int CanActivate__23ControlledMoveToFirePos(ControlledMoveToFirePos *self)
{
    return HasAttack(self).value;
}
