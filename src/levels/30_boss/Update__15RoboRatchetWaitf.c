/* Update__15RoboRatchetWaitf -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the frames spent waiting and keeps the enemy circling its target.
 */

struct Moby;

typedef struct WaitData {
    int frame; /* 0x00 */
} WaitData;

typedef struct StateMachine {
    char pad_00[0xC];
    WaitData *data; /* 0x0C */
    struct Moby *moby; /* 0x10 */
} StateMachine;

typedef struct RoboRatchetWait {
    char pad_00[0x4];
    StateMachine *machine; /* 0x04 */
} RoboRatchetWait;

extern void RoboRatchet_UpdateCircleStrafe__FP4Moby(struct Moby *moby);

void Update__15RoboRatchetWaitf(RoboRatchetWait *self, float deltaTime)
{
    StateMachine *machine = self->machine;
    WaitData *data = machine->data;
    struct Moby *moby = machine->moby;

    data->frame++;
    RoboRatchet_UpdateCircleStrafe__FP4Moby(moby);
}
