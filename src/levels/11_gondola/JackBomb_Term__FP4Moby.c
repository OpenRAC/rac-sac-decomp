/* JackBomb_Term__FP4Moby -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends a bomb: shows and sounds the burst unless it was shot down, then takes it out of
 * the world grid.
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

struct Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const struct Moby *owner;       /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct BombState {
    WorldGridTransientLink link;    /* 0x00 */
    VEC3 direction;                 /* 0x18 */
    VEC3 reticlePos;                /* 0x24 */
    float innerAngle;               /* 0x30 */
    float outerAngle;               /* 0x34 */
    float spinSpeed;                /* 0x38 */
} BombState;

typedef struct Moby {
    VEC4 left;                      /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    struct MobyType *type;          /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    BombState *state;               /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE D_L11_003C92B8;
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int a, float b,
    float c, float d);

static __inline__ void Unlink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

void JackBomb_Term__FP4Moby(Moby *self)
{
    BombState *state = self->state;

    if (self->mode != 5) {
        VEC3 *pos = (VEC3 *)&self->pos;

        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x24, pos);
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
            &D_L11_003C92B8, pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    }
    Unlink(&state->link);
}
