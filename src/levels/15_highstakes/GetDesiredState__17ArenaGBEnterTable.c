/* GetDesiredState__17ArenaGBEnterTable -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the default state of the machine once the path is finished,
 * and this state until then.
 */

typedef struct State State;
typedef struct StateMachine StateMachine;

typedef struct ArenaGBEnterTable {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[0x20];
    unsigned char finished;         /* 0x28 */
} ArenaGBEnterTable;

extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

State *GetDesiredState__17ArenaGBEnterTable(ArenaGBEnterTable *self)
{
    if (self->finished) {
        return GetDesiredStateDefault__12StateMachine(self->machine);
    }
    return (State *)self;
}
