/* GCS_LoopStartPayloadProcess__FP11GCS_PayloadPC14GCS_CurvePoint -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks the start of a loop: remembers the current place on the curve as the
 * loop point and sets the looping flag.
 */

typedef struct GCS_Payload GCS_Payload;
typedef struct GCS_CurvePoint GCS_CurvePoint;

typedef struct GCS_LoopPoint {
    int place;                      /* 0x00 */
    int unk_04;                     /* 0x04 */
} GCS_LoopPoint;

extern int D_L24_0035EE88;
extern GCS_LoopPoint g_loopPoint;
extern unsigned char g_looping;

void GCS_LoopStartPayloadProcess__FP11GCS_PayloadPC14GCS_CurvePoint(
    GCS_Payload *payload, const GCS_CurvePoint *point)
{
    g_loopPoint.place = D_L24_0035EE88;
    g_loopPoint.unk_04 = 0;
    g_looping = 1;
}
