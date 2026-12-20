/* Spawn__21HoloMonocleMarkEffectP4MobyT1 -- 48 bytes. LEVEL1.REL 0x0E3BC8 (13 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xE; 5 of 12 words differ.
 * Instruction-for-instruction the same as retail except that the target
 * pointer is held in a different temporary than retail's, causing the
 * offset load, the method pointer load and the call register to be
 * renumbered. Register allocation.
 *
 * Stores the moby on the effect, then calls the target's spawn method at
 * the target's adjustment offset within the effect, passing the extra
 * argument.
 *
 * Reopen with the call written as a single expression through the target's
 * typed member, removing the local target pointer.
 */
struct HoloMarkTarget {
    char pad_00[0x18];
    short off;                  /* 0x18 */
    short pad_1A;               /* 0x1A */
    void (*spawn)(void *self, void *arg);  /* 0x1C */
};

struct HoloMarkEffect {
    char pad_00[0x8];
    char *target;               /* 0x8 */
    void *moby;                 /* 0xC */
};


void Spawn__21HoloMonocleMarkEffectP4MobyT1(struct HoloMarkEffect *self, void *moby, void *arg)
{
    struct HoloMarkTarget *t = (struct HoloMarkTarget *)self->target;

    self->moby = moby;
    t->spawn((char *)self + t->off, arg);
}
