/* LEVEL_RestoreBackupMoby__FP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Restores a moby from its saved record.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x40];
} Moby;

typedef struct MobyBackup {
    MATRIX4 matrix;                 /* 0x00 */
    void *params;                   /* 0x40 */
    int signature;                  /* 0x44 */
    unsigned int flags;             /* 0x48 */
    unsigned char mode;             /* 0x4C */
    unsigned char form;             /* 0x4D */
    unsigned char unk_4E;           /* 0x4E */
    char pad_4F;
} MobyBackup;

typedef struct UberBOG {
    char pad_00[0x44];
    Moby *mobys;                    /* 0x44 */
    unsigned int varsSize;          /* 0x48 */
} UberBOG;

typedef struct LevelBackup {
    MobyBackup *mobys;              /* 0x00 */
} LevelBackup;

extern UberBOG *G_UberBOG;
extern LevelBackup *D_L01_0024D44C;

extern void func_L01_01FC28(Moby *moby, MobyBackup *backup);

/* The saved record of a moby has the moby's own place in the level's list. */
static __inline__ MobyBackup *GetBackup(const Moby *moby)
{
    return &D_L01_0024D44C->mobys[moby - G_UberBOG->mobys];
}

void LEVEL_RestoreBackupMoby__FP4Moby(Moby *moby)
{
    func_L01_01FC28(moby, GetBackup(moby));
}
