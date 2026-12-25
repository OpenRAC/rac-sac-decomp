/* Begin__6CPGrow -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts to grow on a leak: when the pirate stands close to the leak it plays the
 * sound and the grow animation, otherwise it walks to the leak first.
 * Its tint starts as opaque white.
 * The sound call and the navigation call return values that are not used.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Navigate Navigate;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x18];
    void *params;               /* 0x54 */
    char pad_58[0xC];
    unsigned int flags;         /* 0x64 */
    unsigned int tint;          /* 0x68 */
} Moby;

typedef struct LeakParams {
    Moby *target;               /* 0x00 */
} LeakParams;

typedef struct GrowData {
    float time;                 /* 0x00 */
    unsigned char growing;      /* 0x04 */
} GrowData;

typedef struct StateMachine {
    struct State *first;        /* 0x00 */
    struct State *current;      /* 0x04 */
    struct State *previous;     /* 0x08 */
    GrowData *data;             /* 0x0C */
    struct Moby *moby;          /* 0x10 */
} StateMachine;

typedef struct CPGrow {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
    int unk_08;
    Moby *leak;                 /* 0x0C */
} CPGrow;

extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos, float volume, float pitch, int flag, float f2, float f3, float f4);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);

static __inline__ float DistSqXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

void Begin__6CPGrow(CPGrow *self)
{
    LeakParams *leakParams = self->leak->params;
    Moby *target = leakParams->target;
    Moby *moby = self->machine->moby;
    Navigate *navigate = moby->params;
    GrowData *data = self->machine->data;

    if (DistSqXZ(&target->pos, &moby->pos) <= 6.25f) {
        SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x839D4893, &moby->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
        data->time = 0.0f;
        data->growing = 1;
    } else {
        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, &target->pos, 1);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 6, 0.125f, 0, 1, 0.0f);
        data->growing = 0;
    }
    moby->flags |= 0x40;
    moby->tint = 0xFFFFFFFF;
}
