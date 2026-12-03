/* LEVEL9.REL 0x142AB0, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x142AB0 (24 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

struct Moby;

struct Effect {
    unsigned char reserved[0x6C];
    int active;
};

extern int D_L09_294EE4;

void KillEffect__15ArenaCartSiphonP4Moby(struct Effect *effect, struct Moby *object)
{
    effect->active = 0;
    --D_L09_294EE4;
}
