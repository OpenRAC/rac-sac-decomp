/* Lvl04ChaseGondola_Term__FP4Moby -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the gondola out of the world grid, stops its sounds and destroys the attached
 * object if it is still alive.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    struct GondolaParams *params;   /* 0x54 */
    struct GondolaState *state;     /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

/* Two lists of neighbouring gondolas, with the number of links in use. */
typedef struct GondolaParams {
    MobyLink adjacent[3];           /* 0x00 */
    MobyLink alternate[3];          /* 0x0C */
    MobyLink attached;              /* 0x18 */
    char pad_1C[0x2];
    unsigned char numAdjacent;      /* 0x1E */
    unsigned char numAlternate;     /* 0x1F */
} GondolaParams;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0x10];
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct GondolaState {
    WorldGridTransientLink link;    /* 0x00 */
    Moby *unk_18;                   /* 0x18 */
    struct Curve *curve;            /* 0x1C */
    char pad_20[0xC];
    float speed;                    /* 0x2C */
    float effectTimer;              /* 0x30 */
    char pad_34[0x4];
    VEC3 velocity;                  /* 0x38 */
    VEC3 riderVelocity;             /* 0x44 */
    char pad_50[0xC];
    VEC4 careenDirection;           /* 0x5C */
    unsigned char effectOn;         /* 0x6C */
    char pad_6D[0x3];
    int careenSound;                /* 0x70 */
    int moveSound;                  /* 0x74 */
} GondolaState;

typedef struct SoundHandle {
    int value;                      /* 0x00 */
} SoundHandle;

extern SoundHandle G_invalidSoundHandle;
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void UnlinkTransient(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0) {
            link->next->previous = link->previous;
        }
        link->previous = 0;
    }
}

void Lvl04ChaseGondola_Term__FP4Moby(Moby *self)
{
    GondolaParams *params = self->params;
    GondolaState *state = self->state;

    UnlinkTransient(&state->link);
    MOBY_StopSound__FUi(state->moveSound);
    if (state->careenSound != G_invalidSoundHandle.value) {
        MOBY_StopSound__FUi(state->careenSound);
    }
    if (params->attached.moby != 0 && (params->attached.moby->flags & 1)) {
        MOBY_DestroyMoby__FP4MobybN21(params->attached.moby, 1, 1, 1);
    }
}
