/* GadgetBotLever_Claim__FP4MobyT0 -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Claims the gadget bot lever for a claimer when the lever query accepts it,
 * recording the claimer in the lever state and returning 1; otherwise 0.
 */

struct GadgetBotLeverState {
    unsigned char pad_00[0x1C];
    void *claimer_1C;           /* 0x1C */
};

struct GadgetBotLeverMoby {
    unsigned char pad_00[0x58];
    struct GadgetBotLeverState *state_58;   /* 0x58 */
};

extern int GadgetBotLever_QueryClaim__FP4MobyT0(struct GadgetBotLeverMoby *self, void *claimer);

int GadgetBotLever_Claim__FP4MobyT0(struct GadgetBotLeverMoby *self, void *claimer)
{
    struct GadgetBotLeverState *state = self->state_58;
    int result;

    if (GadgetBotLever_QueryClaim__FP4MobyT0(self, claimer)) {
        result = 1;
        state->claimer_1C = claimer;
    } else {
        result = 0;
    }
    return result;
}
