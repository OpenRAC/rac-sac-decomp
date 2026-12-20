/* Init__11AlertGetHitPC17BasicGetHitConfigP5StateP17AlertBehaviorData -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the base get-hit initializer, then records the alert behavior data.
 */

struct AlertGetHit {
    char pad_00[0x18];
    void *behavior_18;      /* 0x18 */
};

extern void Init__11BasicGetHitPC17BasicGetHitConfigP5State(void *self, void *config, void *state);

void Init__11AlertGetHitPC17BasicGetHitConfigP5StateP17AlertBehaviorData(struct AlertGetHit *self, void *config, void *state, void *behavior)
{
    Init__11BasicGetHitPC17BasicGetHitConfigP5State(self, config, state);
    self->behavior_18 = behavior;
}
