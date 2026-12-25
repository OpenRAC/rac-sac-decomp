/* Begin__20CasinoGuard_GoToPost -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends the guard back to its post and starts the animation of the configuration.
 * The result of setting the navigation target is not used.
 */

typedef struct Navigate Navigate;

typedef struct VEC3 {
    float x;            /* 0x00 */
    float y;            /* 0x04 */
    float z;            /* 0x08 */
} VEC3;

typedef struct GuardData {
    char pad_00[0xC8];
    VEC3 postPos;       /* 0xC8 */
} GuardData;

typedef struct Moby {
    char pad_00[0x54];
    Navigate *nav;      /* 0x54 */
    GuardData *data;    /* 0x58 */
} Moby;

typedef struct GoToPostConfig {
    unsigned int startAnim; /* 0x00 */
} GoToPostConfig;

typedef struct StateMachine {
    char pad_00[0xC];
    unsigned char *phase; /* 0x0C */
    Moby *moby;         /* 0x10 */
} StateMachine;

typedef struct CasinoGuard_GoToPost {
    char pad_00[4];
    StateMachine *machine; /* 0x04 */
    char pad_08[4];
    const GoToPostConfig *config; /* 0x0C */
} CasinoGuard_GoToPost;

extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *nav, const VEC3 *pos, int now);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void Begin__20CasinoGuard_GoToPost(CasinoGuard_GoToPost *self)
{
    Moby *moby = self->machine->moby;
    unsigned char *phase = self->machine->phase;
    GuardData *data = moby->data;

    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(moby->nav, &data->postPos, 1);
    *phase = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->startAnim, 0.125f, 0, 1, 0.0f);
}
