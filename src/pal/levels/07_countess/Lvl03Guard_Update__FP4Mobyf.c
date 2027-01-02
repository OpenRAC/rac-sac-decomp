/* Lvl03Guard_Update__FP4Mobyf -- 220 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * When the player enters the guard's trigger, fades the screen out; once it is dark,
 * plays the movie, or skips it if the area's flag is already set, and turns the
 * guard off.
 */

struct Trigger;
struct AglMovie;

typedef struct GuardParams {
    struct Trigger *trigger;        /* 0x00 */
} GuardParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    GuardParams *params;            /* 0x54 */
    char pad_58[0xC];
    unsigned int flags;             /* 0x64 */
} Moby;

extern int G_levelId;

extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const struct Trigger *trigger);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char alpha, unsigned char layer,
    unsigned char frames, int force);
extern int FADEOVERLAY_IsAtFinalUpAlpha__Fv(void);
extern unsigned int GLOBAL_GetFlagBitU16__FUiUc(unsigned int flag, unsigned char bit);
extern struct AglMovie *VID_MovieRequest__FUibPFPv_vPviT1(unsigned int movie, unsigned char loop,
    void (*done)(void *), void *data, int priority, unsigned char skippable);
extern void Lvl03Guard_MovieFinishedCB__FPv(void *arg);

/* Three levels make an area; the first level stands alone. */
static __inline__ int GetArea(int level)
{
    return level != 0 ? (level - 1) / 3 + 1 : 0;
}

/* Reads a bit of the flags of the level's area. */
static __inline__ unsigned int GetAreaFlag(int level, unsigned int bit)
{
    return GLOBAL_GetFlagBitU16__FUiUc((GetArea(level) - 1) * 2, bit);
}

void Lvl03Guard_Update__FP4Mobyf(Moby *self, float dt)
{
    GuardParams *params = self->params;

    if (self->mode == 0) {
        if (GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->trigger)) {
            FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 0x20, 0x20, 2, 0);
            if (FADEOVERLAY_IsAtFinalUpAlpha__Fv()) {
                if (!GetAreaFlag(G_levelId, 0)) {
                    VID_MovieRequest__FUibPFPv_vPviT1(0, 0, Lvl03Guard_MovieFinishedCB__FPv, 0, 0, 1);
                } else {
                    Lvl03Guard_MovieFinishedCB__FPv(0);
                }
                self->flags |= 0x10;
            }
        }
    }
}
