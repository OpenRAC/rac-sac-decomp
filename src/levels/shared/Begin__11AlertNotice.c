/* Begin__11AlertNotice -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the notice animation at a random speed within its configured range.
 */

typedef struct AnimState {
    char pad_00[0x10];
    float speed; /* 0x10 */
} AnimState;

typedef struct Moby {
    char pad_00[0x48];
    AnimState *anim; /* 0x48 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} StateMachine;

typedef struct AlertNoticeConfig {
    unsigned int anim; /* 0x00 */
    float minSpeed;    /* 0x04 */
    float maxSpeed;    /* 0x08 */
} AlertNoticeConfig;

typedef struct AlertNotice {
    char pad_00[4];
    StateMachine *machine;     /* 0x04 */
    char pad_08[8];
    AlertNoticeConfig *config; /* 0x10 */
    int status;                /* 0x14 */
} AlertNotice;

extern int rand(void);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);

static __inline__ float RandRange(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * (1.0f / 2147483648.0f));
}

void Begin__11AlertNotice(AlertNotice *self)
{
    Moby *moby = self->machine->moby;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->anim, 0.125f, 0, 1, 0.0f);
    moby->anim->speed = RandRange(self->config->minSpeed, self->config->maxSpeed);
    self->status = 2;
}
