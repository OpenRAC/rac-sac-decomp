/* Begin__12KnucklePunch -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the base punch start, then activates the knuckle punch state on the
 * owning state machine.
 */

extern void Begin__5Punch(char *self);
extern void SetActiveState__12StateMachineP5State(char *machine, char *state);

void Begin__12KnucklePunch(char *self)
{
    char *owner;

    Begin__5Punch(self);
    owner = *(char **)(*(char **)(self + 0x4) + 0x10);
    SetActiveState__12StateMachineP5State(owner + 0xAB4, owner + 0xCC4);
}
