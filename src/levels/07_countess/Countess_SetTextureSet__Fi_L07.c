/* Countess_SetTextureSet__Fi -- 24 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Selects the texture set of the Countess, when she exists.
 */

typedef struct Moby {
    char pad_00[0x47];
    unsigned char textureSet;       /* 0x47 */
} Moby;

extern Moby *D_L07_0025AF5C;

void Countess_SetTextureSet__Fi(int set)
{
    if (D_L07_0025AF5C != 0)
        D_L07_0025AF5C->textureSet = set;
}
