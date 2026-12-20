/* KlunkGadetbot_InitType__FP8MobyType -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the firecracker builtin and stores the moby type pointer
 * passed in as the module's Klunk gadgetbot type.
 */

struct MobyType;

extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern struct MobyType *D_L30_0025D9B0;

void KlunkGadetbot_InitType__FP8MobyType(struct MobyType *type)
{
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(8);
    D_L30_0025D9B0 = type;
}
