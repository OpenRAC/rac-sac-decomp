/* GCS_WavePayloadCreate__FPC14GCS_WaveConfig -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates a 16-byte wave payload that holds the wave config and the
 * payload processing callback, and returns it.
 */

struct GCS_WaveConfig;
struct GCS_CurvePoint;

struct GCS_Payload {
    unsigned char pad_00[4];
    int field_04;                           /* 0x04 */
    void (*process_08)(struct GCS_Payload *payload, const struct GCS_CurvePoint *point);  /* 0x08 */
    const struct GCS_WaveConfig *config_0C; /* 0x0C */
};

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);
extern void GCS_WavePayloadProcess__FP11GCS_PayloadPC14GCS_CurvePoint(struct GCS_Payload *payload, const struct GCS_CurvePoint *point);

struct GCS_Payload *GCS_WavePayloadCreate__FPC14GCS_WaveConfig(const struct GCS_WaveConfig *config)
{
    struct GCS_Payload *payload = _Alloc__6ApeMemUi10ApeMemPooli(0x10, 0, 0x10);

    payload->config_0C = config;
    payload->process_08 = GCS_WavePayloadProcess__FP11GCS_PayloadPC14GCS_CurvePoint;
    payload->field_04 = 0;
    return payload;
}
