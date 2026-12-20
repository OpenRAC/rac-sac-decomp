/* Init__18SentryTurret02WaitPC19BasicPlayAnimConfigP5StateT2 -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the base play-animation initializer, then records the state argument
 * passed as the last parameter.
 *
 * Adapted from OpenRAC/rac-sac-decomp src/levels/shared/Init__13AlertPlayAnimPC19BasicPlayAnimConfigP5StateP17AlertBehaviorData.c.
 */

struct SentryTurret02Wait {
    char pad_00[0x14];
    void *state_14;         /* 0x14 */
};

extern void Init__13BasicPlayAnimPC19BasicPlayAnimConfigP5State(void *self, void *config, void *state);

void Init__18SentryTurret02WaitPC19BasicPlayAnimConfigP5StateT2(struct SentryTurret02Wait *self, void *config, void *state, void *state2)
{
    Init__13BasicPlayAnimPC19BasicPlayAnimConfigP5State(self, config, state);
    self->state_14 = state2;
}
