/* Lvl04GondolaHelpCtrl_Init__FP4Moby -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the two trigger links of the help controller and clears its two flags.
 */

typedef struct TriggerLink {
    int trigger;                    /* 0x00 */
} TriggerLink;

typedef struct HelpParams {
    TriggerLink first;              /* 0x00 */
    TriggerLink second;             /* 0x04 */
    unsigned char field_08;         /* 0x08 */
    unsigned char field_09;         /* 0x09 */
} HelpParams;

typedef struct Moby {
    char pad_00[0x54];
    HelpParams *params;             /* 0x54 */
} Moby;

extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(struct TriggerLink *link);

int Lvl04GondolaHelpCtrl_Init__FP4Moby(Moby *self)
{
    HelpParams *params = self->params;

    if (MOBY_InitTriggerLink__FP11TriggerLink(&params->first)
        && MOBY_InitTriggerLink__FP11TriggerLink(&params->second)) {
        params->field_08 = 0;
        params->field_09 = 0;
        return 1;
    }
    return 0;
}
