/* LEVEL_Update__Fv -- 412 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Collects the visibility bits of every region that contains the check position,
 * applies the pending clear and set masks, then offers the level's help message
 * once on the two levels that have it.
 */

struct Trigger;
struct VEC3;

typedef struct {
    struct Trigger *trigger;            /* 0x00 */
    unsigned char pad_04[4];
    unsigned long value;                /* 0x08 */
} LEVEL_RegionRec;

extern LEVEL_RegionRec D_L01_0024D230[32];
extern unsigned int D_L01_0024D430;
extern unsigned long D_L01_0024D438;
extern unsigned long D_L01_0024D440;
extern unsigned char D_L01_0024D448;
extern unsigned char D_L01_0024D450;
extern int G_levelId;

extern const struct VEC3 *LEVEL_GetZoneCheckPos__Fv(void);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const struct Trigger *trigger, const struct VEC3 *point);
extern void LEVEL_SetVisMask__FUl(unsigned long mask);
extern unsigned char GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern char *GetHelpStr__Fi(int id);
extern char *GetStr__Fi(int id);
extern void HUDDIAG_Show__FUiPcN21(unsigned int type, char *text, char *title, char *extra);
extern int HUDDIAG_GetLastInput__Fv(void);

void LEVEL_Update__Fv(void)
{
    unsigned long mask = 0;
    const struct VEC3 *pos = LEVEL_GetZoneCheckPos__Fv();
    unsigned int i;

    if (D_L01_0024D450) {
        for (i = 0; i < D_L01_0024D430; i++) {
            if (D_L01_0024D230[i].trigger != 0
                && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(D_L01_0024D230[i].trigger, pos)) {
                mask |= D_L01_0024D230[i].value;
            }
        }
    }
    mask &= ~D_L01_0024D438;
    mask |= D_L01_0024D440;
    if (mask != 0) {
        LEVEL_SetVisMask__FUl(mask);
    }
    D_L01_0024D438 = 0;
    D_L01_0024D440 = 0;
    if (!GLOBAL_GetFlag__FUiUc(0xCA, 0xFF) && !D_L01_0024D448) {
        if ((G_levelId == 4 && GLOBAL_GetFlag__FUiUc(0xA9, 0xFF) == 1) || G_levelId == 19) {
            char *help;

            CONTROLLER_SetActiveContext__FUi(0x200);
            help = GetHelpStr__Fi(-0xB7);
            HUDDIAG_Show__FUiPcN21(1, help, GetStr__Fi(0x71F), 0);
            if (HUDDIAG_GetLastInput__Fv() == 1) {
                D_L01_0024D448 = 1;
                CONTROLLER_SetActiveContext__FUi(2);
            }
        }
    }
}
