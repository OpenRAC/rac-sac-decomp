/* GCS_LoopEndPayloadProcess__FP11GCS_PayloadPC14GCS_CurvePoint -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends the curve back to the loop point while mega rocks remain, otherwise
 * ends the loop.
 */

typedef struct GCS_CurvePosition {
    unsigned char bytes[8];
} GCS_CurvePosition;

extern int GCSMEGAROCK_GetActiveCount__Fv(void);
extern GCS_CurvePosition D_L24_0035EE88;
extern GCS_CurvePosition g_loopPoint;
extern unsigned char g_looping;

void GCS_LoopEndPayloadProcess__FP11GCS_PayloadPC14GCS_CurvePoint(void *payload, const void *point)
{
    if (GCSMEGAROCK_GetActiveCount__Fv() == 0) {
        g_looping = 0;
    } else {
        D_L24_0035EE88 = g_loopPoint;
    }
}
