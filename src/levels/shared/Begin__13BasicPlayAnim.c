/* Begin__13BasicPlayAnim -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the animation of the state, at once or with a short blend, sets its
 * speed and restarts the clock of the state.
 */

typedef struct AnimState {
    char pad_00[0x10];
    float speed;            /* 0x10 */
} AnimState;

typedef struct Moby {
    char pad_00[0x48];
    AnimState *anim;        /* 0x48 */
} Moby;

typedef struct PlayAnimData {
    float elapsed;          /* 0x00 */
} PlayAnimData;

typedef struct StateMachine {
    char pad_00[0x0C];
    PlayAnimData *data;     /* 0x0C */
    Moby *moby;             /* 0x10 */
} StateMachine;

typedef struct BasicPlayAnimConfig {
    unsigned int anim;      /* 0x00 */
    float duration;         /* 0x04 */
    float speed;            /* 0x08 */
    float start;            /* 0x0C */
    unsigned char loop;     /* 0x10 */
    unsigned char snap;     /* 0x11 */
} BasicPlayAnimConfig;

typedef struct BasicPlayAnim {
    char pad_00[0x04];
    StateMachine *machine;              /* 0x04 */
    char pad_08[0x04];
    const BasicPlayAnimConfig *config;  /* 0x0C */
} BasicPlayAnim;

extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float start);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void Begin__13BasicPlayAnim(BasicPlayAnim *self)
{
    Moby *moby = self->machine->moby;
    PlayAnimData *data = self->machine->data;

    if (self->config->snap) {
        MOBY_SnapMobyAnim__FP4MobyUif(moby, self->config->anim, self->config->start);
    } else {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->anim, 0.125f, 0, 1, self->config->start);
    }
    moby->anim->speed = self->config->speed;
    data->elapsed = 0.0f;
}
