/* Init__13AlertPlayAnimPC19BasicPlayAnimConfigP5StateP17AlertBehaviorData -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the base play-animation initializer, then records the alert behavior data.
 *
 * Adapted from OpenRAC/rac-sac-decomp src/levels/shared/Init__11AlertGetHitPC17BasicGetHitConfigP5StateP17AlertBehaviorData.c.
 */

struct AlertPlayAnim {
    char pad_00[0x14];
    void *behavior_14;      /* 0x14 */
};

extern void Init__13BasicPlayAnimPC19BasicPlayAnimConfigP5State(void *self, void *config, void *state);

void Init__13AlertPlayAnimPC19BasicPlayAnimConfigP5StateP17AlertBehaviorData(struct AlertPlayAnim *self, void *config, void *state, void *behavior)
{
    Init__13BasicPlayAnimPC19BasicPlayAnimConfigP5State(self, config, state);
    self->behavior_14 = behavior;
}
