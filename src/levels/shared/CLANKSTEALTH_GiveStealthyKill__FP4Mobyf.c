/* CLANKSTEALTH_GiveStealthyKill__FP4Mobyf -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Records an enemy in the list of stealthy kills, while a stealth segment runs
 * and the list has room.
 */

struct Moby;

extern unsigned char D_L01_0026B5E9;
extern unsigned int D_L01_0026B5E0;
extern struct Moby *D_L01_0026B520[0x30];

/* Remembers an enemy that was taken out unseen. */
static __inline__ void AddKill(struct Moby *moby)
{
    unsigned int count = D_L01_0026B5E0;

    if (count < 0x30) {
        D_L01_0026B5E0 = count + 1;
        D_L01_0026B520[count] = moby;
    }
}

void CLANKSTEALTH_GiveStealthyKill__FP4Mobyf(struct Moby *moby, float amount)
{
    if (D_L01_0026B5E9) {
        AddKill(moby);
    }
}
