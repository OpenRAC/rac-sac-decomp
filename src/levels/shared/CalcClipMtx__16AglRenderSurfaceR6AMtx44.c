/* CalcClipMtx__16AglRenderSurfaceR6AMtx44 -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the clip matrix for the current render target from its field of
 * view, height, near and far distances and its flag byte.
 */

typedef struct AMtx44 AMtx44;

struct AglRenderTarget {
    char pad_00[0x31];
    unsigned char flag;     /* 0x31 */
    char pad_32[2];
    float fov;              /* 0x34 */
    float nearZ;            /* 0x38 */
    float farZ;             /* 0x3C */
    unsigned short width;   /* 0x40 */
    char pad_42[2];
    unsigned short height;  /* 0x44 */
};

extern struct AglRenderTarget *_12AglRenderMgr$s_pRenderTarget;
extern float tanf(float angle);
extern void CalcClipMtx__16AglRenderSurfaceR6AMtx44fffb(AMtx44 *m, float nearZ, float farZ, float scale, int flag);

void CalcClipMtx__16AglRenderSurfaceR6AMtx44(AMtx44 *m)
{
    struct AglRenderTarget *target = _12AglRenderMgr$s_pRenderTarget;
    float nearZ = target->nearZ;
    float farZ = target->farZ;
    float height = target->height;
    int flag = target->flag == 0;
    float halfFov = target->fov * 0.5f;

    CalcClipMtx__16AglRenderSurfaceR6AMtx44fffb(m, nearZ, farZ, height * 0.5f / tanf(halfFov), flag);
}
