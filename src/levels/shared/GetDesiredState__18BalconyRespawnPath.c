/* GetDesiredState__18BalconyRespawnPath -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the default state of the machine once the path is finished,
 * and this state until then.
 */

typedef struct State State;
typedef struct StateMachine StateMachine;

typedef struct BalconyRespawnPath {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[0x21];
    unsigned char finished;         /* 0x29 */
} BalconyRespawnPath;

extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

State *GetDesiredState__18BalconyRespawnPath(BalconyRespawnPath *self)
{
    if (self->finished) {
        return GetDesiredStateDefault__12StateMachine(self->machine);
    }
    return (State *)self;
}
