/* ChangeSubstate__22StaticMidge_ReturnHomeUi -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Switches the return-home state to a new step: heads for the home position when
 * the return starts, and starts the move animation at a random time.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct Navigate;

typedef struct StaticMidgeVars {
    char pad_00[0x3E0];
    VEC3 home;                  /* 0x3E0 */
} StaticMidgeVars;

typedef struct Moby {
    char pad_00[0x54];
    struct Navigate *navigate;  /* 0x54 */
    StaticMidgeVars *vars;     /* 0x58 */
} Moby;

typedef struct ReturnHomeData {
    char pad_00[8];
    unsigned int substate;      /* 0x08 */
} ReturnHomeData;

typedef struct StateContext {
    char pad_00[0xC];
    ReturnHomeData *data;       /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateContext;

typedef struct StaticMidge_ReturnHome {
    int unk_00;
    StateContext *context;      /* 0x04 */
} StaticMidge_ReturnHome;

extern int rand(void);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(struct Navigate *navigate, const VEC3 *pos, int now);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);

static __inline__ float RandomUpTo(float max)
{
    return max * ((float)rand() * 4.656612873077393e-10f);
}

void ChangeSubstate__22StaticMidge_ReturnHomeUi(StaticMidge_ReturnHome *self, unsigned int substate)
{
    StateContext *context = self->context;
    Moby *moby = context->moby;
    ReturnHomeData *data = context->data;
    struct Navigate *navigate = moby->navigate;
    StaticMidgeVars *vars = moby->vars;

    switch (substate) {
    case 0:
        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, &vars->home, 1);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 2, 0.125f, 0, 1, RandomUpTo(MOBY_GetMobyAnimDuration__FPC4MobyUi(moby, 2)));
        break;
    case 1:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 2, 0.125f, 0, 1, RandomUpTo(MOBY_GetMobyAnimDuration__FPC4MobyUi(moby, 2)));
        break;
    }
    data->substate = substate;
}
