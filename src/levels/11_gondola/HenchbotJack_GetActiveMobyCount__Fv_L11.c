/* HenchbotJack_GetActiveMobyCount__Fv -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the number of active mobys of the henchbot's type, or 0 when the
 * type is not loaded.
 */

typedef struct MobyType {
    char pad_00[0x4C];
    unsigned short activeCount;     /* 0x4C */
} MobyType;

extern MobyType *D_L11_00284950;

int HenchbotJack_GetActiveMobyCount__Fv(void)
{
    if (D_L11_00284950 != 0)
        return D_L11_00284950->activeCount;
    return 0;
}
