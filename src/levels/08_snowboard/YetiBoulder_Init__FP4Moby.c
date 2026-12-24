/* YetiBoulder_Init__FP4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the boulder at rest, gives it its joint callback and registers it with the track.
 */

typedef struct Moby Moby;

typedef struct MobySub {
    char pad_00[0xB4];
    void (*modifyJoints)(Moby *moby);       /* 0xB4 */
} MobySub;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x02];
    MobySub *sub;                           /* 0x48 */
    char pad_4C[0x18];
    unsigned int flags;                     /* 0x64 */
};

extern void YetiBoulder_ModifyJointsCallback__FP4Moby(Moby *moby);
extern void VehicleSection_RegisterDynamicMoby__FP4Moby(Moby *moby);

int YetiBoulder_Init__FP4Moby(Moby *self)
{
    self->mode = 0;
    self->flags |= 0x40000;
    self->sub->modifyJoints = YetiBoulder_ModifyJointsCallback__FP4Moby;
    VehicleSection_RegisterDynamicMoby__FP4Moby(self);
    return 1;
}
