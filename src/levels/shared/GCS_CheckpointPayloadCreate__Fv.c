/* GCS_CheckpointPayloadCreate__Fv -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates a 12-byte payload handler of kind 3 and installs its process callback.
 */

struct GCS_PayloadHandler {
    char pad_00[4];                                       /* 0x00 */
    int kind;                                             /* 0x04 */
    void (*process)(void *payload, void *point);          /* 0x08 */
};

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void GCS_CheckpointPayloadProcess__FP11GCS_PayloadPC14GCS_CurvePoint(void *payload, void *point);

struct GCS_PayloadHandler *GCS_CheckpointPayloadCreate__Fv(void)
{
    struct GCS_PayloadHandler *handler;

    handler = _Alloc__6ApeMemUi10ApeMemPooli(12, 0, 16);
    handler->kind = 3;
    handler->process = GCS_CheckpointPayloadProcess__FP11GCS_PayloadPC14GCS_CurvePoint;
    return handler;
}
