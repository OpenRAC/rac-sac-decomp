/* CanActivate__13GBP_BiteLever -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the bot the player controls carries no helm and has a lever in reach.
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

struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    MobyType *type;             /* 0x40 */
    char pad_44[0x58 - 0x44];
    Controller *controller;     /* 0x58 */
};

struct Controller {
    char pad_00[0x220];
    Moby *helm;                 /* 0x220 */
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

extern Moby *D_L04_00289A14;
extern Moby *FindLever__13GBP_BiteLeverb(GBP_BiteLever *self, int claim);

int CanActivate__13GBP_BiteLever(GBP_BiteLever *self)
{
    Moby *moby = self->machine->moby;
    Controller *controller = moby->controller;

    if (moby != D_L04_00289A14 || controller->helm != 0) {
        return 0;
    }
    return FindLever__13GBP_BiteLeverb(self, 0) != 0;
}
