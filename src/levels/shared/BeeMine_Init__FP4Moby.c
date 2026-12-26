/* BeeMine_Init__FP4Moby -- 24 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 */

typedef struct BeeMineVars {
    unsigned char pad[0x58];
    int buzzSound;
} BeeMineVars;

typedef struct Moby {
    unsigned char pad[0x58];
    BeeMineVars *vars;
} Moby;

extern int G_invalidSoundHandle;

int BeeMine_Init__FP4Moby(Moby *moby)
{
    BeeMineVars *vars;

    vars = moby->vars;
    vars->buzzSound = G_invalidSoundHandle;
    return 1;
}
