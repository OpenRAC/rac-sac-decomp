/* VehicleSection_ValidCreatePos__FPC4VEC3 -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether something may be created at a position: it must lie outside the triggers
 * of the current section, if the section has any.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

struct SectionParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x54 - 0x46];
    struct SectionParams *params;          /* 0x54 */
} Moby;

typedef struct SectionParams {
    char pad_00[8];
    Moby *triggers;             /* 0x08 */
} SectionParams;

extern Moby *g_vsPCurrentSection;
extern int TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(const Moby *triggers, const VEC3 *pos);

int VehicleSection_ValidCreatePos__FPC4VEC3(const VEC3 *pos)
{
    Moby *triggers = g_vsPCurrentSection->params->triggers;

    if (triggers == 0) {
        return 1;
    }
    return !TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(triggers, pos);
}
