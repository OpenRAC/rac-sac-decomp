/* CasinoTourist_SetClothing__FP4Moby -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes 0 for groups 1 to 3 of the tourist's model to the group visibility
 * mask, then 1 for one of them picked at random.
 */

typedef struct Moby {
    char pad_00[0x74];
    unsigned short groupMask;               /* 0x74 */
} Moby;

extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int flag);
extern int rand(void);

void CasinoTourist_SetClothing__FP4Moby(Moby *self)
{
    int i;

    for (i = 1; i < 4; i++)
        MOBY_SetGroupVisibilityMask__FPUsUcb(&self->groupMask, i, 0);
    MOBY_SetGroupVisibilityMask__FPUsUcb(&self->groupMask, rand() % 3 + 1, 1);
}
