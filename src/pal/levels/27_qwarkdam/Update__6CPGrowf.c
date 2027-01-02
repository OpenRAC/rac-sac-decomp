/* Update__6CPGrowf -- 664 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Walks the pirate to the leak, then lets it grow to twice its size while its
 * tint changes. Once grown, the pirate changes to type 3, its matrix goes back to
 * its original scale and the leak is released.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Navigate Navigate;

typedef struct PirateContent {
    char pad_00[0x114];
    float scale;                    /* 0x114 */
} PirateContent;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    Navigate *params;               /* 0x54 */
    PirateContent *state;           /* 0x58 */
    char pad_5C[0xC];
    unsigned int tint;              /* 0x68 */
} Moby;

/* What the behaviour remembers while it is active. */
typedef struct GrowData {
    float time;                     /* 0x00 */
    unsigned char phase;            /* 0x04 */
} GrowData;

typedef struct StateMachine {
    char pad_00[0xC];
    GrowData *transient;            /* 0x0C */
    Moby *owner;                    /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    const void *vtable;             /* 0x08 */
    Moby *leak;                     /* 0x0C */
} State;

extern float G_yClampDist;
extern const char D_L27_002425B8[];
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *navigate, Moby *moby,
    const void *params, unsigned int flags, float yClamp);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id,
    const void *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b,
    float start);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern void CactusPirate_ChangeType__FP4MobyUi(Moby *moby, unsigned int type);
extern void DamLeak_ReleaseGrowTarget__FP4Mobyb(Moby *leak, unsigned char grown);

static __inline__ void ScaleVector(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void ScaleMatrix(MATRIX4 *m, float scale)
{
    ScaleVector(&m->row[0], scale);
    ScaleVector(&m->row[1], scale);
    ScaleVector(&m->row[2], scale);
}

void Update__6CPGrowf(State *self, float dt)
{
    GrowData *data = self->machine->transient;
    Moby *moby = self->machine->owner;
    Navigate *navigate = moby->params;
    PirateContent *content = moby->state;

    if (data->phase == 0) {
        int moving = Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(navigate, moby,
            D_L27_002425B8, 4, G_yClampDist);

        MOBY_Moved__FP4Moby(moby);
        if (moving == 0) {
            SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x839D4893, &moby->matrix.row[3],
                1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
            data->time = 0.0f;
            data->phase = 1;
        }
    } else if (data->phase == 1) {
        float scale;

        data->time += 1.0f / 50.0f;
        if (data->time > 1.0f)
            data->time = 1.0f;
        moby->tint = MU_LerpColor__FUiUif(0xFFFFFFFF, 0xFFFF8888, data->time);
        scale = data->time + 1.0f;
        ScaleMatrix(&moby->matrix, scale / content->scale);
        content->scale = scale;
        if (data->time >= 1.0f) {
            CactusPirate_ChangeType__FP4MobyUi(moby, 3);
            ScaleMatrix(&moby->matrix, 1.0f / content->scale);
            DamLeak_ReleaseGrowTarget__FP4Mobyb(self->leak, 1);
            self->leak = 0;
        }
    }
}
