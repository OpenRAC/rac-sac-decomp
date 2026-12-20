/* DestroyMoby__33HenchbotGondola_KnucklesKnockback -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Knuckles-knockback destroy callback for the gondola henchbot: triggers the
 * boom for the moby's state and then destroys the moby.
 *
 * Adapted from rac-sac-decomp src/levels/10_carnival/DestroyMoby__34HenchbotCarnival_KnucklesKnockback.c.
 */

struct Moby;

struct MobyExt {
    unsigned char pad_00[0x28];
    int field_28;
};

struct MobyFull {
    unsigned char pad_00[0x58];
    struct MobyExt *ext;   /* 0x58 */
};

struct StateMachine {
    unsigned char reserved[0x10];
    struct Moby *moby;     /* 0x10 */
};

struct ActorState {
    unsigned char reserved[4];
    const struct StateMachine *machine;   /* 0x04 */
};

extern void HenchbotGondola_GoBoom__FP4Moby13HENCHBOT_BOOM(struct Moby *moby, int flag);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);

void DestroyMoby__33HenchbotGondola_KnucklesKnockback(struct ActorState *state)
{
    struct Moby *moby = state->machine->moby;
    HenchbotGondola_GoBoom__FP4Moby13HENCHBOT_BOOM(moby, ((struct MobyFull *)moby)->ext->field_28 != 0);
    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
}
