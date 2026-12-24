/* Lvl04BarrelHolder_FixLinks__FP4Moby -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links to the curve and the trigger of each of the six barrels.
 */

typedef struct CurveLink {
    int curve;                      /* 0x00 */
} CurveLink;

typedef struct TriggerLink {
    int trigger;                    /* 0x00 */
} TriggerLink;

typedef struct BarrelHolderParams {
    CurveLink curves[6];            /* 0x00 */
    TriggerLink triggers[6];        /* 0x18 */
} BarrelHolderParams;

typedef struct Moby {
    char pad_00[0x54];
    BarrelHolderParams *params;     /* 0x54 */
} Moby;

extern unsigned int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);

void Lvl04BarrelHolder_FixLinks__FP4Moby(Moby *self)
{
    BarrelHolderParams *params = self->params;
    unsigned int i;

    for (i = 0; i < 6; i++) {
        MOBY_InitCurveLink__FP9CurveLink(&params->curves[i]);
        MOBY_InitTriggerLink__FP11TriggerLink(&params->triggers[i]);
    }
}
