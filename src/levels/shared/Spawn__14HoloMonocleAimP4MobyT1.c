/* Spawn__14HoloMonocleAimP4MobyT1 -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Attaches the aim effect to a target for its owner, remembers one of the
 * target's flags and sets it.
 */

typedef struct Moby {
    char pad_00[0x64];
    int flags;                      /* 0x64 */
} Moby;

typedef struct VirtualEntry {
    short delta;
    short index;
    void (*function)();
} VirtualEntry;

typedef struct HoloMonocleAim {
    struct HoloMonocleAim *next;    /* 0x00 */
    struct HoloMonocleAim *previous; /* 0x04 */
    VirtualEntry *vtable;           /* 0x08 */
    Moby *owner;                    /* 0x0C */
    unsigned char savedFlag;        /* 0x10 */
} HoloMonocleAim;

void Spawn__14HoloMonocleAimP4MobyT1(HoloMonocleAim *self, Moby *owner, Moby *target)
{
    self->vtable[3].function((char *)self + self->vtable[3].delta, target);
    self->owner = owner;
    self->savedFlag = (target->flags >> 18) & 1;
    target->flags |= 0x40000;
}
