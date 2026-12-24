/* Level08Turret_IsActive__FP4Moby -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the turret is alive and has not blown up.
 */

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;        /* 0x46 */
    char pad_47[0x1D];
    unsigned int flags;         /* 0x64 */
} Moby;

/* A C++ bool result. */
typedef struct Bool {
    unsigned char value;        /* 0x00 */
} Bool;

Bool Level08Turret_IsActive__FP4Moby(Moby *self)
{
    Bool active;

    active.value = 0;
    if (self->flags & 1) {
        active.value = self->phase != 6;
    }
    return active;
}
