/* PROJECTILE_TrackMobyType__FP8MobyType -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a moby type to the list of tracked projectile types.
 */

typedef struct MobyType MobyType;

extern unsigned int D_L01_0026D0C8;
extern MobyType *D_L01_003B3238[];

void PROJECTILE_TrackMobyType__FP8MobyType(MobyType *type)
{
    D_L01_003B3238[D_L01_0026D0C8++] = type;
}
