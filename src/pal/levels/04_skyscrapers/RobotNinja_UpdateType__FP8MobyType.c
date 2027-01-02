/* RobotNinja_UpdateType__FP8MobyType -- 204 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Awards the ninja skill point once no ninja is left active in the first segment
 * of the level, while the skill point is still being tracked.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x1E];
    unsigned int flags;                     /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                            /* 0x0C */
    char pad_10[0x2C];
    unsigned int numMobys;                  /* 0x3C */
} MobyType;

extern unsigned char g_skillPointTempData[];
extern int Lvl02Controller_GetActiveSegment__Fv(void);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int textId);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);

static __inline__ int IsActiveSegment(int segment)
{
    return Lvl02Controller_GetActiveSegment__Fv() == segment;
}

void RobotNinja_UpdateType__FP8MobyType(MobyType *type)
{
    if (IsActiveSegment(1)) {
        unsigned int numActive = 0;
        unsigned int i;

        for (i = 0; i < type->numMobys; i++) {
            if ((type->mobys[i].flags & 1) && (type->mobys[i].mode == 0 || type->mobys[i].mode == 5)) {
                numActive++;
            }
        }
        if (numActive == 0) {
            if (g_skillPointTempData[0xD] > 0 && g_skillPointTempData[0xD] < 0x40) {
                HUD_oneLiner__FPCcUi(0, 0x765);
                GLOBAL_SetFlagBit__FUiUcUc(0x19, 0xFF, 0);
                g_skillPointTempData[0xD] = 0x40;
            }
        }
    }
}
