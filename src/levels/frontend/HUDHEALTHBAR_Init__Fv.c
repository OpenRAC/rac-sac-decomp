/* HUDHEALTHBAR_Init__Fv -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks all eight health bars as unused and makes them fully transparent.
 */

typedef struct {
    char pad_00[0x14];
    float alpha;            /* 0x14 */
    char pad_18[4];
    unsigned char used;     /* 0x1C */
    char pad_1D[3];
} HealthBar;                /* 0x20 */

extern HealthBar D_FE_001BEB38[8];

void HUDHEALTHBAR_Init__Fv(void)
{
    unsigned int i;

    for (i = 0; i < 8; i++) {
        D_FE_001BEB38[i].used = 0;
        D_FE_001BEB38[i].alpha = 0.0f;
    }
}
