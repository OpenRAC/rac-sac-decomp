/* JackCard_EmitStaticCard__FP4Moby -- 184 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Leaves a card standing where a flying one hit: emits one particle with its matrix
 * and picture and a life that is shorter for a card past the end of its way.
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

typedef struct MATRIX43 {
    VEC3 row[4];                    /* 0x00 */
} MATRIX43;

typedef struct StaticCard {
    MATRIX43 matrix;                /* 0x00 */
    int phase;                      /* 0x30 */
    float life;                     /* 0x34 */
} StaticCard;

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
    void *state;                    /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

extern int D_L11_00284D84;
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *to, const void *from);

static __inline__ float InverseLerp(float from, float to, float value)
{
    return (value - from) / (to - from);
}

void JackCard_EmitStaticCard__FP4Moby(Moby *self)
{
    int count;
    StaticCard *card = PAR_Emit__FPiii(&count, D_L11_00284D84, 1);

    if (count != 0) {
        VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&card->matrix, self);
        card->phase = self->phase;
        if (self->timer > 1.0f)
            card->life = (1.0f - InverseLerp(1.0f, 1.3f, self->timer)) * 25.0f;
        else
            card->life = 125.0f;
    }
}
