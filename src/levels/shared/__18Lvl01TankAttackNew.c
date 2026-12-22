/* __18Lvl01TankAttackNew -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the tank's attack state, not started, with a cooldown that never ends.
 */

typedef struct Lvl01TankAttackNew {
    void *next;                     /* 0x00 */
    void *brain;                    /* 0x04 */
    const void *vtable;             /* 0x08 */
    char pad_0C[8];
    unsigned int cooldown;          /* 0x14 */
} Lvl01TankAttackNew;

extern const char D_L01_00284058[];

Lvl01TankAttackNew *__18Lvl01TankAttackNew(Lvl01TankAttackNew *self)
{
    self->vtable = D_L01_00284058;
    self->cooldown = 0x80000000;
    self->next = 0;
    self->brain = 0;
    return self;
}
