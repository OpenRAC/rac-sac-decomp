/* sceDmaGetEnv -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the current DMA environment to the caller's structure.
 */

typedef struct {
    int w[5];
} sceDmaEnv;

extern sceDmaEnv D_FE_00251F78;

sceDmaEnv *sceDmaGetEnv(sceDmaEnv *env)
{
    *env = D_FE_00251F78;
    return env;
}
