/* GAMEMAP_ConstructCalibration__FP20tGAMEMAP_Calibration -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears a game-map calibration record and resets its valid flag.
 */

typedef struct tGAMEMAP_Calibration {
    char pad_00[0x24];
    unsigned char valid;    /* 0x24 */
    char pad_25[0x13];
} tGAMEMAP_Calibration;

extern void *memset(void *dst, int value, unsigned int size);

void GAMEMAP_ConstructCalibration__FP20tGAMEMAP_Calibration(tGAMEMAP_Calibration *cal)
{
    memset(cal, 0, sizeof(tGAMEMAP_Calibration));
    cal->valid = 0;
}
