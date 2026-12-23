/* Lvl02Bridge_Init__FP4Moby -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a bridge up: resolves its link, initializes its state and sets
 * the draw and update distances. Fails when the link is missing.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[8];
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    int flags;                      /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    int target;                     /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
    char pad_78[3];
    unsigned char group;            /* 0x7B */
    char pad_7C[4];
} Moby;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct BridgeState {
    unsigned short index;           /* 0x00 */
    unsigned char kind;             /* 0x02 */
    char pad_03;
    Moby *owner;                    /* 0x04 */
    char pad_08[0x10];
    int field_18;                   /* 0x18 */
} BridgeState;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);

/* Distances from the camera within which the object is drawn and updated. */
static __inline__ void SetDistances(Moby *moby, int draw, int update)
{
    moby->updateDistance = update;
    moby->drawDistance = draw;
}

int Lvl02Bridge_Init__FP4Moby(Moby *self)
{
    MobyLink *link = self->params;
    BridgeState *state = self->state;

    if (!MOBY_InitMobyLink__FP8MobyLinkb(link, 0)) {
        return 0;
    }
    state->kind = 2;
    state->index = 0xFFFF;
    state->owner = self;
    SetDistances(self, 15, 30);
    self->color = 0;
    self->flags |= 0x40;
    state->field_18 = 0;
    return 1;
}
