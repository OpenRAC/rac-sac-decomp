/* CrateTeleporter_SetPowerUp__FP4MobyT0 -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the managed entity table and, for the first entry whose info block
 * points at the given moby, replaces that pointer with the new moby and returns.
 *
 * Adapted from Size Matters src/levels/07_dreamtime/LEVEL_07_1981C0.c.
 */

struct Moby;

struct Info {
    struct Moby *moby;   /* 0x00 */
};

struct Ent {
    char pad_00[0x58];
    struct Info *info;   /* 0x58 */
    char pad_5C[0x24];   /* entry size 0x80 */
};

struct Mgr {
    char pad_00[0xC];
    struct Ent *ents;    /* 0x0C */
    char pad_10[0x2C];
    int count;           /* 0x3C */
};

extern struct Mgr *D_L01_0026D048;

void CrateTeleporter_SetPowerUp__FP4MobyT0(struct Moby *from, struct Moby *to)
{
    struct Mgr *mgr = D_L01_0026D048;
    struct Ent *ent;
    struct Ent *end;

    if (mgr != 0) {
        ent = mgr->ents;
        end = (struct Ent *)((char *)ent + (mgr->count << 7));
        for (; ent != end; ent++) {
            if (ent->info->moby == from) {
                ent->info->moby = to;
                return;
            }
        }
    }
}
