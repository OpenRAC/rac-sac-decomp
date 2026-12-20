/* GCS_LoopStartCheckpointPayloadCreate__Fv -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates a 12-byte checkpoint payload tagged kind 7 and binds the loop-start
 * payload processor to it.
 */

struct GCS_Payload {
    char pad_00[4];                                 /* 0x00 */
    int kind;                                       /* 0x04 */
    void (*process)(void *payload, void *point);    /* 0x08 */
};

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void GCS_LoopStartPayloadProcess__FP11GCS_PayloadPC14GCS_CurvePoint(void *payload, void *point);

struct GCS_Payload *GCS_LoopStartCheckpointPayloadCreate__Fv(void)
{
    struct GCS_Payload *p = _Alloc__6ApeMemUi10ApeMemPooli(12, 0, 16);

    p->kind = 7;
    p->process = GCS_LoopStartPayloadProcess__FP11GCS_PayloadPC14GCS_CurvePoint;
    return p;
}
