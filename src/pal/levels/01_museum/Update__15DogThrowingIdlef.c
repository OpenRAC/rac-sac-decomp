/* Update__15DogThrowingIdlef -- 1992 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the idle state of the night watchman that throws dogs. While nothing is seen it searches
 * with the spotlight; when the player is found it sounds the alarm, follows him with the spotlight
 * and releases the dogs one after the other. Meanwhile it shoots in series of four: aims one shot at
 * the place where the player will be and three around him, shows a reticle at each place until the
 * shot lands, and rests for as long as the series took.
 *
 * As in the retail code, the vector to the player is stored and never read back, and x and y of the
 * place copied into the direction of a shot are overwritten by the difference before anything reads
 * them.
 */

extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct SOUND_ASSET_HANDLE SOUND_ASSET_HANDLE;
typedef struct LASERBOLT_Troupe LASERBOLT_Troupe;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x2C0];
    char predictor[0x7B4];          /* 0x2FC */
    const struct PredictorConstraints *constraints; /* 0xAB0 */
} PLAYER;

typedef struct {
    PLAYER *player;
} ActivePlayer;

typedef struct WatchmanState {
    char pad_00[8];
    VEC3 pos;                       /* 0x08 */
    char pad_14[0x28];
    unsigned int spotlightColor;    /* 0x3C */
    char pad_40[0x90];
    char reticle[1];                /* 0xD0 */
} WatchmanState;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    WatchmanState *state;           /* 0x58 */
    char pad_5C[0x10];
    unsigned int color;             /* 0x6C */
} Moby;

typedef struct DogThrowingIdleData {
    int alert;                      /* 0x00 */
    int attack;                     /* 0x04 */
    int throwDelay;                 /* 0x08 */
    int dogsLeft;                   /* 0x0C */
    int seriesLeft;                 /* 0x10 */
    int rest;                       /* 0x14 */
    VEC3 target[4];                 /* 0x18 */
    int landing[4];                 /* 0x48 */
    int delay[4];                   /* 0x58 */
    VEC3 muzzle;                    /* 0x68 */
} DogThrowingIdleData;

typedef struct StateMachine {
    char pad_00[0xC];
    DogThrowingIdleData *data;      /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct NightWatchmanSearchParams {
    float angle0;                   /* 0x00 */
    float angle1;                   /* 0x04 */
    float step;                     /* 0x08 */
} NightWatchmanSearchParams;

typedef struct SpotlightParams {
    float value[3];                 /* 0x00 */
    unsigned int color;             /* 0x0C */
    float value_10[4];              /* 0x10 */
} SpotlightParams;

typedef struct DogThrowingIdle {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    int unk_08;
    unsigned int spawner;           /* 0x0C */
    NightWatchmanSearchParams search; /* 0x10 */
    SpotlightParams spotlight;      /* 0x1C */
    Moby *door;                     /* 0x3C */
} DogThrowingIdle;

typedef struct LASERBOLT_Config {
    float speed;                    /* 0x00 */
} LASERBOLT_Config;

typedef struct AudioEventParams {
    float loudness;                 /* 0x00 */
    float nearDist;                 /* 0x04 */
    float farDist;                  /* 0x08 */
    float duration;                 /* 0x0C */
    unsigned int flags;             /* 0x10 */
    unsigned char timed;            /* 0x14 */
} AudioEventParams;

extern ActivePlayer g_pActivePlayer;
extern const VEC3 G_UpVector;
extern const SOUND_ASSET_HANDLE g_nwsAlarmSoundAsset;
extern LASERBOLT_Config D_L01_003B09D8;
extern const SOUND_ASSET_HANDLE D_L01_003B09D0;
extern LASERBOLT_Troupe D_L01_003B25E8;
extern AudioEventParams D_L01_002AD770;
extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern unsigned int fptoui(float x);

extern int NightWatchmanShared_Search__FP4MobyPC15SpotlightParamsPC25NightWatchmanSearchParams(
    Moby *moby, const SpotlightParams *params, const NightWatchmanSearchParams *search);

extern int NightWatchmanShared_FacePlayer__FP4MobyPC15SpotlightParams(Moby *moby, const SpotlightParams *params);
extern void NightWatchmanShared_TurnOffSpotlight__FP4Moby(Moby *moby);

extern unsigned int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SOUND_ASSET_HANDLE *asset, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);

