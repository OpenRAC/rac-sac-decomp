/* HOOKSHOT_AirShot__FP7RATCHETP4Moby -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts an air shot for the hookshot: on the first call it fires the hypershot,
 * points the attached moby's update hook at the hookshot particle updater, and
 * records the owner and the shot value.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_065BB0.c.
 */
extern void Hypershot_Fire__FP4Moby(void *moby);
extern void HOOKSHOT_UpdateParticles__FP4Moby(void *moby);

unsigned int HOOKSHOT_AirShot__FP7RATCHETP4Moby(unsigned char *self, void *moby)
{
    if (*(unsigned short *)(self + 0xABA) != 999) {
        *(unsigned short *)(self + 0xABA) = 999;
        if (self[0xC3C] == 0) {
            Hypershot_Fire__FP4Moby(*(void **)(self + 0x3B4));
            self[0xC3C] = 1;
        }
        *(void (**)(void *))(*(char **)(*(char **)(self + 0x3B4) + 0x48) + 0xB0) = HOOKSHOT_UpdateParticles__FP4Moby;
        *(unsigned char **)(*(char **)(*(char **)(self + 0x3B4) + 0x48) + 0xB8) = self;
        *(void **)(self + 0xC00) = moby;
        *(unsigned int *)(self + 0xC08) = 0;
        *(unsigned int *)(self + 0xC04) = 0;
    }
    return 0;
}
