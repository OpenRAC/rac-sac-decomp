/* SnowboardHelpController_IsInBigAir__FPC4VEC3 -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a position lies in the big air trigger while the player is in
 * the section that contains it.
 */

typedef struct SnowboardHelpParams {
    char pad_00[0xC];
    void *bigAirSection;            /* 0x0C */
    void *bigAirTrigger;            /* 0x10 */
} SnowboardHelpParams;

typedef struct Moby {
    char pad_00[0x54];
    SnowboardHelpParams *params;    /* 0x54 */
} Moby;

extern Moby *D_L08_001F0590;
extern void *g_vsPCurrentSection;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);

typedef struct Bool {
    unsigned char value;
} Bool;

Bool SnowboardHelpController_IsInBigAir__FPC4VEC3(const void *pos)
{
    SnowboardHelpParams *params = D_L08_001F0590->params;
    Bool inside;

    inside.value = g_vsPCurrentSection == params->bigAirSection
        && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->bigAirTrigger, pos);
    return inside;
}
