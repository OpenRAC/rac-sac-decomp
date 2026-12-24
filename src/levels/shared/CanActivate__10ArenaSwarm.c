/* CanActivate__10ArenaSwarm -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the swarm behaviour has an enemy controller and a valid index in it.
 */

struct Moby;

typedef struct ArenaSwarm {
    char pad_00[0x18];
    struct Moby *controller;        /* 0x18 */
    unsigned int index;             /* 0x1C */
} ArenaSwarm;

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool HasController(const ArenaSwarm *self)
{
    Bool result;

    result.value = self->controller != 0 && self->index != 0xFF;
    return result;
}

int CanActivate__10ArenaSwarm(ArenaSwarm *self)
{
    return HasController(self).value;
}
