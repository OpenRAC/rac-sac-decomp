/* HoloMonocleMark_InitType__FP8MobyType -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the mark's material its texture and keeps the list of the type's mobys.
 */

struct Moby;

typedef struct MobyType {
    char pad_00[0xC];
    struct Moby *mobys;             /* 0x0C */
} MobyType;

typedef struct MaterialHandle {
    unsigned int id;
} MaterialHandle;
extern MaterialHandle g_holoMonocleMark_material;
extern int D_L01_0032570C;
extern struct Moby *D_L01_0026C178;
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);

void HoloMonocleMark_InitType__FP8MobyType(MobyType *type)
{
    g_holoMonocleMark_material.id = DRAW_SetMaterialTexHandle__FUii(g_holoMonocleMark_material.id, D_L01_0032570C);
    D_L01_0026C178 = type->mobys;
}
