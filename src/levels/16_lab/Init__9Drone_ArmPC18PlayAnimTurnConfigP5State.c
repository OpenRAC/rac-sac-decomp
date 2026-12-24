/* Init__9Drone_ArmPC18PlayAnimTurnConfigP5State -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the arming state up with its animation and the state that follows it.
 */

struct PlayAnimTurnConfig;

typedef struct State {
    char pad_00[0x10];
    struct State *next;             /* 0x10 */
} State;

extern void Init__12PlayAnimTurnPC18PlayAnimTurnConfig(State *self,
                                                       const struct PlayAnimTurnConfig *config);

void Init__9Drone_ArmPC18PlayAnimTurnConfigP5State(State *self,
                                                   const struct PlayAnimTurnConfig *config,
                                                   State *next)
{
    self->next = next;
    Init__12PlayAnimTurnPC18PlayAnimTurnConfig(self, config);
}
