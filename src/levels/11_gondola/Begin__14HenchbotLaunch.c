/* Begin__14HenchbotLaunch -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the jump out of the arena: snaps the first animation, freezes it and
 * resets the launch step.
 */

typedef struct ApeObj {
    char pad_00[0x10];
    float animSpeed;                        /* 0x10 */
} ApeObj;

typedef struct Moby {
    char pad_00[0x48];
    ApeObj *object;                         /* 0x48 */
    char pad_4C[0x18];
    unsigned int flags;                     /* 0x64 */
} Moby;

typedef struct LaunchData {
    int step;                               /* 0x00 */
    void *nextState;                        /* 0x04 */
} LaunchData;

typedef struct StateMachine {
    char pad_00[0xC];
    LaunchData *data;                       /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct HenchbotLaunch {
    char pad_00[4];
    StateMachine *machine;                  /* 0x04 */
} HenchbotLaunch;

extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);

void Begin__14HenchbotLaunch(HenchbotLaunch *self)
{
    Moby *moby = self->machine->moby;
    LaunchData *data = self->machine->data;

    MOBY_SnapMobyAnim__FP4MobyUif(moby, 0, 0.0f);
    moby->object->animSpeed = 0.0f;
    data->nextState = self;
    data->step = 0;
    moby->flags |= 0x1000000;
}
