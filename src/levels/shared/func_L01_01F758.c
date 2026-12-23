/* func_L01_01F758 -- 1232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates the backup of the level's object data and fills it: matrices and state of the
 * mobys with their variables, of the ties and of the shrubs, and two cleared bit sets.
 *
 * Structures adapted from rac-sac-decomp src/levels/shared/func_L01_020F48.c.
 */

typedef struct Mat {
    float f[16];
} Mat;

typedef struct Moby {
    Mat mat;
    char pad_40[4];
    unsigned char b44;          /* 0x44 */
    unsigned char b45;          /* 0x45 */
    char pad_46[0xE];
    void *params;               /* 0x54 */
    char pad_58[4];
    int f5C;                    /* 0x5C */
    char pad_60[4];
    int f64;                    /* 0x64 */
    char pad_68[0x13];
    unsigned char b7B;          /* 0x7B */
    char pad_7C[4];
} Moby;

typedef struct MobyGroup {
    char pad_00[0xC];
    Moby *mobys;                /* 0x0C */
    char pad_10[0x28];
    int paramSize;              /* 0x38 */
    int count;                  /* 0x3C */
    char pad_40[0x10];
} MobyGroup;

typedef struct Tie {
    Mat mat;
    char pad_40[0x1C];
    int f5C;                    /* 0x5C */
    char pad_60;
    unsigned char b61;          /* 0x61 */
    unsigned char nLinks;       /* 0x62 */
    char pad_63;
} Tie;

typedef struct Shrub {
    Mat mat;
    char pad_40[0x11];
    unsigned char nLinks;       /* 0x51 */
    char pad_52;
    unsigned char b53;          /* 0x53 */
} Shrub;

typedef struct UberBog {
    char pad_00[0x1C];
    Shrub *shrubs;              /* 0x1C */
    int nShrubs;                /* 0x20 */
    char pad_24[8];
    Tie *ties;                  /* 0x2C */
    int nTies;                  /* 0x30 */
    MobyGroup *groups;          /* 0x34 */
    int nGroups;                /* 0x38 */
    char pad_3C[0xC];
    int nMobys;                 /* 0x48 */
} UberBog;

typedef struct MobyBackup {
    Mat mat;
    void *params;               /* 0x40 */
    int f44;                    /* 0x44 */
    int f48;                    /* 0x48 */
    unsigned char b4C;          /* 0x4C */
    unsigned char b4D;          /* 0x4D */
    unsigned char b4E;          /* 0x4E */
    char pad_4F;
} MobyBackup;

typedef struct TieBackup {
    Mat mat;
    int f40;                    /* 0x40 */
    unsigned char b44;          /* 0x44 */
    char pad_45[3];
} TieBackup;

typedef struct ShrubBackup {
    Mat mat;
    unsigned char b40;          /* 0x40 */
    char pad_41[3];
} ShrubBackup;

typedef struct BogBackup {
    MobyBackup *mobys;          /* 0x00 */
    TieBackup *ties;            /* 0x04 */
    ShrubBackup *shrubs;        /* 0x08 */
    void *bits;                 /* 0x0C */
    void *savedBits;            /* 0x10 */
    char pad_14[0xC];
} BogBackup;

typedef struct UberBogRef { UberBog *instance; } UberBogRef;
typedef struct BogBackupRef { BogBackup *instance; } BogBackupRef;

extern UberBogRef G_UberBOG;
extern BogBackupRef D_L01_0024D44C;
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void *memcpy(void *dst, const void *src, unsigned int size);
extern void *memset(void *dst, int value, unsigned int size);

#define ALIGN16(n) (((n) + 0xF) & 0xFFFFFFF0)

static __inline__ void *Allocate(unsigned int size)
{
    if (size != 0)
        return _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 0x10);
    return 0;
}

