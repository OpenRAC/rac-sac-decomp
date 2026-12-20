/* Init__17FireProjectileLOSPC23FireProjectileLOSConfig -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises the fire-projectile line-of-sight object: runs the basic fire-projectile
 * initialiser with no state block, then stores the flag word 0x80000001 at offset 0x14.
 *
 * Adapted from rac-sac-decomp src/levels/18_qwark/Init__9OperaSpewPC15OperaSpewConfig.c.
 */
extern void Init__19BasicFireProjectilePC25BasicFireProjectileConfigP5State(void *, void *, int);

void Init__17FireProjectileLOSPC23FireProjectileLOSConfig(unsigned char *self, void *config)
{
    Init__19BasicFireProjectilePC25BasicFireProjectileConfigP5State(self, config, 0);
    *(unsigned int *)(self + 0x14) = 0x80000001;
}
