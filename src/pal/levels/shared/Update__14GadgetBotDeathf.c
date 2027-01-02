/* Update__14GadgetBotDeathf -- 308 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Gets the bot up again once its health is full. Until a bot was repaired the
 * player is reminded every 30 seconds how to do it.
 */

struct State;
struct Moby;

typedef struct StateMachine {
    int field_00;
    struct State *active;           /* 0x04 */
    char pad_08[4];
    void *data;                     /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

typedef struct State {
    int field_00;
    StateMachine *machine;          /* 0x04 */
} State;

typedef struct GadgetBotData {
    char pad_000[0x210];
    float health;                   /* 0x210 */
} GadgetBotData;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[0xC];
    GadgetBotData *data;            /* 0x58 */
} Moby;

extern unsigned char D_L04_00289A08;    /* a bot was repaired */
extern float D_L04_00289A0C;            /* time since the last reminder */
extern int G_levelId;

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                               int loop, int restart, float start);
extern float GadgetBot_GetMaxHp__Fv(void);
extern int GLOBALVARS_CanGoToLevel__FUi(unsigned int level);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

void Update__14GadgetBotDeathf(State *self, float dt)
{
    Moby *moby = self->machine->moby;

    if (MOBY_GetMobyAnim__FPC4Moby(moby) == 1) {
        GadgetBotData *data = moby->data;

        if (data->health >= GadgetBot_GetMaxHp__Fv()) {
            D_L04_00289A08 = 1;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0x1D, 0.125f, 0, 1, 0.0f);
            moby->anim->speed = 1.0f;
        }
    }

    if (!D_L04_00289A08 && G_levelId == 4 && !GLOBALVARS_CanGoToLevel__FUi(5)) {
        D_L04_00289A0C += 1.0f / 25.0f;
        if (D_L04_00289A0C >= 30.0f) {
            HUDHELP_ForgetHelpWasShown__Fi(-0x77);
            HUDHELP_showHelp__FPCciUibT3("ht_tokyobots_repair", -0x77, 0xFFFFFFFF, 1, 0);
            D_L04_00289A0C = 0.0f;
        }
    }
}
