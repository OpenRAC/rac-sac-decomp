/* Begin__15GadgetBotRepair -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a repair: picks the target and resets the state's working data.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct Electric_Data Electric_Data;
typedef struct Moby Moby;

/* Working data of the repair state. */
typedef struct RepairData {
    Moby *target;                   /* 0x00 */
    Electric_Data *arcs[4];         /* 0x04 */
    float time;                     /* 0x14 */
    VEC3 arcStart;                  /* 0x18 */
    float moveSpeed;                /* 0x24 */
    VEC3 lastPos;                   /* 0x28 */
    char pad_34[4];
    unsigned char phase;            /* 0x38 */
} RepairData;

typedef struct GadgetBotContext {
    char pad_00[0xC];
    RepairData *data;               /* 0x0C */
    Moby *moby;                     /* 0x10 */
} GadgetBotContext;

typedef struct GadgetBotRepair {
    int unk_00;                     /* 0x00 */
    GadgetBotContext *context;      /* 0x04 */
} GadgetBotRepair;

struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC3 pos;                       /* 0x30 */
};

extern int G_levelId;
extern unsigned char D_L04_0033B02D;

extern Moby *GadgetBot_GetBestRepairTarget__FP4Moby(Moby *moby);

static __inline__ void Copy(VEC3 *d, const VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void AddScaled(VEC3 *d, const VEC3 *a, const VEC4 *b, float scale)
{
    d->x = a->x + b->x * scale;
    d->y = a->y + b->y * scale;
    d->z = a->z + b->z * scale;
}

void Begin__15GadgetBotRepair(GadgetBotRepair *self)
{
    RepairData *data = self->context->data;
    Moby *moby = self->context->moby;
    unsigned int i;

    data->phase = 0;
    data->target = GadgetBot_GetBestRepairTarget__FP4Moby(moby);
    data->time = 0.0f;
    AddScaled(&data->arcStart, &moby->pos, &moby->forward, 0.55f);
    Copy(&data->lastPos, &moby->pos);
    data->moveSpeed = 0.0f;
    for (i = 0; i < 4; i++)
        data->arcs[i] = 0;
    if (G_levelId == 15)
        D_L04_0033B02D = 0x80;
}
