/* Begin__15GadgetBotGetHit -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the hit reaction of a gadgebot: plays its animation, restarts the timer
 * and, on level 4, shows a help flag until the matching global flag is set.
 */

typedef struct AnimState {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} AnimState;

typedef struct GadgetBotData {
    char pad_00[0x204];
    int colorIndex;                 /* 0x204 */
} GadgetBotData;

typedef struct Moby {
    char pad_00[0x48];
    AnimState *anim;                /* 0x48 */
    char pad_4C[0xC];
    GadgetBotData *state;           /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct GadgetBotGetHit {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[4];
    float time;                     /* 0x0C */
} GadgetBotGetHit;

/* The number of the current level. */
typedef struct LevelId {
    int value;                      /* 0x00 */
} LevelId;

extern LevelId G_levelId;
extern unsigned char D_L04_0033B02C;
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);

void Begin__15GadgetBotGetHit(GadgetBotGetHit *self)
{
    Moby *moby = self->machine->moby;
    GadgetBotData *data = moby->state;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0x10, 0.125f, 0, 1, 0.0f);
    moby->anim->speed = 1.0f;
    self->time = 0.0f;
    data->colorIndex = 3;
    if (G_levelId.value == 4 && !GLOBAL_GetFlagBit__FUiUc(0x18, 7))
        D_L04_0033B02C = 0x80;
}
