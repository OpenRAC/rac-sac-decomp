struct StateMachine;

struct Moby {
    unsigned char reserved[0x58];
    unsigned char *runtime_data;
};

extern void ModifyJointsCallback__12StateMachineP4Moby(struct StateMachine *receiver, struct Moby *moby);

void RobotNinja_ModifyJointsCallback__FP4Moby(struct Moby *moby)
{
    struct StateMachine *receiver = (struct StateMachine *)(moby->runtime_data + 0x20);
    ModifyJointsCallback__12StateMachineP4Moby(receiver, moby);
}
