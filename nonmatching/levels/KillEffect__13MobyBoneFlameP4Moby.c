/* LEVEL7.REL 0x119C48, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x119C48 (24 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

struct Moby;

struct Effect {
    unsigned char reserved[0x2C];
    int active;
};

extern int D_L07_25C6F4;

void KillEffect__13MobyBoneFlameP4Moby(struct Effect *effect, struct Moby *object)
{
    effect->active = 0;
    --D_L07_25C6F4;
}
