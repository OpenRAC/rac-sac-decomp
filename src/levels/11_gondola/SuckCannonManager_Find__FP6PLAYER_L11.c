/* SuckCannonManager_Find__FP6PLAYER -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the suck cannon manager of the player and activates it, or creates one.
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

extern unsigned char D_L11_0028599C;
extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void MOBY_SetActive__FP4Mobyb(Moby *moby, int active);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const void *matrix, int form);

Moby *SuckCannonManager_Find__FP6PLAYER(struct PLAYER *player)
{
    MobyType *type = MOBY_GetType__FUi(0x7D98850E);
    Moby *moby;
    Moby *end;

    if (type == 0)
        return 0;
    end = type->mobys + type->numMobys;
    for (moby = type->mobys; moby != end; moby++) {
        if ((moby->flags & 7) == 1 || D_L11_0028599C) {
            if (((SuckCannonManagerState *)moby->state)->owner == player) {
                MOBY_SetActive__FP4Mobyb(moby, 1);
                return moby;
            }
        }
    }
    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x7D98850E, 0, 0, 0);
    if (moby != 0)
        ((SuckCannonManagerState *)moby->state)->owner = player;
    return moby;
}
