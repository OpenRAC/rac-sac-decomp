/* NefariousBomb_GetChargePercent__FP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Tells how far the bomb is charged, from zero to one.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x2A];
    float chargeTime;                       /* 0x70 */
} Moby;

float NefariousBomb_GetChargePercent__FP4Moby(Moby *moby)
{
    if (moby->mode == 2) {
        return moby->chargeTime / 12.0f;
    } else if (moby->mode == 3) {
        return 1.0f;
    } else {
        return 0.0f;
    }
}
