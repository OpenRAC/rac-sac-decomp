/* Lvl02Controller_MovieFinishedCB__FPv -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Called when the movie ends: wakes the gadget bot controller up, starts its first
 * challenge and records that the movie was seen.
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

extern Moby *GadgetBotController_GetInstance__Fv(void);
extern void GadgetBotController_ActivateChallenge__FUi(unsigned int challenge);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);

void Lvl02Controller_MovieFinishedCB__FPv(void *data)
{
    GadgetBotController_GetInstance__Fv()->flags &= ~0x10;
    GadgetBotController_ActivateChallenge__FUi(0);
    GLOBAL_SetFlagBit__FUiUcUc(0xAE, 1, 0);
}
