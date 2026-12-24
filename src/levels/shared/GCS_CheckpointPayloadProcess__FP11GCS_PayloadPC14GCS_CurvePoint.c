/* GCS_CheckpointPayloadProcess__FP11GCS_PayloadPC14GCS_CurvePoint -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers the point of the curve that was reached as the checkpoint of the giant battle.
 */

struct GCS_Payload;

typedef struct GCS_CurvePoint {
    char pad_00[0x38];
} GCS_CurvePoint;

typedef struct GCS {
    int unk_00;
    const GCS_CurvePoint *points;           /* 0x04 */
    char pad_08[0x10];
    int checkpoint;                         /* 0x18 */
} GCS;

extern GCS g_gcs;

void GCS_CheckpointPayloadProcess__FP11GCS_PayloadPC14GCS_CurvePoint(struct GCS_Payload *payload, const GCS_CurvePoint *point)
{
    g_gcs.checkpoint = point - g_gcs.points;
}
