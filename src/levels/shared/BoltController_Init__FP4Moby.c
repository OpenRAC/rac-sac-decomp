/* BoltController_Init__FP4Moby -- 452 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shares the bolts of the level out between the enemies and the crates, and
 * registers the routine that throws them out. The bolt crates of the level are
 * counted, but a fixed number of ten replaces the count. The retail code still walks
 * all objects and reads their types, although nothing uses the result.
 */

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct BoltControllerParams {
    unsigned int totalBolts;        /* 0x00 */
} BoltControllerParams;

typedef struct BoltControllerState {
    float enemyBolts;               /* 0x00 */
    unsigned int crateBase;         /* 0x04 */
    unsigned int crateRandom;       /* 0x08 */
} BoltControllerState;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x10];
    BoltControllerParams *params;   /* 0x54 */
    BoltControllerState *state;     /* 0x58 */
    char pad_5C[0x24];
} Moby;

typedef struct UberBOG {
    char pad_00[0x44];
    Moby *mobys;                    /* 0x44 */
    unsigned int numMobys;          /* 0x48 */
} UberBOG;

extern UberBOG *G_UberBOG;
extern Moby *D_L01_0026B328;
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern unsigned int fptoui(float x);
extern void BoltController_SpewBolts__FP4Moby(Moby *moby);
extern void MOBY_RegisterSpawnBoltsCB__FPFP4Moby_v(void (*callback)(Moby *));
extern MobyType *MOBY_GetType__FUi(unsigned int id);

static __inline__ int IsBoltCrate(const Moby *moby)
{
    return moby->type != 0 && (moby->type->id == 0x114CD815 || moby->type->id == 0x4109ABC7);
}

int BoltController_Init__FP4Moby(Moby *self)
{
    BoltControllerParams *params = self->params;
    BoltControllerState *state = self->state;
    float total = params->totalBolts;
    unsigned int crateBolts;
    unsigned int numCrates;
    unsigned int perCrate;
    unsigned int spread;
    unsigned int i;

    if (GLOBALVARS_IsInReplayMode__Fv())
        total = params->totalBolts * 2;
    crateBolts = fptoui(total * 0.44444f);
    numCrates = 0;
    for (i = 0; i < G_UberBOG->numMobys; i++) {
        const Moby *moby = &G_UberBOG->mobys[i];

        if (IsBoltCrate(moby))
            numCrates++;
    }
    numCrates = 10;
    state->enemyBolts = total * 0.55555f;
    perCrate = crateBolts / numCrates;
    spread = fptoui(perCrate * 0.2f);
    state->crateBase = perCrate - spread;
    state->crateRandom = spread * 2;
    D_L01_0026B328 = self;
    MOBY_RegisterSpawnBoltsCB__FPFP4Moby_v(BoltController_SpewBolts__FP4Moby);
    return MOBY_GetType__FUi(0x5B5510B3) != 0;
}
