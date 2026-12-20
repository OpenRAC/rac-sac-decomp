/* End__15GadgetbotAttack -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Notifies the final boss fight controller that the suit is deactivating,
 * then clears the flag byte at offset 0xFE of the attack's data block.
 */

struct GadgetbotAttackSub {
    unsigned char pad_00[0x38];
    void *mobyRef;                      /* 0x38 */
};

struct GadgetbotAttackMoby {
    unsigned char pad_00[0x54];
    struct GadgetbotAttackSub *sub;     /* 0x54 */
    unsigned char *data;                /* 0x58 */
};

struct GadgetbotAttackMachine {
    unsigned char pad_00[0x10];
    struct GadgetbotAttackMoby *moby;   /* 0x10 */
};

struct GadgetbotAttackState {
    unsigned char pad_00[0x4];
    struct GadgetbotAttackMachine *machine;     /* 0x04 */
};

extern void FinalBossFightController_NotifySuitDeactivating__FP4Moby(void *moby);

void End__15GadgetbotAttack(struct GadgetbotAttackState *self)
{
    struct GadgetbotAttackMoby *moby;
    unsigned char *data;

    moby = self->machine->moby;
    data = moby->data;
    FinalBossFightController_NotifySuitDeactivating__FP4Moby(moby->sub->mobyRef);
    data[0xFE] = 0;
}
