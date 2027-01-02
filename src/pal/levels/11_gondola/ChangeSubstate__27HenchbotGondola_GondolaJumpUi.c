/* ChangeSubstate__27HenchbotGondola_GondolaJumpUi -- 320 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Changes the substate of the jump from gondola to gondola: starts its animation, and lands
 * the henchbot on the gondola in the last one.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 position;                  /* 0x30 */
} Moby;

typedef struct NavigateParams {
    char pad_00[0x2C];
    float height;                   /* 0x2C */
} NavigateParams;

typedef struct JumpData {
    float timer;                    /* 0x00 */
    Moby *gondola;                  /* 0x04 */
    unsigned int substate;          /* 0x08 */
} JumpData;

typedef struct StateMachine {
    char pad_00[0xC];
    JumpData *data;                 /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct HenchbotGondola_GondolaJump {
    void *vtable;                   /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} HenchbotGondola_GondolaJump;

extern int rand(void);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart,
                                               int loop, float time);
extern void HenchbotGondola_LandOnGondola__FP4MobyT0(Moby *moby, Moby *gondola);
extern const NavigateParams *HenchbotShared_GetChargeRunNavParams__Fv(void);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);

static __inline__ int RandomInt(int range)
{
    return rand() % range;
}

void ChangeSubstate__27HenchbotGondola_GondolaJumpUi(HenchbotGondola_GondolaJump *self, unsigned int substate)
{
    JumpData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    const NavigateParams *params;

    data->substate = substate;
    switch (substate) {
    case 0:
        data->timer = RandomInt(25);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 2, 0.125f, 0, 1, 0.0f);
        break;
    case 1:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 5, 0.1f, 0, 1, 0.0f);
        break;
    case 2:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 6, 0.1f, 0, 1, 0.0f);
        break;
    case 3:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 7, 0.1f, 0, 1, 0.0f);
        HenchbotGondola_LandOnGondola__FP4MobyT0(moby, data->gondola);
        params = HenchbotShared_GetChargeRunNavParams__Fv();
        GU_ClampToFloor__FP4VEC3fPfb(&moby->position, params->height, 0, 1);
        break;
    }
}
