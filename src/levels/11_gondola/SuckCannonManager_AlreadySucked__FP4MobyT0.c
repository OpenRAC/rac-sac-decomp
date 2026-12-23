/* SuckCannonManager_AlreadySucked__FP4MobyT0 -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the manager already holds the moby, or whether a moby of one special
 * type is in its second mode.
 */

typedef struct MobyType {
    char pad_00[0xC];
    struct Moby *mobys;             /* 0x0C */
    char pad_10[0x20];
    unsigned int id;                /* 0x30 */
    char pad_34[8];
    int numMobys;                   /* 0x3C */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct SuckedMoby {
    Moby *moby;                     /* 0x00 */
    char pad_04[0x28];
} SuckedMoby;

typedef struct Comet {
    float size;                     /* 0x00 */
    unsigned int form;              /* 0x04 */
    int kind;                       /* 0x08 */
} Comet;

typedef struct SuckCannonManagerState {
    struct PLAYER *owner;           /* 0x00 */
    unsigned int count;             /* 0x04 */
    SuckedMoby sucked[6];           /* 0x08 */
    Comet comets[1];                /* 0x110 */
} SuckCannonManagerState;

static __inline__ int IsInMode(const Moby *moby, int mode)
{
    return moby->mode == mode;
}

unsigned char SuckCannonManager_AlreadySucked__FP4MobyT0(Moby *self, Moby *moby)
{
    SuckCannonManagerState *state = self->state;
    unsigned int i;
    long long sucked;

    for (i = 0; i < state->count; i++) {
        if (state->sucked[state->count].moby == moby)
            return 1;
    }
    sucked = 0;
    if (moby->type->id == 0x9829C460)
        sucked = IsInMode(moby, 2);
    return sucked;
}
