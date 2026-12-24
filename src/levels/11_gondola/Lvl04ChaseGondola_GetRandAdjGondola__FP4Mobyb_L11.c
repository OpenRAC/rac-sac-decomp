/* Lvl04ChaseGondola_GetRandAdjGondola__FP4Mobyb -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks one of the neighbouring gondolas at random. The number of links is tested for
 * zero twice, before the choice and again while choosing, as in the original.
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

extern int rand(void);

static __inline__ int RandIndex(int count)
{
    return count != 0 ? rand() % count : 0;
}

Moby *Lvl04ChaseGondola_GetRandAdjGondola__FP4Mobyb(Moby *self, int alternate)
{
    GondolaParams *params = self->params;

    if (alternate) {
        if (params->numAlternate == 0) {
            return 0;
        }
        return params->alternate[RandIndex(params->numAlternate)].moby;
    }
    if (params->numAdjacent == 0) {
        return 0;
    }
    return params->adjacent[RandIndex(params->numAdjacent)].moby;
}
