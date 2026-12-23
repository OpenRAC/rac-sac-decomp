/* CollectionRing_DrawCB__FPC18DRAW_RenderContextPv -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the flare of a collection ring, half a unit from its position along z.
 */

typedef struct DRAW_RenderContext DRAW_RenderContext;

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

typedef struct AttentionGetter_Flare {
    int unk_00;                 /* 0x00 */
} AttentionGetter_Flare;

typedef struct AttentionGetter_FlareConfig {
    char pad_00[0xA0];          /* 0x00 */
} AttentionGetter_FlareConfig;

typedef struct CollectionRingState {
    int unk_00;                 /* 0x00 */
    AttentionGetter_Flare flare; /* 0x04 */
} CollectionRingState;

typedef struct Moby {
    char pad_00[0x30];          /* 0x00 */
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x1C];          /* 0x3C */
    CollectionRingState *state; /* 0x58 */
} Moby;

extern AttentionGetter_FlareConfig g_AttentionGetter_flareConfig[];
extern void AttentionGetter_FlareDraw__FPC21AttentionGetter_FlareP27AttentionGetter_FlareConfigfffPC4VEC3if(const AttentionGetter_Flare *flare, AttentionGetter_FlareConfig *config, float size, float cosA, float sinA, const VEC3 *pos, int depth, float distance);

static __inline__ void OffsetZ(VEC3 *out, const VEC3 *v, float distance)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z + distance;
}

static __inline__ void DrawFlare(const AttentionGetter_Flare *flare, int type, float size, float cosA, float sinA, const VEC3 *pos, int depth, float distance)
{
    AttentionGetter_FlareDraw__FPC21AttentionGetter_FlareP27AttentionGetter_FlareConfigfffPC4VEC3if(flare, &g_AttentionGetter_flareConfig[type], size, cosA, sinA, pos, depth, distance);
}

void CollectionRing_DrawCB__FPC18DRAW_RenderContextPv(const DRAW_RenderContext *context, void *data)
{
    Moby *moby = (Moby *)data;
    VEC3 pos;

    OffsetZ(&pos, &moby->pos, 0.5f);
    DrawFlare(&moby->state->flare, 2, 2.0f, 1.0f, 1.0f, &pos, 0, 0.0f);
}
