/* Update__18JackHenchbotLaunchf -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the henchbot launch: once the wind-up is done the launch loop follows,
 * and when the time left in it runs out the closing animation begins.
 */

typedef struct ApeObj {
    char pad_00[0x10];
    float animSpeed;                        /* 0x10 */
} ApeObj;

typedef struct JackData {
    char pad_000[0x120];
    int anim;                               /* 0x120 */
} JackData;

typedef struct Moby {
    char pad_00[0x48];
    ApeObj *object;                         /* 0x48 */
    char pad_4C[0x0C];
    JackData *data;                         /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct LaunchState {
    char pad_00[4];
    StateMachine *machine;                  /* 0x04 */
} LaunchState;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);

static __inline__ void PlayAnim(Moby *moby, int anim)
{
    moby->data->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.15f, 0, 1, 0.0f);
}

void Update__18JackHenchbotLaunchf(LaunchState *self, float dt)
{
    Moby *moby = self->machine->moby;
    JackData *data = moby->data;

    if (data->anim == 0x10 && MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        PlayAnim(moby, 0x11);
        moby->object->animSpeed = 1.0f;
    } else if (data->anim == 0x11) {
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f) {
            PlayAnim(moby, 0x12);
        }
    }
}
