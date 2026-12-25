/* Begin__10IdleSearch -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the search animation and prepares the search cone: the start
 * direction scaled by the search distance, the cosine and sine of the turn
 * angle, and a cleared step counter.
 */

struct Moby;

typedef struct IdleSearchConfig {
    unsigned int anim;                      /* 0x00 */
    int unk_04;
    float angle;                            /* 0x08 */
} IdleSearchConfig;

typedef struct IdleSearchData {
    float dirCos;                           /* 0x00 */
    float dirSin;                           /* 0x04 */
    float turnCos;                          /* 0x08 */
    float turnSin;                          /* 0x0C */
    int step;                               /* 0x10 */
} IdleSearchData;

typedef struct StateContext {
    char pad_00[0xC];
    IdleSearchData *data;                   /* 0x0C */
    struct Moby *moby;                      /* 0x10 */
} StateContext;

typedef struct IdleSearch {
    int unk_00;
    StateContext *context;                  /* 0x04 */
    int unk_08;
    const IdleSearchConfig *config;         /* 0x0C */
    float distance;                         /* 0x10 */
} IdleSearch;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(struct Moby *m, unsigned int anim, float blend, int a, int b, float start);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ float SinFromCos(float angle, float c)
{
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    return s;
}

void Begin__10IdleSearch(IdleSearch *self)
{
    IdleSearchData *data;
    float distance;
    float angle;
    float dirSin, dirCos;
    float turnSin, turnCos;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->context->moby, self->config->anim, 0.125f, 0, 1, 0.0f);
    angle = self->config->angle;
    distance = self->distance;
    data = self->context->data;
    dirCos = cosf(0.0f);
    dirSin = SinFromCos(0.0f, dirCos);
    turnCos = cosf(angle);
    turnSin = SinFromCos(angle, turnCos);
    data->dirCos = dirCos * distance;
    data->dirSin = dirSin * distance;
    data->turnSin = turnSin;
    data->turnCos = turnCos;
    data->step = 0;
}
