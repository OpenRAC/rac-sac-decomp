/* CanActivate__10ArenaEnter -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether an entrance has been assigned: a controller and a valid slot.
 */

struct Moby;

typedef struct ArenaEnter {
    char pad_00[0x18];
    struct Moby *controller; /* 0x18 */
    unsigned int slot; /* 0x1C */
} ArenaEnter;

static __inline__ int HasSlot(const ArenaEnter *self)
{
    return self->slot != 0xFF;
}

unsigned char CanActivate__10ArenaEnter(ArenaEnter *self)
{
    long long ready = 0;

    if (self->controller != 0) {
        ready = HasSlot(self);
    }
    return ready;
}
