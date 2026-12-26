/* Render__21AglStencilShadowsBaseP15AglShadowCasterRC23AglTopologyRenderParamsRC5AVec3bf -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues a shadow caster for this frame with its transform, light direction and shadow
 * length; warns when the queue is full.
 */

#define MAX_SHADOW_CASTERS 32

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AMtx {
    u128 row[4];                    /* 0x00 */
} AMtx;

typedef struct AVec3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} __attribute__((aligned(16))) AVec3;

typedef struct AglShadowCaster AglShadowCaster;

typedef struct AglTopologyRenderParams {
    AMtx localToWorld;              /* 0x00 */
    char pad_40[0x10];
    int field_50;                   /* 0x50 */
    char pad_54[4];
    unsigned char field_58;         /* 0x58 */
} AglTopologyRenderParams;

typedef struct AglShadowRenderingElem {
    AMtx localToWorld;              /* 0x00 */
    AVec3 direction;                /* 0x40 */
    float length;                   /* 0x50 */
    AglShadowCaster *caster;        /* 0x54 */
    int field_58;                   /* 0x58 */
    unsigned char field_5C;         /* 0x5C */
    unsigned char field_5D;         /* 0x5D */
} AglShadowRenderingElem;

extern unsigned short _21AglStencilShadowsBase$s_numOfRenderingShadowCasters;
extern AglShadowRenderingElem _21AglStencilShadowsBase$s_shadowRenderingQueue[];
extern const char D_FE_00129AA8[];  /* "Too many shadow casters in this frame.\n" */

extern void Warn__6ApeLogPCce(const char *format, ...);
extern AMtx *Normalize__4AMtx(AMtx *self);

static __inline__ void CopyMatrix(AMtx *out, const AMtx *in)
{
    u128 r0 = in->row[0];
    u128 r1 = in->row[1];
    u128 r2 = in->row[2];
    u128 r3 = in->row[3];

    out->row[0] = r0;
    out->row[1] = r1;
    out->row[2] = r2;
    out->row[3] = r3;
}

static __inline__ void SetVector(AVec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

void Render__21AglStencilShadowsBaseP15AglShadowCasterRC23AglTopologyRenderParamsRC5AVec3bf(
    AglShadowCaster *caster, const AglTopologyRenderParams *params, const AVec3 *direction,
    int flag, float length)
{
    AglShadowRenderingElem *elem;

    if (_21AglStencilShadowsBase$s_numOfRenderingShadowCasters >= MAX_SHADOW_CASTERS) {
        Warn__6ApeLogPCce(D_FE_00129AA8);
        return;
    }
    elem = &_21AglStencilShadowsBase$s_shadowRenderingQueue[
        _21AglStencilShadowsBase$s_numOfRenderingShadowCasters++];
    elem->caster = caster;
    CopyMatrix(&elem->localToWorld, &params->localToWorld);
    Normalize__4AMtx(&elem->localToWorld);
    elem->length = length;
    SetVector(&elem->direction, direction->x, direction->y, direction->z);
    elem->field_5C = params->field_58;
    elem->field_58 = params->field_50;
    elem->field_5D = flag;
}
