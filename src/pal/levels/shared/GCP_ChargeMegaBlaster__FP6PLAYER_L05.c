/* GCP_ChargeMegaBlaster__FP6PLAYER -- 92 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Adds one frame of charge to the mega blaster while the held weapon is idle.
 * Returns 1 while it charges, 0 when it is full or the weapon is busy.
 */

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;            /* 0x46 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x3B4];
    Moby *weapon;                   /* 0x3B4 */
    char pad_3B8[0xAE4 - 0x3B8];
    float blasterCharge;            /* 0xAE4 */
} PLAYER;

int GCP_ChargeMegaBlaster__FP6PLAYER(PLAYER *self)
{
    if (self->weapon != 0 && self->weapon->phase != 0) {
        return 0;
    }
    self->blasterCharge += 1.0f / 125.0f;
    if (self->blasterCharge > 1.0f) {
        self->blasterCharge = 1.0f;
        return 0;
    }
    return 1;
}
