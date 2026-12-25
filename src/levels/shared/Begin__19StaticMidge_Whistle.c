/* Begin__19StaticMidge_Whistle -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the whistling animation, calls a random number of midges from the spawn
 * controller and makes the noise heard. The audio event that is returned is not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct AudioEventConfig {
    float unk_00;                   /* 0x00 */
    float unk_04;                   /* 0x04 */
    float unk_08;                   /* 0x08 */
    float unk_0C;                   /* 0x0C */
    unsigned int unk_10;            /* 0x10 */
    unsigned char unk_14;           /* 0x14 */
} AudioEventConfig;

typedef struct MidgeParams {
    char pad_00[0x44];
    int minCalled;                  /* 0x44 */
    int maxCalled;                  /* 0x48 */
    char pad_4C[0x18];
    struct Moby *spawnController;   /* 0x64 */
} MidgeParams;

typedef struct Sub {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} Sub;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0xC];
    Sub *sub;                       /* 0x48 */
    char pad_4C[8];
    MidgeParams *params;            /* 0x54 */
} Moby;

typedef struct StateContext {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateContext;

typedef struct StaticMidge_Whistle {
    char pad_00[4];
    StateContext *context;          /* 0x04 */
    char pad_08[8];
    unsigned char whistled;         /* 0x10 */
} StaticMidge_Whistle;

extern const AudioEventConfig D_L19_002BC6D0;

extern int rand(void);
extern void Begin__19ReallyBasicPlayAnim(StaticMidge_Whistle *self);
extern void MidgeSpawnController_QueueEnemies__FP4MobyT0Ui(Moby *controller, Moby *caller, unsigned int count);
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC3 *pos, unsigned int type, int flag);

static __inline__ void CreateAudioEvent(const AudioEventConfig *config, const VEC3 *pos)
{
    AudioEvent_Create__FffffPC4VEC3Uib(config->unk_00, config->unk_04, config->unk_08, config->unk_0C, pos, config->unk_10, config->unk_14);
}

static __inline__ int RandomBelow(int n)
{
    return n != 0 ? rand() % n : 0;
}

/* A random number from low up to, not including, end. */
static __inline__ int RandomRange(int low, int end)
{
    return low + RandomBelow(end - low);
}

void Begin__19StaticMidge_Whistle(StaticMidge_Whistle *self)
{
    Moby *moby;
    MidgeParams *params;

    Begin__19ReallyBasicPlayAnim(self);
    moby = self->context->moby;
    params = moby->params;
    self->whistled = 1;
    MidgeSpawnController_QueueEnemies__FP4MobyT0Ui(params->spawnController, moby, RandomRange(params->minCalled, params->maxCalled + 1));
    CreateAudioEvent(&D_L19_002BC6D0, &moby->pos);
    self->context->moby->sub->speed = 1.5f;
}
