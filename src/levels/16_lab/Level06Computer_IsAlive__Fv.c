/* Level06Computer_IsAlive__Fv -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the lab computer exists and is still in its first mode.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
} Moby;

extern Moby *D_L16_00276D44;

int Level06Computer_IsAlive__Fv(void)
{
    if (D_L16_00276D44 != 0)
        return D_L16_00276D44->mode == 0;
    return 0;
}
