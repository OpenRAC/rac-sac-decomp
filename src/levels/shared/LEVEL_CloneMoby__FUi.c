/* LEVEL_CloneMoby__FUi -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a new moby from the backup record of a moby of the level, in the form
 * the record names. Returns the new moby, or 0 when none could be created.
 */

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int uid;               /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x37];
    unsigned char unk_7B;           /* 0x7B */
    char pad_7C[4];
} Moby;

typedef struct UberBOG {
    char pad_00[0x44];
    Moby *mobys;                    /* 0x44 */
} UberBOG;

typedef struct MobyBackup {
    MATRIX4 matrix;                 /* 0x00 */
    void *data;                     /* 0x40 */
    char pad_44[8];
    unsigned char flags;            /* 0x4C */
    unsigned char form;             /* 0x4D */
    unsigned char unk_4E;           /* 0x4E */
    char pad_4F;
} MobyBackup;

typedef struct LevelBackup {
    MobyBackup *mobys;              /* 0x00 */
} LevelBackup;

extern LevelBackup *D_L01_0024D44C;
extern UberBOG *G_UberBOG;

extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const MobyType *type, unsigned int uid, const MATRIX4 *mtx, unsigned int flags, void *data);

Moby *LEVEL_CloneMoby__FUi(unsigned int index)
{
    MobyBackup *backup = &D_L01_0024D44C->mobys[index];
    MobyType *type = G_UberBOG->mobys[index].type;
    Moby *moby;

    moby = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(type, type->forms[backup->form].uid, &backup->matrix, backup->flags, backup->data);
    if (moby != 0) {
        moby->unk_7B = backup->unk_4E;
        return moby;
    }
    return 0;
}
