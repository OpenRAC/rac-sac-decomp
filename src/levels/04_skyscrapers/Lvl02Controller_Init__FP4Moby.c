/* Lvl02Controller_Init__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the level controller up and shows the revisit text when the player comes
 * back to the finished level.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[8];
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    int flags;                      /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    int target;                     /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
    char pad_78[3];
    unsigned char group;            /* 0x7B */
    char pad_7C[4];
} Moby;

extern unsigned char g_moby_firstInit;
extern int G_levelId;

extern unsigned char GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask);
extern int GLOBALVARS_HasLevelBeenSeen__FUi(unsigned int level);
extern void RENDEREFFECT_ActivateRevisitText__Fv(void);

int Lvl02Controller_Init__FP4Moby(Moby *self)
{
    self->phase = g_moby_firstInit;
    if (GLOBAL_GetFlag__FUiUc(0xA9, 0xFF) == 1) {
        if (GLOBALVARS_HasLevelBeenSeen__FUi(G_levelId + 1) && g_moby_firstInit) {
            RENDEREFFECT_ActivateRevisitText__Fv();
        }
    }
    return 1;
}
