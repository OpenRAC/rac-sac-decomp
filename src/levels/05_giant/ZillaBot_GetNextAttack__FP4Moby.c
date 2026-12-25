/* ZillaBot_GetNextAttack__FP4Moby -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the robot's next attack from its stage: small attacks at first, later the
 * building throw and the mega beam in turn, with small ones between them.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct ZillaBotState {
    char pad_000[0x19E];
    unsigned char attackStage;      /* 0x19E */
    char pad_19F[7];
    unsigned char buildingThrown;    /* 0x1A6 */
    char pad_1A7[2];
    unsigned char numSmallAttacks;  /* 0x1A9 */
    unsigned char lastAttack;       /* 0x1AA */
    unsigned char lastBigAttack;    /* 0x1AB */
} ZillaBotState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    void *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[5];
    struct ApeObj *object;          /* 0x4C */
    char pad_50[4];
    void *params;                   /* 0x54 */
    ZillaBotState *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

extern int ZillaBotBldg_AreAnyLeft__Fv(void);
extern int ZillaBot_GetRandomSmallAttack__Fv(void);

int ZillaBot_GetNextAttack__FP4Moby(Moby *self)
{
    ZillaBotState *state = self->state;

    if (state->attackStage == 0)
        goto small;
    if (state->attackStage == 1) {
        state->attackStage = 2;
        return 11;
    }
    if (state->attackStage == 2) {
        if (!state->buildingThrown)
            return 11;
        if (state->lastAttack != 11 && state->lastAttack != 9 && state->numSmallAttacks >= 2) {
            if (!ZillaBotBldg_AreAnyLeft__Fv())
                return 9;
            return state->lastBigAttack == 11 ? 9 : 11;
        }
small:
        return ZillaBot_GetRandomSmallAttack__Fv();
    }
    return 0;
}
