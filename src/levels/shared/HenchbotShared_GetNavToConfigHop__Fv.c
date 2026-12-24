/* HenchbotShared_GetNavToConfigHop__Fv -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the shared hop configuration, filling in its table pointer on the
 * first call.
 */

typedef struct NavToConfig {
    int field_00;                           /* 0x00 */
    void *hopTable;                         /* 0x04 */
} NavToConfig;

extern NavToConfig D_L04_003D1B38;
extern char D_L04_0028B580[];

NavToConfig *HenchbotShared_GetNavToConfigHop__Fv(void)
{
    if (D_L04_003D1B38.hopTable == 0)
        D_L04_003D1B38.hopTable = D_L04_0028B580;
    return &D_L04_003D1B38;
}
