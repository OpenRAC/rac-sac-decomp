/* Elevator_FixLinks__FP4Moby -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of the elevator to its path and its two triggers, and
 * places it at the start of the path.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
    char pad_40[0x14];
    struct ElevatorParams *params;          /* 0x54 */
} Moby;

typedef struct Curve {
    int field_00;
    VEC4 *points;                           /* 0x04 */
} Curve;

typedef struct CurveLink {
    Curve *curve;                           /* 0x00 */
} CurveLink;

typedef struct TriggerLink {
    int trigger;                            /* 0x00 */
} TriggerLink;

typedef struct ElevatorParams {
    CurveLink path;                         /* 0x00 */
    TriggerLink endTrigger;                 /* 0x04 */
    TriggerLink startTrigger;               /* 0x08 */
} ElevatorParams;

extern unsigned int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);

static __inline__ void CopyPosition(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Elevator_FixLinks__FP4Moby(Moby *moby)
{
    ElevatorParams *params = moby->params;

    MOBY_InitCurveLink__FP9CurveLink(&params->path);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->endTrigger);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->startTrigger);
    CopyPosition(&moby->pos, &params->path.curve->points[0]);
}
