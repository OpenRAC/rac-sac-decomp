/* UnProjectPoint__19AglRenderTargetBaseR5AVec3RC5AVec2 -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts a screen point on the near clip plane back to a world position.
 */

typedef struct AVec2 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
} AVec2;

typedef struct AVec3 AVec3;

typedef struct AVec4 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float w;                    /* 0x0C */
} __attribute__((aligned(16))) AVec4;

typedef struct AglRenderTargetBase {
    char pad_00[0x38];
    float nearZ;                /* 0x38 */
} AglRenderTargetBase;

extern void UnProjectPoint__19AglRenderTargetBaseR5AVec3RC5AVec4(AglRenderTargetBase *self, AVec3 *out, const AVec4 *point);

static __inline__ void SetVec4(AVec4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

void UnProjectPoint__19AglRenderTargetBaseR5AVec3RC5AVec2(AglRenderTargetBase *self, AVec3 *out, const AVec2 *point)
{
    AVec4 p;

    SetVec4(&p, point->x, point->y, 0.0f, self->nearZ);
    UnProjectPoint__19AglRenderTargetBaseR5AVec3RC5AVec4(self, out, &p);
}
