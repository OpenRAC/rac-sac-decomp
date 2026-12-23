/* SuckCannonCometTie_InitType__FP8MobyType -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up what all comets share and notes the first and the end of the TIE comets.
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

/* A pointer into the array of comets. */
typedef struct CometRef {
    Moby *moby;                     /* 0x00 */
} CometRef;

extern CometRef g_pSuckCannonCometTieStart;
extern CometRef g_pSuckCannonCometTieEnd;
extern void SuckCannonCometShared_InitType__FP8MobyType(MobyType *type);
extern MobyType *MOBY_GetType__FUi(unsigned int id);

void SuckCannonCometTie_InitType__FP8MobyType(MobyType *self)
{
    MobyType *type;

    SuckCannonCometShared_InitType__FP8MobyType(self);
    type = MOBY_GetType__FUi(0xF3AEA8BD);
    g_pSuckCannonCometTieStart.moby = type->mobys;
    g_pSuckCannonCometTieEnd.moby = g_pSuckCannonCometTieStart.moby + type->numMobys;
}
