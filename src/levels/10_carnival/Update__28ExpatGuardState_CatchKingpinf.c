/* Update__28ExpatGuardState_CatchKingpinf -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the guard towards its place beside the Kingpin. It starts to run when its timer
 * ends, and is on duty with him again once it has arrived.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct GuardData {
    char pad_00[0x20];
    unsigned int anim;              /* 0x20 */
    MATRIX4 *kingpin;               /* 0x24 */
    char pad_28[0x28];
    float offsetX;                  /* 0x50 */
    float offsetZ;                  /* 0x54 */
} GuardData;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    GuardData *data;                /* 0x58 */
} Moby;

typedef struct CatchKingpinData {
    int runTimer;                   /* 0x00 */
    unsigned char running;          /* 0x04 */
} CatchKingpinData;

typedef struct StateMachine {
    char pad_00[0xC];
    CatchKingpinData *data;         /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatGuardState_CatchKingpin {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} ExpatGuardState_CatchKingpin;

extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const MATRIX4 *m, const VEC4 *v);
extern void ExpatGuard_SetNavPoint__FP4MobyP4VEC4(Moby *moby, VEC4 *pos);
extern int rand(void);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                               int restart, int loop, float start);
extern const struct NavigateParams *ExpatShared_GetNavParamsRun__Fv(void);
extern const struct NavigateParams *ExpatShared_GetNavParamsWalk__Fv(void);
extern int ExpatGuard_GoToPoint__FP4MobyPC14NavigateParams(Moby *moby, const struct NavigateParams *params);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *pos, float height, float *floor, int snap);
extern void ExpatGuard_Moved__FP4Moby(Moby *moby);

static __inline__ void Set(VEC4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static __inline__ float Random(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

void Update__28ExpatGuardState_CatchKingpinf(ExpatGuardState_CatchKingpin *self, float dt)
{
    Moby *moby = self->machine->moby;
    CatchKingpinData *state = self->machine->data;
    GuardData *data = moby->data;
    VEC4 place;
    int moving;

    if (state->running == 0 && --state->runTimer == 0) {
        state->running = 1;
        data->anim = 5;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, data->anim, 0.3f, 0, 1,
                                           MOBY_GetMobyAnimDuration__FPC4MobyUi(moby, data->anim) * Random());
    }
    Set(&place, data->offsetX, 0.0f, data->offsetZ, 1.0f);
    VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&place, data->kingpin, &place);
    ExpatGuard_SetNavPoint__FP4MobyP4VEC4(moby, &place);
    moving = ExpatGuard_GoToPoint__FP4MobyPC14NavigateParams(moby, state->running ? ExpatShared_GetNavParamsRun__Fv()
                                                                                 : ExpatShared_GetNavParamsWalk__Fv());
    GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 0.2f, 0, 1);
    ExpatGuard_Moved__FP4Moby(moby);
    if (!moving)
        moby->mode = 0;
}
