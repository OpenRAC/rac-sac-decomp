/* GCS_DisplayControlHelpPayloadCreate__Fi -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates a 12-byte display control help payload record, stores the
 * argument address plus four in it with the payload processing callback,
 * and returns the record.
 */

typedef struct GCSHelpPayload {
    char pad_00[4];             /* 0x00 */
    int field_04;               /* 0x04 */
    void *process;              /* 0x08 */
} GCSHelpPayload;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void GCS_DisplayControlHelpPayloadProcess__FP11GCS_PayloadPC14GCS_CurvePoint(void *payload, const void *point);

void *GCS_DisplayControlHelpPayloadCreate__Fi(int arg)
{
    GCSHelpPayload *payload = _Alloc__6ApeMemUi10ApeMemPooli(12, 0, 16);

    payload->field_04 = arg + 4;
    payload->process = GCS_DisplayControlHelpPayloadProcess__FP11GCS_PayloadPC14GCS_CurvePoint;
    return payload;
}
