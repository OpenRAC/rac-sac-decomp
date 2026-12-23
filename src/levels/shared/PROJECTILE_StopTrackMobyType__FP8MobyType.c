/* PROJECTILE_StopTrackMobyType__FP8MobyType -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes a moby type from the list of tracked types by moving the last entry
 * into its place.
 */

typedef struct MobyType MobyType;

extern unsigned int D_L01_0026D0C8;
extern MobyType *D_L01_003B3238[];

void PROJECTILE_StopTrackMobyType__FP8MobyType(MobyType *type)
{
    unsigned int i;
    unsigned int last = D_L01_0026D0C8 - 1;

    for (i = 0; i < D_L01_0026D0C8; i++) {
        if (D_L01_003B3238[i] == type) {
            if (i == last) {
                D_L01_003B3238[i] = 0;
            } else {
                D_L01_003B3238[i] = D_L01_003B3238[last];
            }
            return;
        }
    }
}
