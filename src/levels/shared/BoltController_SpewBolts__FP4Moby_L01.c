/* BoltController_SpewBolts__FP4Moby -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Throws out the bolts of a broken crate or a beaten enemy. A crate gives a base
 * amount plus a random part, times the bolt multiplier. Nothing is given while
 * field_44 of the player's context is zero, unless he owns the gadget 0x1B.
 */

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    struct BoltControllerState *state; /* 0x58 */
} Moby;

typedef struct BoltControllerState {
    float enemyBolts;               /* 0x00 */
    int crateBase;                  /* 0x04 */
    int crateRandom;                /* 0x08 */
} BoltControllerState;

typedef struct PlayerContext {
    char pad_00[0x44];
    int field_44;                   /* 0x44 */
} PlayerContext;

typedef struct PLAYER {
    char pad_000[0x574];
    PlayerContext *context;         /* 0x574 */
} PLAYER;

extern Moby *D_L01_0026B328;
extern PLAYER *g_pActivePlayer;
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern int rand(void);
extern int GLOBALVARS_GetBoltMultiplier__Fv(void);
extern unsigned int BoltController_CalcEnemySpew__FP4Moby(Moby *moby);
extern void BOLTACTOR_SpewBolts__FPC7MATRIX4Ui(const void *matrix, unsigned int count);

static __inline__ int IsBoltCrate(const Moby *moby)
{
    return moby->type->id == 0x114CD815 || moby->type->id == 0x4109ABC7;
}

static __inline__ int RandomBelow(int limit)
{
    return limit != 0 ? rand() % limit : 0;
}

void BoltController_SpewBolts__FP4Moby(Moby *moby)
{
    if (D_L01_0026B328 == 0)
        return;
    if (g_pActivePlayer->context->field_44 != 0 || GADGET_PlayerHasGadget__FUi(0x1B)) {
        BoltControllerState *state = D_L01_0026B328->state;
        unsigned int count;

        if (IsBoltCrate(moby)) {
            int extra = RandomBelow(state->crateRandom);

            count = (state->crateBase + extra) * GLOBALVARS_GetBoltMultiplier__Fv();
        } else {
            count = BoltController_CalcEnemySpew__FP4Moby(moby);
        }
        BOLTACTOR_SpewBolts__FPC7MATRIX4Ui(moby, count);
    }
}
