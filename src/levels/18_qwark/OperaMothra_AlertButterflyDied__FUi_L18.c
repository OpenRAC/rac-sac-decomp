/* OperaMothra_AlertButterflyDied__FUi -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a number of dead butterflies to the count of the mothra and clears its
 * timer when it is in mode 1.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x2A];
    float timer;                    /* 0x70 */
} Moby;

extern float D_L18_00214450;
extern Moby *D_L18_00214454;

void OperaMothra_AlertButterflyDied__FUi(unsigned int count)
{
    D_L18_00214450 += count;
    if (D_L18_00214454 != 0 && D_L18_00214454->mode == 1) {
        D_L18_00214454->timer = 0.0f;
    }
}
