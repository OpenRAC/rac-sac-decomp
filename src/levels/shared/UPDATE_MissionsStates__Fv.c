/* UPDATE_MissionsStates__Fv -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Every second frame updates the states of one mission type and, the first time
 * all missions of that type are completed, shows the help message for it.
 */

#define LAST_MISSION_TYPE 31

extern int D_L01_0024D648;
extern unsigned short D_L01_0024D646;
extern unsigned char D_L01_0024D634;
extern const char D_L01_00292B58[];
extern unsigned int MISSION_UpdateMissionStates__FUi(unsigned int type);
extern int GLOBAL_GetFlagBitU32__FUiUi(unsigned int id, unsigned int bit);
extern void GLOBAL_SetFlagBitU32__FUiUiUi(unsigned int id, unsigned int bit, unsigned int value);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

#define SHOW_HELP(text, id)                                       \
    do {                                                          \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0); \
    } while (0)
#define CLEAR_FLAG_BIT(flag, bit)                    \
    do {                                             \
        GLOBAL_SetFlagBitU32__FUiUiUi(flag, bit, 0); \
    } while (0)

static __inline__ void WrapIndex(unsigned short *index, unsigned int last)
{
    if (*index > last) {
        *index = 0;
    }
}

void UPDATE_MissionsStates__Fv(void)
{
    D_L01_0024D648 = 1 - D_L01_0024D648;
    if (D_L01_0024D648 != 0) {
        WrapIndex(&D_L01_0024D646, LAST_MISSION_TYPE);
        D_L01_0024D634 = MISSION_UpdateMissionStates__FUi(D_L01_0024D646 + 1);
        if (D_L01_0024D634 && GLOBAL_GetFlagBitU32__FUiUi(0x24, D_L01_0024D646)) {
            D_L01_0024D634 = 0;
            SHOW_HELP(D_L01_00292B58, -7);
            CLEAR_FLAG_BIT(0x24, D_L01_0024D646);
        }
        D_L01_0024D646++;
    }
}