extern void CLANKSTEALTH_BreakStealth__Fv(void);
extern Moby *Spawner_Spawn__FUi(unsigned int id);
extern void Level01UberDoorUnlockLogic_AddMobyThatMustDie__FP4MobyT0(Moby *self, Moby *target);

extern void Predictor_Predict__FPC9PredictorP4VEC2UiPC20PredictorConstraints(
    const void *self, VEC2 *out, unsigned int ticks, const struct PredictorConstraints *constraints);

extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *pos, float range, float *height, int flag);
extern void Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(void *self, const VEC3 *pos, const VEC3 *normal, float offset, unsigned int color);
extern void LASERBOLT_Emit__FP16LASERBOLT_TroupePC4VEC3T1Ui(LASERBOLT_Troupe *troupe, const VEC3 *pos, const VEC3 *dir, unsigned int flags);
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float loudness, float nearDist, float farDist, float duration, const VEC3 *pos, unsigned int flags, int timed);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *asset, float volume, float pitch, int a, float b, unsigned char number, int flag);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *add, float scale)
{
    v->x += add->x * scale;
    v->y += add->y * scale;
    v->z += add->z * scale;
}

static __inline__ float Length(const VEC3 *v)
{
    return Sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void NormalizeOr(VEC3 *v, const VEC3 *fallback)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367432e-07f) {
        Copy(v, fallback);
    } else {
        inv = 1.0f / Sqrt(len2);
        v->x = inv * v->x;
        v->y = inv * v->y;
        v->z = inv * v->z;
    }
}

static __inline__ const int *Max(const int *a, const int *b)
{
    return *a < *b ? b : a;
}

/* A random whole number below a limit. */
static __inline__ int RandomInt(int limit)
{
    return rand() % limit;
}

/* A random number from zero to one. */
static __inline__ float Random(void)
{
    return rand() * 4.6566129e-10f;
}

/* Aims four shots at the place where the player will be when they land, all but the first one
 * up to two units beside it. */
static __inline__ void AimShots(DogThrowingIdleData *data, const WatchmanState *state)
{
    VEC3 toPlayer;
    VEC2 spot;
    VEC3 offset;
    float distance;

    Sub(&toPlayer, &g_pActivePlayer.player->pos, &state->pos);
    distance = Length(&toPlayer);
    if (distance > 15.0f) {
        data->attack = 6;
    } else {
        int longest = 0;
        int firstDelay = RandomInt(60);
        float firstTime = firstDelay;
        unsigned int firstTicks;
        int i;

        firstTime += distance / D_L01_003B09D8.speed;
        firstTicks = fptoui(firstTime);
        Predictor_Predict__FPC9PredictorP4VEC2UiPC20PredictorConstraints(g_pActivePlayer.player->predictor, &spot, firstTicks, g_pActivePlayer.player->constraints);
        data->target[0].x = spot.x;
        data->target[0].y = g_pActivePlayer.player->pos.y;
        data->target[0].z = spot.y;
        GU_ClampToFloor__FP4VEC3fPfb(&data->target[0], 2.0f, 0, 1);
        data->landing[0] = firstTime;
        data->delay[0] = firstDelay;
        longest = *Max(&data->landing[0], &longest);
        for (i = 1; i < 4; i++) {
            int delay = RandomInt(60);
            float time = delay;
            unsigned int ticks;
            float angle;

            time += distance / D_L01_003B09D8.speed;
            ticks = fptoui(time);
            Predictor_Predict__FPC9PredictorP4VEC2UiPC20PredictorConstraints(g_pActivePlayer.player->predictor, &spot, ticks, g_pActivePlayer.player->constraints);
            data->target[i].x = spot.x;
            data->target[i].y = g_pActivePlayer.player->pos.y;
            data->target[i].z = spot.y;
            angle = Random() * 2.0f * 3.14159265f;
            offset.x = cosf(angle);
            offset.z = sinf(angle);
            offset.y = 0.0f;
            AddScaled(&data->target[i], &offset, Random() * 2.0f);
            GU_ClampToFloor__FP4VEC3fPfb(&data->target[i], 2.0f, 0, 1);
            data->landing[i] = time;
            data->delay[i] = delay;
            longest = *Max(&data->landing[i], &longest);
        }
        data->rest = longest;
        data->attack = 5;
    }
}

