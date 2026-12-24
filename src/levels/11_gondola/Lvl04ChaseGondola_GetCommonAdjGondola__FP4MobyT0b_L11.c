/* Lvl04ChaseGondola_GetCommonAdjGondola__FP4MobyT0b -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks at random one of the gondolas that are next to both given ones.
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

Moby *Lvl04ChaseGondola_GetCommonAdjGondola__FP4MobyT0b(Moby *self, Moby *other, int alternate)
{
    Moby *common[3];
    GondolaParams *params = self->params;
    GondolaParams *otherParams = other->params;
    int count = 0;

    if (alternate) {
        unsigned int i;

        for (i = 0; i < params->numAlternate; i++) {
            Moby *moby = params->alternate[i].moby;
            unsigned int j;

            for (j = 0; j < otherParams->numAlternate; j++) {
                if (moby == otherParams->alternate[j].moby) {
                    common[count++] = moby;
                }
            }
        }
    } else {
        unsigned int i;

        for (i = 0; i < params->numAdjacent; i++) {
            Moby *moby = params->adjacent[i].moby;
            unsigned int j;

            for (j = 0; j < otherParams->numAdjacent; j++) {
                if (moby == otherParams->adjacent[j].moby) {
                    common[count++] = moby;
                }
            }
        }
    }
    if (count == 0) {
        return 0;
    }
    return common[rand() % count];
}
