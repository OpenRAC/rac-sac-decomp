/* SensorDog_Update__FP4Mobyf -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks the object attached to the sensor dog, if any, and runs the dog's state machine.
 */

typedef struct StateMachine {
    char pad_00[4];
} StateMachine;

typedef struct SensorDog {
    char pad_00[0x84];
    StateMachine machine;           /* 0x84 */
} SensorDog;

typedef struct Animation {
    char pad_00[0xC5];
    unsigned char unk_C5;           /* 0xC5 */
} Animation;

typedef struct AnimationSlot {
    Animation *current;             /* 0x00 */
} AnimationSlot;

typedef struct Moby {
    char pad_00[0x48];
    AnimationSlot *animation;       /* 0x48 */
    char pad_4C[0xC];
    SensorDog *state;               /* 0x58 */
} Moby;

extern void Update__12StateMachinef(StateMachine *self, float deltaTime);

void SensorDog_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    if (self->animation != 0 && self->animation->current != 0)
        self->animation->current->unk_C5 = 1;
    Update__12StateMachinef(&self->state->machine, deltaTime);
}
