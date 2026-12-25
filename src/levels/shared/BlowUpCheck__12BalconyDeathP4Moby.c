/* BlowUpCheck__12BalconyDeathP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the moby up once its death animation is over and moves on to the next
 * phase.
 */

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;                    /* 0x46 */
} Moby;

struct BalconyDeath;

typedef struct BalconyDeathVtbl {
    char pad_00[0x80];
    short blowUpDelta;                      /* 0x80 */
    short blowUpIndex;
    void (*blowUp)(void *self, Moby *moby); /* 0x84 */
} BalconyDeathVtbl;

typedef struct BalconyDeath {
    char pad_00[8];
    BalconyDeathVtbl *vtbl;                 /* 0x08 */
} BalconyDeath;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);

void BlowUpCheck__12BalconyDeathP4Moby(BalconyDeath *self, Moby *moby)
{
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        self->vtbl->blowUp((char *)self + self->vtbl->blowUpDelta, moby);
        moby->phase = 2;
    }
}
