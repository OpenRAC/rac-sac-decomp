/* KudzuTentacleScene_HasPlayed__Fv -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the tentacle scene exists and its lowest flag has been cleared.
 */

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags; /* 0x64 */
} Moby;

extern Moby *D_L23_0020C594;

int KudzuTentacleScene_HasPlayed__Fv(void)
{
    if (D_L23_0020C594 != 0) {
        return !(unsigned char)(D_L23_0020C594->flags & 1);
    }
    return 0;
}
