/* Return the state chosen by the owner's state machine. */

struct State;
struct StateMachine;

struct StateContext {
    unsigned char prefix[4];
    struct StateMachine *machine;
};

extern struct State *GetDesiredStateDefault__12StateMachine(struct StateMachine *self);

struct State *GetDesiredState__28HenchbotHighStakes_BiteClank(const struct StateContext *self)
{
    return GetDesiredStateDefault__12StateMachine(self->machine);
}
