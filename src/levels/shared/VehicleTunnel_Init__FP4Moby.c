/* VehicleTunnel_Init__FP4Moby -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the tunnel is usable: its section, its entry trigger and its
 * curve must all be linked.
 */

typedef struct TunnelParams {
    void *section; /* 0x00 */
    void *enter;   /* 0x04 */
    void *curve;   /* 0x08 */
    void *stay;    /* 0x0C */
} TunnelParams;

typedef struct Moby {
    char pad_00[0x54];
    TunnelParams *params; /* 0x54 */
} Moby;

int VehicleTunnel_Init__FP4Moby(Moby *self)
{
    TunnelParams *params = self->params;

    if (params->section == 0)
        return 0;
    if (params->enter != 0)
        return params->curve != 0;
    return 0;
}
