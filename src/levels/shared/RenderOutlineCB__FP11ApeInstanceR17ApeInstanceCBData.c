/* RenderOutlineCB__FP11ApeInstanceR17ApeInstanceCBData -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the highlight outline for an instance's geometry using the red highlight color.
 */

struct ApeInstance;
struct ApeGeomInstance;
struct AglTopologyRenderParams;

struct ApeRGBA {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
};

struct AVec3 {
    float x;
    float y;
    float z;
};

struct ApeInstanceCBData {
    unsigned char pad_00[0x08];                 /* 0x00 */
    struct AglTopologyRenderParams *params;     /* 0x08 */
};

extern void *ApeBaseObjCast__H1Z15ApeGeomInstance_Pv15ApeEBaseObjType_PX01(struct ApeInstance *p, int type);
extern void RenderHiLite__15ApeGeomInstanceR23AglTopologyRenderParamsQ215ApeGeomInstance13ApeHiLiteTypeRC7ApeRGBARC5AVec3(
    void *geom, struct AglTopologyRenderParams *params, int hiLiteType,
    const struct ApeRGBA *color, const struct AVec3 *scale);
extern struct ApeRGBA _12ApeRGBAConst$RED;

void RenderOutlineCB__FP11ApeInstanceR17ApeInstanceCBData(struct ApeInstance *self, struct ApeInstanceCBData *cb)
{
    struct AVec3 scale;
    struct ApeRGBA color;
    void *geom;

    geom = ApeBaseObjCast__H1Z15ApeGeomInstance_Pv15ApeEBaseObjType_PX01(self, 6);
    scale.x = 1.01f;
    scale.y = 1.01f;
    scale.z = 1.01f;
    color = _12ApeRGBAConst$RED;
    RenderHiLite__15ApeGeomInstanceR23AglTopologyRenderParamsQ215ApeGeomInstance13ApeHiLiteTypeRC7ApeRGBARC5AVec3(
        geom, cb->params, 0, &color, &scale);
}
