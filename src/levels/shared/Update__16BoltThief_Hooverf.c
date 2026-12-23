/* Update__16BoltThief_Hooverf -- 480 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the bolt vacuum: draws bolts in while the sucking animation plays, then
 * chains the closing animations and reports when the last one is over.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 right, up, forward, pos; } MATRIX4;

typedef struct HooverParams {
    char pad_00[0x44];
    float minTime;                    /* +0x44 */
    float maxTime;                    /* +0x48 */
    char pad_4C[0x14];
    float magnetRadius;               /* +0x60 */
} HooverParams;

typedef struct BoltThiefContent {
    char pad_00[0xC4];
    int unk_C4;                       /* +0xC4 */
} BoltThiefContent;

typedef struct Moby {
    MATRIX4 matrix;                   /* +0x00 */
    char pad_40[0x14];
    HooverParams *params;             /* +0x54 */
    BoltThiefContent *content;        /* +0x58 */
} Moby;

/* The two suction volumes, each from a start to an end point. */
typedef struct HooverData {
    VEC3 start2;                      /* +0x00 */
    VEC3 start1;                      /* +0x0C */
    VEC3 end2;                        /* +0x18 */
    VEC3 end1;                        /* +0x24 */
    float timer;                      /* +0x30 */
    unsigned char done;               /* +0x34 */
} HooverData;

typedef struct StateMachine {
    char pad_00[0xC];
    HooverData *data;                 /* +0x0C */
    Moby *moby;                       /* +0x10 */
} StateMachine;

typedef struct BoltThief_Hoover {
    int unk_00;
    StateMachine *machine;            /* +0x04 */
} BoltThief_Hoover;

extern int rand(void);
extern unsigned int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float time);
extern int BOLTACTOR_RegisterBoltMagnet__FPC4VEC3fT0PFP4MobyUi_vP4Moby(const VEC3 *start, float radiusSquared, const VEC3 *end, void (*collected)(Moby *moby, unsigned int bolts), Moby *owner);

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * (1.0f / 2147483648.0f));
}

static __inline__ void ResetTimer(HooverData *data, const HooverParams *params)
{
    if (params->maxTime != 0.0f)
        data->timer = RandomRange(params->minTime, params->maxTime);
    else
        data->timer = 1.0f;
}

void Update__16BoltThief_Hooverf(BoltThief_Hoover *self, float dt)
{
    Moby *moby = self->machine->moby;
    HooverData *data = self->machine->data;
    HooverParams *params = moby->params;

    switch (MOBY_GetMobyAnim__FPC4Moby(moby)) {
    case 7:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 4, 0.125f, 0, 1, 0.0f);
        break;
    case 4:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 5, 0.125f, 0, 1, 0.0f);
        break;
    case 5:
        moby->content->unk_C4 = 2;
        BOLTACTOR_RegisterBoltMagnet__FPC4VEC3fT0PFP4MobyUi_vP4Moby(&data->start1, params->magnetRadius * params->magnetRadius, &data->end1, 0, 0);
        BOLTACTOR_RegisterBoltMagnet__FPC4VEC3fT0PFP4MobyUi_vP4Moby(&data->start2, params->magnetRadius * params->magnetRadius, &data->end2, 0, 0);
        data->timer -= dt;
        if (data->timer <= 0.0f) {
            ResetTimer(data, params);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 6, 0.125f, 0, 1, 0.0f);
        }
        break;
    case 6:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            data->done = 1;
        break;
    }
}
