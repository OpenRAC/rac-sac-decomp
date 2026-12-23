/* DanceRose_Init__FP4Moby -- 460 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a dance rose as the Countess's or Clank's according to the type of
 * the object it is linked to, and registers it in the table of roses.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;    /* 0x00 */
    VEC4 forward;  /* 0x10 */
    VEC4 up;       /* 0x20 */
    VEC4 pos;      /* 0x30 */
} MATRIX4;

typedef struct Moby Moby;

typedef struct RoseParams {
    Moby *holder;             /* 0x00 */
} RoseParams;

typedef struct RoseState {
    int type;                 /* 0x00 */
    int unk_04;               /* 0x04 */
    MATRIX4 offset;           /* 0x08 */
    unsigned char bone;       /* 0x48 */
    unsigned char unk_49;     /* 0x49 */
} RoseState;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;          /* 0x30 */
} MobyType;

struct Moby {
    MATRIX4 matrix;           /* 0x00 */
    MobyType *type;           /* 0x40 */
    char pad_44;
    unsigned char mode;       /* 0x45 */
    unsigned char phase;      /* 0x46 */
    char pad_47[0xD];
    RoseParams *params;       /* 0x54 */
    RoseState *state;         /* 0x58 */
    char pad_5C[8];
    unsigned int flags;       /* 0x64 */
};

struct MobyLink;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);
extern const MATRIX4 D_L07_00299098;
extern const MATRIX4 D_L07_002990D8;
extern Moby *D_L07_0025B150[];

int DanceRose_Init__FP4Moby(Moby *self)
{
    RoseParams *params = self->params;
    RoseState *state = self->state;

    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)params, 0);
    if (params->holder->type->id == 0x9A39B99C) {
        self->mode = 1;
        state->bone = 7;
        state->offset = D_L07_00299098;
        state->type = 1;
    } else {
        self->mode = 0;
        state->bone = 9;
        state->offset = D_L07_002990D8;
        state->type = 0;
        self->flags |= 0x20;
    }
    D_L07_0025B150[state->type] = self;
    state->unk_04 = 0;
    state->unk_49 = 0;
    self->phase = 0;
    return 1;
}
