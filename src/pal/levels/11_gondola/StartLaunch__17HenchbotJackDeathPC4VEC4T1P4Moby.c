/* StartLaunch__17HenchbotJackDeathPC4VEC4T1P4Moby -- 176 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Launches the dying henchbot in the given direction, or away from the given
 * point or the attacker, and blends to the first launch animation.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct LaunchAnims {
    unsigned char b0, b1, b2, b3;
} LaunchAnims;

typedef struct Launch Launch;

typedef struct JackData {
    char pad_00[0x68];
    char launch[1];                 /* 0x68 */
} JackData;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[6];
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    JackData *data;                 /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} State;

extern LaunchAnims D_L11_002C5790;
extern void Launch_Start__FP6LaunchPC7MATRIX4ffPC4VEC4T4P4Moby(Launch *launch, const MATRIX4 *matrix, float speed, float lift, const VEC4 *from, const VEC4 *direction, Moby *attacker);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

static __inline__ void PlayLaunchAnim(Moby *moby, unsigned char *phase, LaunchAnims anims)
{
    *phase = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anims.b0, (float)anims.b3 * 0.01f, 0, 1, 0.0f);
}

void StartLaunch__17HenchbotJackDeathPC4VEC4T1P4Moby(State *self, const VEC4 *from, const VEC4 *direction, Moby *attacker)
{
    Moby *moby = self->machine->moby;

    Launch_Start__FP6LaunchPC7MATRIX4ffPC4VEC4T4P4Moby((Launch *)moby->data->launch, &moby->matrix, 14.0f * (1.0f / 50.0f), 12.0f * (1.0f / 50.0f), from, direction, attacker);
    PlayLaunchAnim(moby, &moby->phase, D_L11_002C5790);
}
