/* LEVEL_RecreateMobyFromBackup__FP4Moby -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives a moby the model of its current form again and initializes it from its
 * saved record: matrix, mode and parameters. Returns what the
 * initialization returns. The result of the form change is not used.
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

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[0x4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x3B];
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

extern int MOBY_ChangeForm__FP4MobyUi(Moby *moby, unsigned int form);
extern int MOBY_InitializeMoby__FP4MobyPC7MATRIX4UiPv(Moby *moby, const MATRIX4 *matrix, unsigned int mode,
    void *params);

/* The saved record of a moby has the moby's own place in the level's list. */
static __inline__ MobyBackup *GetBackup(const Moby *moby)
{
    return &D_L01_0024D44C->mobys[moby - G_UberBOG->mobys];
}

int LEVEL_RecreateMobyFromBackup__FP4Moby(Moby *moby)
{
    MobyBackup *backup = GetBackup(moby);

    MOBY_ChangeForm__FP4MobyUi(moby, moby->type->forms[moby->form].id);
    return MOBY_InitializeMoby__FP4MobyPC7MATRIX4UiPv(moby, &backup->matrix, backup->mode, backup->params);
}