int func_L01_01F758(void)
{
    MobyGroup *group;
    MobyGroup *groupEnd;
    MobyBackup *mobyBackup;
    TieBackup *tieBackup;
    TieBackup *tieEnd;
    Tie *tie;
    ShrubBackup *shrubBackup;
    ShrubBackup *shrubEnd;
    Shrub *shrub;
    char *memory;
    unsigned int paramOffset;
    unsigned int tieOffset;
    unsigned int shrubOffset;
    unsigned int bitsOffset;
    unsigned int savedBitsOffset;
    unsigned int bitsSize;
    unsigned int size;

    size = sizeof(BogBackup) + G_UberBOG.instance->nMobys * sizeof(MobyBackup);
    paramOffset = size;
    group = G_UberBOG.instance->groups;
    groupEnd = group + G_UberBOG.instance->nGroups;
    for (; group < groupEnd; group++)
        size += ALIGN16(group->count * group->paramSize);

    tieOffset = size;
    shrubOffset = tieOffset + ALIGN16(G_UberBOG.instance->nTies * sizeof(TieBackup));
    bitsOffset = shrubOffset + ALIGN16(G_UberBOG.instance->nShrubs * sizeof(ShrubBackup));
    bitsSize = ((G_UberBOG.instance->nMobys + 0x1F) & 0xFFFFFFE0) >> 3;
    savedBitsOffset = bitsOffset + ALIGN16(bitsSize);
    size = savedBitsOffset + ALIGN16(bitsSize);

    memory = Allocate(size);
    if (memory == 0)
        return 0;

    D_L01_0024D44C.instance = (BogBackup *)memory;
    D_L01_0024D44C.instance->mobys = (MobyBackup *)(memory + sizeof(BogBackup));
    D_L01_0024D44C.instance->ties = (TieBackup *)(memory + tieOffset);
    D_L01_0024D44C.instance->shrubs = (ShrubBackup *)(memory + shrubOffset);
    D_L01_0024D44C.instance->bits = memory + bitsOffset;
    D_L01_0024D44C.instance->savedBits = memory + savedBitsOffset;

    group = G_UberBOG.instance->groups;
    mobyBackup = D_L01_0024D44C.instance->mobys;
    groupEnd = group + G_UberBOG.instance->nGroups;
    for (; group < groupEnd; group++) {
        Moby *moby = group->mobys;
        Moby *mobyEnd = moby + group->count;

        for (; moby < mobyEnd; moby++) {
            mobyBackup->mat = moby->mat;
            mobyBackup->f44 = moby->f5C;
            mobyBackup->f48 = moby->f64;
            mobyBackup->b4C = moby->b45;
            mobyBackup->b4D = moby->b44;
            mobyBackup->b4E = moby->b7B;
            if (moby->params != 0) {
                mobyBackup->params = memory + paramOffset;
                memcpy(mobyBackup->params, moby->params, group->paramSize);
                paramOffset += group->paramSize;
            } else {
                mobyBackup->params = 0;
            }
            mobyBackup++;
        }
        paramOffset = ALIGN16(paramOffset);
    }

    tieBackup = D_L01_0024D44C.instance->ties;
    tieEnd = tieBackup + G_UberBOG.instance->nTies;
    tie = G_UberBOG.instance->ties;
    for (; tieBackup < tieEnd; tieBackup++) {
        tieBackup->mat = tie->mat;
        tieBackup->f40 = tie->f5C;
        tieBackup->b44 = tie->b61;
        tie = (Tie *)((char *)tie + (tie->nLinks * 8 + sizeof(Tie)));
    }

    shrubBackup = D_L01_0024D44C.instance->shrubs;
    shrubEnd = shrubBackup + G_UberBOG.instance->nShrubs;
    shrub = G_UberBOG.instance->shrubs;
    for (; shrubBackup < shrubEnd; shrubBackup++) {
        shrubBackup->mat = shrub->mat;
        shrubBackup->b40 = shrub->b53;
        shrub = (Shrub *)((char *)shrub + (shrub->nLinks * 8 + sizeof(Shrub)));
    }

    memset(D_L01_0024D44C.instance->bits, 0, bitsSize);
    memset(D_L01_0024D44C.instance->savedBits, 0, bitsSize);
    return 1;
}
