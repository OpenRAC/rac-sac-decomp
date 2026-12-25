/* Begin__13GBP_BiteLever -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts biting a lever from the current place of the bot. When the bot was
 * already in this state it holds the lever it owns, otherwise it claims one.
 * Both branches copy the starting place, as in the retail.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Controller Controller;
typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                /* 0x10 */
} MobyAnim;

struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    MobyType *type;             /* 0x40 */
    char pad_44[0x48 - 0x44];
    MobyAnim *anim;             /* 0x48 */
    char pad_4C[0x58 - 0x4C];
    Controller *controller;     /* 0x58 */
};

struct Controller {
    char pad_00[0x3C];
    void *current;              /* 0x3C */
    void *previous;             /* 0x40 */
};

typedef struct BiteLeverData {
    VEC3 startForward;          /* 0x00 */
    VEC3 startPos;              /* 0x0C */
    float time;                 /* 0x18 */
    int phase;                  /* 0x1C */
    Moby *lever;                /* 0x20 */
} BiteLeverData;

typedef struct StateMachine {
    char pad_00[0x0C];
    BiteLeverData *data;             /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct GBP_BiteLever {
    char pad_00[0x04];
    StateMachine *machine;      /* 0x04 */
} GBP_BiteLever;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);
extern Moby *GadgetBotLever_FindFromOwner__FP4Moby(Moby *owner);
extern Moby *FindLever__13GBP_BiteLeverb(GBP_BiteLever *self, int claim);

static __inline__ void CopyVec(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Begin__13GBP_BiteLever(GBP_BiteLever *self)
{
    Moby *moby = self->machine->moby;
    BiteLeverData *data = self->machine->data;

    if (moby->controller->previous == self) {
        CopyVec(&data->startPos, &moby->pos);
        CopyVec(&data->startForward, &moby->forward);
        data->time = 0.0f;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0x17, 0.125f, 0, 1, data->time);
        data->lever = GadgetBotLever_FindFromOwner__FP4Moby(moby);
        data->phase = 2;
    } else {
        data->phase = 0;
        CopyVec(&data->startPos, &moby->pos);
        CopyVec(&data->startForward, &moby->forward);
        data->time = 0.0f;
        data->lever = FindLever__13GBP_BiteLeverb(self, 1);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0x12, 0.125f, 0, 1, 0.0f);
        moby->anim->speed = 1.0f;
    }
}
