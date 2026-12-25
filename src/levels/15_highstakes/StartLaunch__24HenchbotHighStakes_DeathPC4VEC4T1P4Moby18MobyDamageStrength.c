/* StartLaunch__24HenchbotHighStakes_DeathPC4VEC4T1P4Moby18MobyDamageStrength -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Launches the dying henchbot with the speed and height listed for the strength of the
 * hit, and blends to another animation.
 */

typedef struct VEC4 VEC4;
typedef struct Moby Moby;

typedef struct Launch {
    char pad_00[4];
} Launch;

typedef struct HenchbotState {
    char pad_00[0x30];
    Launch launch;                  /* 0x30 */
} HenchbotState;

struct Moby {
    char pad_00[0x46];
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    HenchbotState *state;           /* 0x58 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct HenchbotHighStakes_Death {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} HenchbotHighStakes_Death;

/* An animation and its blend time in hundredths. */
typedef struct AnimBlend {
    unsigned char anim;             /* 0x00 */
    unsigned char field_01;         /* 0x01 */
    unsigned char field_02;         /* 0x02 */
    unsigned char blend;            /* 0x03 */
} AnimBlend;

extern const float D_L15_002982C0[];
extern const float D_L15_002982D0[];
extern const AnimBlend D_L15_002982E8;

extern void Launch_Start__FP6LaunchPC7MATRIX4ffPC4VEC4T4P4Moby(Launch *launch, const Moby *matrix,
                                                               float speed, float height,
                                                               const VEC4 *position,
                                                               const VEC4 *direction,
                                                               Moby *source);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a,
                                               int b, float start);

static __inline__ void BlendTo(Moby *moby, AnimBlend animation)
{
    moby->phase = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, animation.anim, animation.blend * 0.01f, 0, 1, 0.0f);
}

void StartLaunch__24HenchbotHighStakes_DeathPC4VEC4T1P4Moby18MobyDamageStrength(
    HenchbotHighStakes_Death *self, const VEC4 *position, const VEC4 *direction, Moby *source,
    int strength)
{
    Moby *moby = self->machine->moby;

    Launch_Start__FP6LaunchPC7MATRIX4ffPC4VEC4T4P4Moby(
        &moby->state->launch, moby, D_L15_002982C0[strength], D_L15_002982D0[strength], position,
        direction, source);
    BlendTo(moby, D_L15_002982E8);
}
