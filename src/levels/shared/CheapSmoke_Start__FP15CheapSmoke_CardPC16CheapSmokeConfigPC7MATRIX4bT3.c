/* CheapSmoke_Start__FP15CheapSmoke_CardPC16CheapSmokeConfigPC7MATRIX4bT3 -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places every card of a cheap smoke effect at the given matrix, starts it and
 * returns the number of cards in use.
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

typedef struct MATRIX4 {
    VEC4 row[3];                    /* 0x00 */
    VEC3 pos;                       /* 0x30 */
    float w;                        /* 0x3C */
} MATRIX4;

typedef struct CheapSmokeConfig {
    char pad_00[0x34];
    unsigned int numCards;          /* 0x34 */
} CheapSmokeConfig;

typedef struct CheapSmoke_Card {
    VEC3 start;                     /* 0x00 */
    VEC3 end;                       /* 0x0C */
    VEC3 localOffset;               /* 0x18 */
    VEC3 origin;                    /* 0x24 */
    VEC3 offset;                    /* 0x30 */
    float width;                    /* 0x3C */
    const CheapSmokeConfig *config; /* 0x40 */
    const MATRIX4 *matrix;          /* 0x44 */
    unsigned int color;             /* 0x48 */
    int age;                        /* 0x4C */
    int fadeOutAge;                 /* 0x50 */
    float fadeInStep;               /* 0x54 */
    float fadeOutStep;              /* 0x58 */
    float alpha;                    /* 0x5C */
    float targetAlpha;              /* 0x60 */
    unsigned char scroll;           /* 0x64 */
    unsigned char scrollSpeed;      /* 0x65 */
    unsigned char attached;         /* 0x66 */
    unsigned int fadeColor;         /* 0x68 */
    char pad_6C[4];
} CheapSmoke_Card;

/* Starts the life of a card over. */
extern void func_L01_1387D0(CheapSmoke_Card *card);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int CheapSmoke_Start__FP15CheapSmoke_CardPC16CheapSmokeConfigPC7MATRIX4bT3(
    CheapSmoke_Card *cards, const CheapSmokeConfig *config, const MATRIX4 *matrix, int attached,
    int unused)
{
    unsigned int i;

    for (i = 0; i < config->numCards; i++) {
        CheapSmoke_Card *card = &cards[i];

        CopyVec3(&card->start, &matrix->pos);
        card->config = config;
        card->matrix = matrix;
        card->attached = attached;
        func_L01_1387D0(card);
    }
    return i;
}
