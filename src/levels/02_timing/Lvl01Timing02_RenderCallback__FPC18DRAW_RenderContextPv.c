/* Lvl01Timing02_RenderCallback__FPC18DRAW_RenderContextPv -- 564 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws every beam of the laser field as a line and puts two flickering,
 * randomly turned glow cards on the point it hits.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

/* One beam of the field. */
typedef struct SecurityLaserBeam {
    char pad_00[0x5C];
    unsigned char active;           /* 0x5C */
    char pad_5D[0x5F];
    unsigned char startBurstActive; /* 0xBC */
    char pad_BD[3];
    VEC3 start;                     /* 0xC0 */
    VEC3 end;                       /* 0xCC */
    char pad_D8[0x18];
    unsigned char endBurstActive;   /* 0xF0 */
    char pad_F1[0x23];
} SecurityLaserBeam;

/* A position on the floor. */
typedef struct FloorPoint {
    float x, z;
} FloorPoint;

typedef struct LaserFieldState {
    SecurityLaserBeam lasers[8];    /* 0x000 */
    FloorPoint targets[8];          /* 0x8A0 */
    FloorPoint origins[8];          /* 0x8E0 */
    float successTime;              /* 0x920 */
} LaserFieldState;

typedef struct Moby {
    char pad_00[0x58];
    LaserFieldState *state;         /* 0x58 */
} Moby;

extern int g_ParticleTextureHandles[];

extern int rand(void);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void DRAW_DrawLine__FPC4VEC3fUiT0fUiUi(const VEC3 *start, float startWidth, unsigned int startColor, const VEC3 *end, float endWidth, unsigned int endColor, unsigned int material);
struct DRAW_Card;
extern struct DRAW_Card *DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(const void *context, const VEC3 *pos, unsigned int material, float width, float height, unsigned int color, float angle, int index, float u0, float v0, float u1, float v1);

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * (1.0f / 2147483648.0f));
}

void Lvl01Timing02_RenderCallback__FPC18DRAW_RenderContextPv(const void *context, void *data)
{
    LaserFieldState *state = ((Moby *)data)->state;
    unsigned int glow = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x10, g_ParticleTextureHandles[0x103], 0, 0, 1, 1, 0, 2, 10, 0);
    unsigned int halo = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x10, g_ParticleTextureHandles[0x103], 0, 0, 1, 1, 0, 3, 10, 0);
    unsigned int i;

    for (i = 0; i < 8; i++) {
        SecurityLaserBeam *laser = &state->lasers[i];

        DRAW_DrawLine__FPC4VEC3fUiT0fUiUi(&laser->start, 0.2f, 0xFF0000FF, &laser->end, 0.2f, 0xFF0000FF, 0);
        DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(context, &laser->end, glow, 0.5f, 0.5f, 0xFFFFFFFF, RandomFloat(-3.14159265f, 3.14159265f), 200, 0.0f, 1.0f, 0.0f, 1.0f);
        DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(context, &laser->end, halo, 0.6f, 0.6f, 0xFF3333FF, RandomFloat(-3.14159265f, 3.14159265f), 200, 0.0f, 1.0f, 0.0f, 1.0f);
    }
}
