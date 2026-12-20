/* Wrench_StartWrenchThrow__FP4Moby -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a wrench throw on the moby once the owner's flag is clear and the
 * owner's timer word is zero; sets the started flag and returns 1 on success.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1C7618.c.
 */

typedef struct PLAYER PLAYER;

typedef struct WrenchOwner {
    PLAYER *f00;               /* 0x00 */
    char pad04[0xD8];       /* 0x04 */
    int fDC;                /* 0xDC */
} WrenchOwner;

typedef struct Moby {
    char pad00[0x46];       /* 0x00 */
    unsigned char f46;      /* 0x46 */
    char pad47[0x11];       /* 0x47 */
    WrenchOwner *f58;       /* 0x58 */
} Moby;

extern void FIRSTPERSON_SetShogun__FP6PLAYERb(PLAYER *player, int enabled);

int Wrench_StartWrenchThrow__FP4Moby(Moby *self)
{
    WrenchOwner *owner = self->f58;

    if (self->f46 != 0)
        return 0;
    if (owner->fDC != 0)
        return 0;
    FIRSTPERSON_SetShogun__FP6PLAYERb(owner->f00, 1);
    self->f46 = 1;
    return 1;
}
