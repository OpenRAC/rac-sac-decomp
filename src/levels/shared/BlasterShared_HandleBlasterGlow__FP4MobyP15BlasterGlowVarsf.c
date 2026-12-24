/* BlasterShared_HandleBlasterGlow__FP4MobyP15BlasterGlowVarsf -- 1344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the glow of a blaster: creates its eight glows around the barrel, fades
 * them in over sixty updates and then lets their brightness pulse. The offsets
 * are mirrored in place, so the spread is taken off and applied again between the
 * glows, and the fade subtracts and adds its zero start, both as in the retail.
 */

typedef struct Moby Moby;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MobyOffsetGlow {
    char pad_00[8];
    unsigned int color;             /* 0x08 */
} MobyOffsetGlow;

typedef struct BlasterGlowVars {
    MobyOffsetGlow *glows[8];       /* 0x00 */
    float timer;                    /* 0x20 */
    unsigned char mode;             /* 0x24 */
} BlasterGlowVars;

extern VEC4 D_L03_00297750;
extern VEC4 D_L03_00297760;
extern const VEC4 D_L03_002D9018;
extern const VEC4 D_L03_002D9028;
extern const unsigned int D_L03_002D9038[8];    /* full brightness of each glow */

extern float floorf(float x);
extern float cosf(float x);
extern MobyOffsetGlow *MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(int system,
    float size, float grow, unsigned int color, Moby *moby, const VEC4 *offset, int bone,
    unsigned int texture, float life, int blend, int flag);

static __inline__ float Min(const float *a, const float *b)
{
    return *a < *b ? *a : *b;
}

static __inline__ float Lerp(float from, float to, float t)
{
    return (to - from) * t + from;
}

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.159154937f + 0.5f) * 6.28318548f;
}

void BlasterShared_HandleBlasterGlow__FP4MobyP15BlasterGlowVarsf(Moby *moby, BlasterGlowVars *self,
    float spread)
{
    switch (self->mode) {
    case 0:
        self->mode = 1;
        D_L03_00297750.z += spread;
        self->glows[0] = MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(0, 0.15f, 0.0f,
            0x50000080, moby, &D_L03_00297750, -1, 0xBB, -1.0f, 3, 0);
        D_L03_00297750.z = -(D_L03_00297750.z - spread) + spread;
        self->glows[1] = MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(0, 0.15f, 0.0f,
            0x50000080, moby, &D_L03_00297750, -1, 0xBB, -1.0f, 3, 0);
        D_L03_00297750.z = -(D_L03_00297750.z - spread) - spread;
        self->glows[2] = MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(0, 0.15f, 0.0f,
            0x50000080, moby, &D_L03_00297750, -1, 0xBB, -1.0f, 3, 0);
        D_L03_00297750.z = -(D_L03_00297750.z + spread) - spread;
        self->glows[3] = MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(0, 0.15f, 0.0f,
            0x50000080, moby, &D_L03_00297750, -1, 0xBB, -1.0f, 3, 0);
        D_L03_00297750.z = -(D_L03_00297750.z + spread);
        self->glows[4] = MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(0, 0.3f, 0.0f,
            0x40808000, moby, &D_L03_002D9018, -1, 0xBB, -1.0f, 3, 0);
        self->glows[5] = MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(0, 0.25f, 0.0f,
            0x60808000, moby, &D_L03_00297760, -1, 0xBB, -1.0f, 3, 0);
        D_L03_00297760.z = -D_L03_00297760.z;
        self->glows[6] = MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(0, 0.25f, 0.0f,
            0x60808000, moby, &D_L03_00297760, -1, 0xBB, -1.0f, 3, 0);
        D_L03_00297760.z = -D_L03_00297760.z;
        self->glows[7] = MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(0, 0.175f, 0.0f,
            0x40808000, moby, &D_L03_002D9028, -1, 0xBB, -1.0f, 3, 0);
        break;
    case 1: {
        unsigned int i;

        for (i = 0; i < 8; i++) {
            MobyOffsetGlow *glow = self->glows[i];

            if (glow != 0) {
                float full = 1.0f;
                float share = self->timer / 60.0f;
                float t = Min(&full, &share);
                float alpha = Lerp(0.0f, D_L03_002D9038[i], t);

                glow->color = (glow->color & 0xFFFFFF) | ((unsigned int)alpha << 24);
            }
        }
        self->timer += 1.0f;
        if (self->timer >= 60.0f) {
            self->mode = 2;
            self->timer = 3.14159274f;
        }
        break;
    }
    case 2: {
        float dim;
        unsigned int i;

        self->timer = WrapAngle(self->timer + 0.05f);
        dim = (cosf(self->timer) * 0.5f + 0.5f) * 48.0f;
        for (i = 0; i < 8; i++) {
            MobyOffsetGlow *glow = self->glows[i];

            if (glow != 0) {
                unsigned int alpha = (float)D_L03_002D9038[i] - dim;

                glow->color = (glow->color & 0xFFFFFF) | (alpha << 24);
            }
        }
        break;
    }
    }
}
