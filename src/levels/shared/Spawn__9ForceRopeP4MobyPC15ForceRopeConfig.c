/* Spawn__9ForceRopeP4MobyPC15ForceRopeConfig -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the spawn moby and config, then calls the spawn hook through the
 * vtable pointed to by self (offset 0x08), with the sub-object at self plus
 * the vtable's 16-bit offset as the receiver.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/10_quodrona/LEVEL_10_174150.c.
 */

struct ForceRope;
struct Moby;
struct ForceRopeConfig;

typedef int (*ForceRopeSpawnHook)(char *sub, struct Moby *moby);

struct ForceRopeVt {
    char pad_00[0x18];
    short off_18;               /* 0x18 */
    short pad_1a;               /* 0x1A */
    ForceRopeSpawnHook fn_1c;   /* 0x1C */
};

struct ForceRope {
    char pad_00[0x8];
    struct ForceRopeVt *vt_08;          /* 0x08 */
    const struct ForceRopeConfig *config_0c;                      /* 0x0C */
    char pad_10[0x8];
    struct Moby *moby_18;                        /* 0x18 */
};

int Spawn__9ForceRopeP4MobyPC15ForceRopeConfig(struct ForceRope *self, struct Moby *moby, const struct ForceRopeConfig *config)
{
    struct ForceRopeVt *vt;

    self->config_0c = config;
    self->moby_18 = moby;
    vt = self->vt_08;
    return vt->fn_1c((char *) self + vt->off_18, moby);
}
