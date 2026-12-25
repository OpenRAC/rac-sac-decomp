/* CanActivate__25ControlledMoveToAttackPos -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the state has both an enemy and an attack to work with.
 */

typedef struct ControlledMoveToAttackPos {
    char pad_00[0x14];
    struct Moby *enemy; /* 0x14 */
    unsigned int *attack; /* 0x18 */
} ControlledMoveToAttackPos;

/* The form a C++ bool result takes in C. */
typedef struct Bool {
    unsigned char value; /* 0x00 */
} Bool;

static __inline__ Bool HasAttack(ControlledMoveToAttackPos *self)
{
    Bool result;

    result.value = self->enemy != 0 && self->attack != 0;
    return result;
}

int CanActivate__25ControlledMoveToAttackPos(ControlledMoveToAttackPos *self)
{
    return HasAttack(self).value;
}
