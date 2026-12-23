/* Lvl07VaultDoor_InitType__FP8MobyType -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Notes where the mobys of the four types a vault door works with begin and end,
 * and looks its sound up.
 */

struct SOUND_ASSET_HANDLE;

typedef struct Moby {
    char pad_00[0x80];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                   /* 0x3C */
} MobyType;

/* A moby noted for the update functions. */
typedef struct MobyRef {
    Moby *moby;
} MobyRef;

extern MobyRef D_L19_00278790;
extern MobyRef D_L19_00278794;
extern MobyRef D_L19_00278798;
extern MobyRef D_L19_0027879C;
extern MobyRef D_L19_002787A0;
extern MobyRef D_L19_002787A4;
extern MobyRef D_L19_002787A8;
extern MobyRef D_L19_002787AC;
extern struct SOUND_ASSET_HANDLE D_L19_003BF188;
extern const unsigned int D_L19_002BB800[];
extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h, unsigned int id,
                                                             const unsigned int *list, int count);

void Lvl07VaultDoor_InitType__FP8MobyType(MobyType *self)
{
    MobyType *firstType;
    MobyType *secondType;
    MobyType *thirdType;
    MobyType *fourthType;

    firstType = MOBY_GetType__FUi(0xF29C4C65);
    D_L19_00278790.moby = firstType->mobys;
    D_L19_00278794.moby = firstType->mobys + firstType->numMobys;
    secondType = MOBY_GetType__FUi(0x0CAD4AF1);
    D_L19_00278798.moby = secondType->mobys;
    D_L19_0027879C.moby = secondType->mobys + secondType->numMobys;
    thirdType = MOBY_GetType__FUi(0xDFFC9975);
    D_L19_002787A0.moby = thirdType->mobys;
    D_L19_002787A4.moby = thirdType->mobys + thirdType->numMobys;
    fourthType = MOBY_GetType__FUi(0xA9567C59);
    D_L19_002787A8.moby = fourthType->mobys;
    D_L19_002787AC.moby = fourthType->mobys + fourthType->numMobys;
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L19_003BF188, 0x6DBE0EA3, D_L19_002BB800, 1);
}
