/* Arena4SwarmTube_Use__FP4Moby -- 24 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 */

typedef struct Moby {
    char pad[0x45];
    unsigned char state;
    char pad70[0x70 - 0x46];
    float timer;
} Moby;

void Arena4SwarmTube_Use__FP4Moby(Moby *moby)
{
    moby->timer = 50.0f;
    moby->state = 1;
}
