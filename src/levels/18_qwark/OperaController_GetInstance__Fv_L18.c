/* OperaController_GetInstance__Fv -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the opera controller of the level, or null when its type is not
 * loaded.
 */

typedef struct MobyType {
    char pad_00[0xC];
    struct Moby *instance;          /* 0x0C */
} MobyType;

extern MobyType *D_L18_00214200;

struct Moby *OperaController_GetInstance__Fv(void)
{
    if (D_L18_00214200 != 0)
        return D_L18_00214200->instance;
    return 0;
}
