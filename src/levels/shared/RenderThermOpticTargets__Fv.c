/* RenderThermOpticTargets__Fv -- 360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws every queued thermoptic target as an oriented card, once with its own
 * material and once blended, then empties the queue.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct ThermOpticState {
    char pad_00[4];
    float width;                    /* 0x04 */
    float height;                   /* 0x08 */
    unsigned char dimmed;           /* 0x0C */
    char pad_0D[3];
    int material;                   /* 0x10 */
} ThermOpticState;

typedef struct Moby {
    char pad_00[0x10];
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    ThermOpticState *state;         /* 0x58 */
} Moby;

typedef struct MobyList {
    Moby **items;                   /* 0x00 */
    unsigned short count;           /* 0x04 */
} MobyList;

extern MobyList s_pThermOpticObjectsForRender;
extern unsigned int D_L01_003B0DE0[];

struct DrawObj;
extern struct DrawObj *DRAW_DrawCardWithNormalAndUp__FP4VEC3N20UiffUi(VEC3 *pos, VEC3 *normal, VEC3 *up, unsigned int material, float width, float height, unsigned int color);
extern unsigned int DRAW_SetMaterialBlend__FUi14DRAW_BlendMode(unsigned int material, int blend);

static __inline__ Moby **At(MobyList *list, unsigned int index)
{
    return &list->items[index];
}

static __inline__ void CopyVector(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void RenderThermOpticTargets__Fv(void)
{
    unsigned int count = s_pThermOpticObjectsForRender.count;
    unsigned int i;

    for (i = 0; i < count; i++) {
        Moby *moby = *At(&s_pThermOpticObjectsForRender, i);
        ThermOpticState *state = moby->state;
        unsigned int color = 0xFFFFFFFF;
        VEC3 normal;
        VEC3 up;

        if (state->dimmed) {
            color = 0xFF666666;
        }
        CopyVector(&normal, &moby->up);
        CopyVector(&up, &moby->forward);
        DRAW_DrawCardWithNormalAndUp__FP4VEC3N20UiffUi(&moby->pos, &normal, &up, D_L01_003B0DE0[state->material],
                                                       state->width, state->height, color);
        DRAW_DrawCardWithNormalAndUp__FP4VEC3N20UiffUi(&moby->pos, &normal, &up,
                                                       DRAW_SetMaterialBlend__FUi14DRAW_BlendMode(D_L01_003B0DE0[state->material], 3),
                                                       state->width, state->height, color);
    }
    s_pThermOpticObjectsForRender.count = 0;
}
