/* FireProjectile__17NightWatchmanFire -- 428 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires a laser bolt at the place the player is predicted to be when it
 * arrives, and creates the audio event of the shot.
 * The result of the audio event call is not used.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct VEC2 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
} VEC2;

typedef struct Predictor {
    VEC2 position;                          /* 0x00 */
} Predictor;

typedef struct PLAYER {
    char pad_000[0x240];
    float height;                           /* 0x240 */
    char pad_244[0xB8];
    Predictor predictor;                    /* 0x2FC */
    char pad_304[0x7AC];
    const struct PredictorConstraints *constraints; /* 0xAB0 */
} PLAYER;

typedef struct {
    PLAYER *player;
} ActivePlayer;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                           /* 0x20 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct NightWatchmanFire {
    char pad_00[4];
    StateMachine *machine;                  /* 0x04 */
} NightWatchmanFire;

typedef struct LASERBOLT_Config {
    float speed;                            /* 0x00 */
} LASERBOLT_Config;

typedef struct AudioEventParams {
    float loudness;                         /* 0x00 */
    float nearDist;                         /* 0x04 */
    float farDist;                          /* 0x08 */
    float duration;                         /* 0x0C */
    unsigned int flags;                     /* 0x10 */
    unsigned char timed;                    /* 0x14 */
} AudioEventParams;

extern ActivePlayer g_pActivePlayer;
extern LASERBOLT_Config D_L01_003B08F8;
extern char D_L01_003B25A0[];
extern AudioEventParams D_L01_002AD6E0;

extern float sqrtf(float x);
extern unsigned int fptoui(float x);
extern void GetFirePos__17FireProjectileLOSP4VEC3(NightWatchmanFire *self, VEC3 *pos);
extern float ENEMYTARGET_GetTargetDist__FUiPC4VEC3(unsigned int index, const VEC3 *point);
extern void Predictor_Predict__FPC9PredictorP4VEC2UiPC20PredictorConstraints(const Predictor *self, VEC2 *out, unsigned int ticks, const struct PredictorConstraints *constraints);
extern void LASERBOLT_Emit__FP16LASERBOLT_TroupePC4VEC3T1Ui(void *troupe, const VEC3 *pos, const VEC3 *dir, unsigned int flags);
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float loudness, float nearDist, float farDist, float duration, const VEC3 *pos, unsigned int flags, int timed);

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

static __inline__ void NormalizeOr(VEC3 *v, const VEC3 *fallback)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367432e-07f) {
        Copy(v, fallback);
    } else {
        inv = 1.0f / sqrtf(len2);
        v->x = inv * v->x;
        v->y = inv * v->y;
        v->z = inv * v->z;
    }
}

void FireProjectile__17NightWatchmanFire(NightWatchmanFire *self)
{
    VEC3 pos;
    VEC3 dir;
    VEC2 spot;
    Moby *moby = self->machine->moby;
    float dist;
    unsigned int ticks;

    GetFirePos__17FireProjectileLOSP4VEC3(self, &pos);
    dist = ENEMYTARGET_GetTargetDist__FUiPC4VEC3(0, &pos);
    ticks = fptoui(dist / D_L01_003B08F8.speed);
    Predictor_Predict__FPC9PredictorP4VEC2UiPC20PredictorConstraints(&g_pActivePlayer.player->predictor, &spot,
        ticks, g_pActivePlayer.player->constraints);
    dir.x = spot.x;
    dir.z = spot.y;
    dir.y = g_pActivePlayer.player->height + 0.6f;
    Sub(&dir, &dir, &pos);
    NormalizeOr(&dir, &moby->forward);
    LASERBOLT_Emit__FP16LASERBOLT_TroupePC4VEC3T1Ui(D_L01_003B25A0, &pos, &dir, 0);
    AudioEvent_Create__FffffPC4VEC3Uib(D_L01_002AD6E0.loudness, D_L01_002AD6E0.nearDist, D_L01_002AD6E0.farDist,
        D_L01_002AD6E0.duration, &pos, D_L01_002AD6E0.flags, D_L01_002AD6E0.timed);
}
