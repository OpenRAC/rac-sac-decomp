/* Lvl08Satellite_IsAlive__Fv -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the satellite exists and has not been destroyed yet.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
} Moby;

extern Moby *D_L23_0020C744;

int Lvl08Satellite_IsAlive__Fv(void)
{
    if (D_L23_0020C744 != 0) {
        return D_L23_0020C744->mode == 0;
    }
    return 0;
}
