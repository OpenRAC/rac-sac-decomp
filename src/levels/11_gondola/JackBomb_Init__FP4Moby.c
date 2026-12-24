/* JackBomb_Init__FP4Moby -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a bomb up: clears its world grid entry and turns the two rings of its reticle
 * by one random angle.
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

extern int rand(void);

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + (float)rand() * 4.656612873077392578125e-10f * range;
}

static __inline__ void InitTransient(WorldGridTransientLink *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

int JackBomb_Init__FP4Moby(Moby *self)
{
    BombState *state = self->state;
    float angle = RandomRange(-3.14159274f, 3.14159274f);

    state->outerAngle = state->innerAngle = angle;
    InitTransient(&state->link, self);
    return 1;
}
