/* PirateGun_InitType__FP8MobyType -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers the moby type of the pirate gunner, sets a level flag while a
 * global flag bit is still clear, and prepares the shared pirate assets.
 */

struct MobyType;

extern struct MobyType *D_L23_0020C75C;
extern unsigned char D_L23_002AFE2C;

extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);
extern void PirateShared_Init__Fv(void);

void PirateGun_InitType__FP8MobyType(struct MobyType *type)
{
    if (!GLOBAL_GetFlagBit__FUiUc(0x1D, 7)) {
        D_L23_002AFE2C = 1;
    }
    D_L23_0020C75C = type;
    PirateShared_Init__Fv();
}