void Update__15DogThrowingIdlef(DogThrowingIdle *self, float dt)
{
    DogThrowingIdleData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    WatchmanState *state = moby->state;

    switch (data->alert) {
    case 0:
        if (NightWatchmanShared_Search__FP4MobyPC15SpotlightParamsPC25NightWatchmanSearchParams(moby, &self->spotlight, &self->search)) {
            SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&g_nwsAlarmSoundAsset, &moby->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            data->alert = 1;
            self->spotlight.color = state->spotlightColor;
        }
        break;
    case 1:
        self->spotlight.color = state->spotlightColor;
        if (NightWatchmanShared_FacePlayer__FP4MobyPC15SpotlightParams(moby, &self->spotlight)) {
            unsigned int i;

            data->alert = 2;
            data->throwDelay = 0;
            data->dogsLeft = 3;
            data->attack = 3;
            data->seriesLeft = 12;
            CLANKSTEALTH_BreakStealth__Fv();
            for (i = 0; i < 4; i++)
                data->landing[i] = 0;
        }
        break;
    case 2:
        NightWatchmanShared_FacePlayer__FP4MobyPC15SpotlightParams(moby, &self->spotlight);
        self->spotlight.color = state->spotlightColor;
        if (self->spawner != 0xFFFFFFFF) {
            if (data->throwDelay == 0) {
                Moby *dog = Spawner_Spawn__FUi(self->spawner);

                if (dog != 0) {
                    if (self->door != 0)
                        Level01UberDoorUnlockLogic_AddMobyThatMustDie__FP4MobyT0(self->door, dog);
                    data->dogsLeft--;
                }
                data->throwDelay = 12;
            }
            data->throwDelay--;
        }
        if (data->dogsLeft <= 0) {
            NightWatchmanShared_TurnOffSpotlight__FP4Moby(moby);
            moby->color = 0xFF191919;
            data->alert = 6;
        }
        break;
    }

    switch (data->attack) {
    case 3:
        AimShots(data, state);
        break;
    case 4:
        data->rest--;
        if (data->rest == 0) {
            data->seriesLeft--;
            if (data->seriesLeft >= 0)
                data->attack = 3;
            else
                data->attack = 6;
        }
        break;
    case 5: {
        int landed = 0;
        int i, j;
        Moby *shooter;

        for (i = 0; i < 4; i++) {
            if (--data->landing[i] != 0)
                Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(state->reticle, &data->target[i], &G_UpVector, 0.05f, 0);
            if (data->landing[i] < 0)
                landed++;
        }
        shooter = self->machine->moby;
        for (j = 0; j < 4; j++) {
            if (--data->delay[j] == 0) {
                VEC3 pos;
                VEC3 dir;

                Copy(&pos, &data->muzzle);
                Copy(&dir, &data->target[j]);
                Sub(&dir, &dir, &pos);
                NormalizeOr(&dir, &shooter->forward);
                LASERBOLT_Emit__FP16LASERBOLT_TroupePC4VEC3T1Ui(&D_L01_003B25E8, &pos, &dir, 0);
                AudioEvent_Create__FffffPC4VEC3Uib(D_L01_002AD770.loudness, D_L01_002AD770.nearDist, D_L01_002AD770.farDist,
                    D_L01_002AD770.duration, &pos, D_L01_002AD770.flags, D_L01_002AD770.timed);
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(shooter, &D_L01_003B09D0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            }
        }
        if (landed == 4)
            data->attack = 4;
        break;
    }
    }
}
