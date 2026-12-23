/* StartLaunch__22HenchbotCarnival_DeathPC4VEC4T1P4Moby14MobyDamageType18MobyDamageStrength -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Throws the henchbot away from the hit with a force that depends on the
 * strength of the damage and starts the launch animation.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct LaunchAnims {
    unsigned char anim;  /* 0x00 */
    unsigned char unk_01;
    unsigned char unk_02;
    unsigned char blend; /* 0x03, hundredths of a second */
} LaunchAnims;

typedef struct Launch {
    char pad_00[0x34];
} Launch;

typedef struct BotState {
    char pad_00[0x20];
    Launch launch; /* 0x20 */
} BotState;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase; /* 0x46 */
    char pad_47[0x11];
    BotState *state;     /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine; /* 0x04 */
} State;

extern float D_L10_002AE568[];
extern float D_L10_002AE578[];
extern LaunchAnims D_L10_002AE588;

extern void Launch_Start__FP6LaunchPC7MATRIX4ffPC4VEC4T4P4Moby(Launch *launch, const Moby *matrix, float speed, float height, const VEC4 *pos, const VEC4 *dir, Moby *attacker);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);

void StartLaunch__22HenchbotCarnival_DeathPC4VEC4T1P4Moby14MobyDamageType18MobyDamageStrength(State *self, const VEC4 *pos, const VEC4 *dir, Moby *attacker, int type, int strength)
{
    Moby *moby = self->machine->moby;
    BotState *state = moby->state;
    LaunchAnims anims;

    Launch_Start__FP6LaunchPC7MATRIX4ffPC4VEC4T4P4Moby(&state->launch, moby, D_L10_002AE568[strength], D_L10_002AE578[strength], pos, dir, attacker);
    anims = D_L10_002AE588;
    moby->phase = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anims.anim, anims.blend * 0.01f, 0, 1, 0.0f);
}
