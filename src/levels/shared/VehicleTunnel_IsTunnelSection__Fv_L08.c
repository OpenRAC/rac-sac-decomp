/* VehicleTunnel_IsTunnelSection__Fv -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the current section is the one linked by any of the tunnel
 * objects of the level.
 */

typedef struct TunnelParams {
    void *section; /* 0x00 */
} TunnelParams;

typedef struct Moby {
    char pad_00[0x54];
    TunnelParams *params; /* 0x54 */
    char pad_58[0x28];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys; /* 0x0C */
    char pad_10[0x2C];
    unsigned int count; /* 0x3C */
} MobyType;

extern void *g_vsPCurrentSection;

extern MobyType *MOBY_GetType__FUi(unsigned int id);

int VehicleTunnel_IsTunnelSection__Fv(void)
{
    MobyType *type = MOBY_GetType__FUi(0x1BA63BD5);
    unsigned int i;

    for (i = 0; i < type->count; i++) {
        if (g_vsPCurrentSection == type->mobys[i].params->section)
            return 1;
    }
    return 0;
}
