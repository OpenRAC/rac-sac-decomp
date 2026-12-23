/* Start__10JumpToSuit -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the next suit and records where the boss jumps from and which way he
 * faces.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct Moby Moby;

typedef struct FightParams {
    char pad_00[0x38];
    Moby *controller;           /* 0x38 */
} FightParams;

struct Moby {
    char pad_00[0x20];
    VEC3 forward;               /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x18];
    FightParams *params;        /* 0x54 */
};

typedef struct JumpData {
    Moby *suit;                 /* 0x00 */
    VEC3 startPos;              /* 0x04 */
    VEC3 startForward;          /* 0x10 */
    float progress;             /* 0x1C */
} JumpData;

typedef struct StateContext {
    char pad_00[0xC];
    JumpData *data;             /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateContext;

typedef struct JumpToSuit {
    void *vtable;               /* 0x00 */
    StateContext *context;      /* 0x04 */
} JumpToSuit;

extern Moby *FinalBossFightController_PrepareNextSuit__FP4Moby(Moby *controller);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Start__10JumpToSuit(JumpToSuit *self)
{
    Moby *moby = self->context->moby;
    JumpData *data = self->context->data;

    data->suit = FinalBossFightController_PrepareNextSuit__FP4Moby(moby->params->controller);
    data->progress = 0.0f;
    Copy(&data->startPos, &moby->pos);
    Copy(&data->startForward, &moby->forward);
}
