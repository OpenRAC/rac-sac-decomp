/* NinjaSpawner_InitType__FP8MobyType -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the spawning off and looks up the type of the ninjas to spawn.
 */

struct MobyType;

extern unsigned char D_L05_00203550;
extern struct MobyType *D_L05_00203548;
extern struct MobyType *MOBY_GetType__FUi(unsigned int id);

void NinjaSpawner_InitType__FP8MobyType(struct MobyType *type)
{
    D_L05_00203550 = 0;
    D_L05_00203548 = MOBY_GetType__FUi(0x3E24ECCB);
}
