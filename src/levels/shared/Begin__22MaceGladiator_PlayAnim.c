/* Begin__22MaceGladiator_PlayAnim -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the gladiator in its idle animation and picks a random delay of up to
 * three quarters of a second before the real animation starts.
 */

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;    /* 0x46 */
    char pad_47[0x29];
    float delay;            /* 0x70 */
} Moby;

typedef struct ArenaBlackboard {
    char pad_00[0x14];
    unsigned char unk_14;   /* 0x14 */
} ArenaBlackboard;

typedef struct ArenaStateMachine {
    char pad_00[0xC];
    ArenaBlackboard *blackboard;    /* 0x0C */
    Moby *moby;                     /* 0x10 */
} ArenaStateMachine;

typedef struct ArenaPlayAnim {
    int unk_00;                 /* 0x00 */
    ArenaStateMachine *machine; /* 0x04 */
} ArenaPlayAnim;

typedef struct AnimData {
    char data[0x10];
} AnimData;

extern const AnimData D_L03_002D4FD8;

extern int rand(void);
extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ArenaPlayAnim *self, const AnimData *anim, int restart, int loop, float time);

static __inline__ float RandomFloat(float max)
{
    return (float)rand() * (1.0f / 2147483648.0f) * max;
}

void Begin__22MaceGladiator_PlayAnim(ArenaPlayAnim *self)
{
    Moby *moby = self->machine->moby;
    ArenaBlackboard *blackboard = self->machine->blackboard;

    moby->delay = RandomFloat(0.75f);
    moby->phase = 7;
    blackboard->unk_14 = 0;
    BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, &D_L03_002D4FD8, 0, 1, 0.0f);
}
