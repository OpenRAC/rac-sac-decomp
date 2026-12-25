/* VehicleSectionEnder_Init__FP4Moby -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the section ender and tells whether its section and its trigger are both set.
 */

struct Trigger;

typedef struct EnderParams {
    struct Moby *section;       /* 0x00 */
    struct Trigger *trigger;    /* 0x04 */
} EnderParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x54 - 0x46];
    struct EnderParams *params;          /* 0x54 */
} Moby;

int VehicleSectionEnder_Init__FP4Moby(Moby *moby)
{
    EnderParams *params = moby->params;

    moby->mode = 0;
    if (params->trigger == 0) {
        return 0;
    }
    return params->section != 0;
}
