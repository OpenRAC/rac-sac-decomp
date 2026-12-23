/* Begin__25HenchbotGangMember_JumpIn -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the jump into the scene: no fall speed yet, a random delay and the
 * jump animation.
 */

typedef struct JumpInData {
    float speed;                        /* 0x00 */
    float delay;                        /* 0x04 */
    unsigned char landed;               /* 0x08 */
} JumpInData;

typedef struct Moby Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    JumpInData *data;                   /* 0x0C */
    Moby *moby;                         /* 0x10 */
} StateMachine;

typedef struct JumpIn {
    int unk_00;                         /* 0x00 */
    StateMachine *machine;              /* 0x04 */
} JumpIn;

extern int rand(void);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a3, int a4, float start);

static __inline__ float RandRange(float min, float max)
{
    float range = max - min;

    return (float)rand() * (1.0f / 2147483648.0f) * range + min;
}

void Begin__25HenchbotGangMember_JumpIn(JumpIn *self)
{
    JumpInData *data = self->machine->data;
    Moby *moby = self->machine->moby;

    data->speed = 0.0f;
    data->delay = RandRange(0.3f, 1.0f);
    data->landed = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 6, 0.125f, 0, 1, 0.0f);
}
