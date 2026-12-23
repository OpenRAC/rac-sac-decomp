/* NoStrafeZone_FixLinks__FP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the inner and outer trigger links of a no-strafe zone.
 */

typedef struct TriggerLink {
    int trigger;                /* 0x00 */
} TriggerLink;

typedef struct NoStrafeZoneParams {
    TriggerLink zones[4];       /* 0x00 */
    TriggerLink exclusions[4];  /* 0x10 */
} NoStrafeZoneParams;

typedef struct Moby {
    char pad_00[0x54];
    NoStrafeZoneParams *params; /* 0x54 */
} Moby;

extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(struct TriggerLink *link);

void NoStrafeZone_FixLinks__FP4Moby(Moby *moby)
{
    NoStrafeZoneParams *params = moby->params;
    unsigned int i;

    for (i = 0; i < 4; i++)
        MOBY_InitTriggerLink__FP11TriggerLink(&params->zones[i]);
    for (i = 0; i < 4; i++)
        MOBY_InitTriggerLink__FP11TriggerLink(&params->exclusions[i]);
}
