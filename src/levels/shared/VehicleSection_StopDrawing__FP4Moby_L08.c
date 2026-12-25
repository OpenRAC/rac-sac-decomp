/* VehicleSection_StopDrawing__FP4Moby -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Switches a section off: hides its obstacles and the objects of every moby in its group.
 */

typedef struct SectionParams {
    char pad_00[0x0C];
    unsigned char group;        /* 0x0C */
} SectionParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x48 - 0x46];
    void *object;               /* 0x48 */
    char pad_4C[0x54 - 0x4C];
    SectionParams *params;      /* 0x54 */
    char pad_58[0x64 - 0x58];
    unsigned int flags;         /* 0x64 */
} Moby;

typedef struct MobyGroup {
    Moby **mobys;               /* 0x00 */
    int count;                  /* 0x04 */
    char pad_08[0x18 - 0x08];
} MobyGroup;

extern MobyGroup D_L08_003225F0[];
extern void VehicleObstacle_StopDrawing__Fi(int group);
extern void SetVisible__6ApeObjbT1(void *self, int visible, int recurse);

void VehicleSection_StopDrawing__FP4Moby(Moby *section)
{
    SectionParams *params = section->params;
    MobyGroup *group;
    Moby **moby;
    Moby **end;

    section->mode = 0;
    section->flags |= 0x20;
    VehicleObstacle_StopDrawing__Fi(params->group);

    group = &D_L08_003225F0[params->group];
    end = group->mobys + group->count;
    for (moby = group->mobys; moby != end; moby++) {
        if ((*moby)->object != 0) {
            SetVisible__6ApeObjbT1((*moby)->object, 0, 0);
        }
    }
}
