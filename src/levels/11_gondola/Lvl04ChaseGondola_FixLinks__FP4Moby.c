/* Lvl04ChaseGondola_FixLinks__FP4Moby -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links to the neighbouring gondolas, counting those in use, and the
 * link to the attached object.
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

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);

void Lvl04ChaseGondola_FixLinks__FP4Moby(Moby *self)
{
    GondolaParams *params = self->params;
    unsigned int i;
    unsigned int j;

    for (i = 0; i < 3; i++) {
        MOBY_InitMobyLink__FP8MobyLinkb(&params->adjacent[i], 0);
        if (params->adjacent[i].moby != 0) {
            params->numAdjacent++;
        }
    }
    for (j = 0; j < 3; j++) {
        MOBY_InitMobyLink__FP8MobyLinkb(&params->alternate[j], 0);
        if (params->alternate[j].moby != 0) {
            params->numAlternate++;
        }
    }
    MOBY_InitMobyLink__FP8MobyLinkb(&params->attached, 0);
}
