/* DetachEffect__14HoloMonocleAimP4Moby -- 64 bytes. LEVEL1.REL 0x0E01F0 (13 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x20; 2 of 16 words differ.
 * Only two adjacent words differ. Retail shifts the masked aim bit into
 * position before masking the old flag word, while the compiled code masks
 * the old flags first and shifts afterwards. Mismatch class: instruction
 * scheduling.
 *
 * Copies one aim flag bit from the monocle into a bit of the moby's effect
 * flag word, clearing that bit first, then calls the base effect-detach
 * routine.
 *
 * Reopen with the flag bit declared as a bitfield in the effect flag word,
 * or with the shifted bit computed into its own local before the old value
 * is loaded, which fixes the order the two operations are issued in.
 */
typedef struct {
    char pad00[0x10];
    unsigned char aimFlags;    /* 0x10 */
} HoloMonocleAim;

typedef struct {
    char pad00[0x64];
    unsigned int effectFlags;  /* 0x64 */
} EffectMoby;

extern void DetachEffect__14EffectCallbackP4Moby(void *self, void *moby);

void DetachEffect__14HoloMonocleAimP4Moby(HoloMonocleAim *self, EffectMoby *moby) {
    unsigned int flags = moby->effectFlags;
    flags &= 0xFFFBFFFFu;
    flags |= (self->aimFlags & 1) << 18;
    moby->effectFlags = flags;
    DetachEffect__14EffectCallbackP4Moby(self, moby);
}
