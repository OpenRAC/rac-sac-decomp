/* KlunkGadgetbotAttack_Update__FP4Mobyf -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the attack's current phase: the object in flight, the gadgetbots released, or
 * the gadgetbots firing in turn.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
} Moby;

extern void KlunkGadgetbotAttack_Launch__FP4Moby(Moby *self);
extern void KlunkGadgetbotAttack_Run__FP4Moby(Moby *self);
extern void KlunkGadgetbotAttack_Attack__FP4Moby(Moby *self);
extern void KlunkGadgetbotAttack_CheckForTermination__FP4Moby(Moby *self);

void KlunkGadgetbotAttack_Update__FP4Mobyf(Moby *self, float dt)
{
    switch (self->mode) {
    case 1:
        KlunkGadgetbotAttack_Launch__FP4Moby(self);
        break;
    case 2:
        KlunkGadgetbotAttack_Run__FP4Moby(self);
        KlunkGadgetbotAttack_CheckForTermination__FP4Moby(self);
        break;
    case 3:
        KlunkGadgetbotAttack_Attack__FP4Moby(self);
        KlunkGadgetbotAttack_CheckForTermination__FP4Moby(self);
        break;
    }
}
