/* Begin__9ArenaStun -- 304 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts the stun of an arena enemy: sets its duration by enemy kind, plays the
 * animation and picks one of two animation tables at random.
 */

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyInfo {
    char pad_00[0x3C];
    unsigned int flags;             /* 0x3C */
} MobyInfo;

typedef struct MobyType {
    int unk_00;
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x8];
    MobyInfo *info;                 /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    struct Enemy *state;            /* 0x58 */
    char pad_5C[0x8];
    int flags;                      /* 0x64 */
    int animTable;                  /* 0x68 */
} Moby;

typedef struct StunData {
    int timer;                      /* 0x00 */
    unsigned char savedFlag;        /* 0x04 */
    int savedTable;                 /* 0x08 */
    unsigned char side;             /* 0x0C */
} StunData;

struct StateMachine {
    struct State *first;            /* 0x00 */
    struct State *current;          /* 0x04 */
    struct State *previous;         /* 0x08 */
    StunData *data;                 /* 0x0C */
    Moby *moby;                     /* 0x10 */
};

typedef struct StunConfig {
    unsigned int anim;              /* 0x00 */
    float start;                    /* 0x04 */
} StunConfig;

typedef struct State {
    int unk_00;
    struct StateMachine *machine;   /* 0x04 */
    char pad_08[0x8];
    const StunConfig *config;       /* 0x10 */
} State;

extern int D_L03_002D9010[2];

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int rand(void);

static __inline__ int GetStunTime(Moby *moby)
{
    unsigned int id = moby->type->forms[moby->form].id;
    int isHeavy = 0;

    if (id == 0xEBDE9250 || id == 0x678A6238 || id == 0x51798081 || id == 0x0E49420F
        || id == 0xB959F1EE || id == 0x93DC5219) {
        isHeavy = 1;
    }
    return isHeavy ? 25 : 50;
}

void Begin__9ArenaStun(State *self)
{
    Moby *moby = self->machine->moby;
    StunData *data = self->machine->data;

    data->timer = GetStunTime(moby);
    data->savedTable = moby->animTable;
    data->savedFlag = (moby->flags >> 6) & 1;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->anim, 0.05f, 0, 0, self->config->start);
    moby->flags |= 0x40;
    data->side = rand() & 1;
    moby->animTable = D_L03_002D9010[data->side];
}
