/* GCSUTIL_RemovePayload__FP14GCS_CurvePointP11GCS_Payload -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unlinks a payload from the list of a curve point. The payload must be in the
 * list: otherwise the search stops at the end of the list and the function
 * writes through a null pointer, as the retail code does.
 */

typedef struct GCS_Payload {
    struct GCS_Payload *next; /* 0x00 */
} GCS_Payload;

typedef struct GCS_CurvePoint {
    char pad_00[0x34];
    GCS_Payload *payloads; /* 0x34 */
} GCS_CurvePoint;

void GCSUTIL_RemovePayload__FP14GCS_CurvePointP11GCS_Payload(GCS_CurvePoint *point, GCS_Payload *payload)
{
    if (point->payloads == payload) {
        point->payloads = payload->next;
    } else {
        GCS_Payload *current = point->payloads;
        GCS_Payload *next = payload->next;

        while (current != 0 && current->next != payload) {
            current = current->next;
        }
        current->next = next;
    }
    payload->next = 0;
}
