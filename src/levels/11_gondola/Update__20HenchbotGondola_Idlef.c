/* Update__20HenchbotGondola_Idlef -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the idle henchbot in motion with one of two idle animations picked at random,
 * then keeps it inside the bounds of its gondola.
 * The result of the bounds test is not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct HenchbotState {
    char pad_00[0x94];
    Moby *gondola;                  /* 0x94 */
} HenchbotState;

struct Moby {
    char pad_00[0x30];
    VEC3 position;                  /* 0x30 */
    char pad_3C[0x1C];
    HenchbotState *state;           /* 0x58 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct HenchbotGondola_Idle {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} HenchbotGondola_Idle;

extern int rand(void);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a,
                                               int b, float start);
extern int Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(Moby *gondola, VEC3 *position,
                                                             int clamp);

static __inline__ int RandomBelow(int count)
{
    return rand() % count;
}

void Update__20HenchbotGondola_Idlef(HenchbotGondola_Idle *self, float dt)
{
    Moby *moby = self->machine->moby;
    HenchbotState *state = moby->state;

    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, RandomBelow(2) ? 2 : 3, 0.125f, 0, 1, 0.0f);
    Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(state->gondola, &moby->position, 1);
}
