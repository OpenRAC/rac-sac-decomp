/* Begin__10QwarkDeath -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the death of Qwark: puts the weapon state machine in its first state,
 * plays the death animation and shows one of two help lines at random.
 * The results of HUDHELP_ForgetHelpWasShown and HUDHELP_showHelp are dropped.
 */

struct StateMachine;
struct State;

typedef struct Moby Moby;

typedef struct QWARK {
    char pad_000[0x260];
    Moby *moby;                             /* 0x260 */
    char pad_264[0x960];
    char weaponState[0x7C];                 /* 0xBC4 */
    char weaponMachine[0x14];               /* 0xC40 */
} QWARK;


typedef struct QwarkStates {
    char pad_00[0x10];
    struct QWARK *player;                   /* 0x10 */
} QwarkStates;

typedef struct QwarkDeath {
    int unk_00;
    QwarkStates *states;                    /* 0x04 */
} QwarkDeath;

extern void SetActiveState__12StateMachineP5State(struct StateMachine *machine, struct State *state);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float time);
extern int rand(void);
extern int HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int duration, int a, int b);

/* Shows a help line even if it was shown before. */
#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_ForgetHelpWasShown__Fi(id); \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); \
    } while (0)

void Begin__10QwarkDeath(QwarkDeath *self)
{
    QWARK *player = self->states->player;
    int choices = 2;
    int choice;

    SetActiveState__12StateMachineP5State((struct StateMachine *)player->weaponMachine, (struct State *)player->weaponState);
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 10, 0.15f, 0, 1, 0.0f);
    choice = rand() % choices;
    if (choice == 0) {
        SHOW_HELP("qw_space_death2", -0x10A);
    } else if (choice == 1) {
        SHOW_HELP("qw_space_death3", -0x10B);
    }
}
