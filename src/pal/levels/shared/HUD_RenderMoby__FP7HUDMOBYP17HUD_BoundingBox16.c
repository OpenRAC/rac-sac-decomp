/* HUD_RenderMoby__FP7HUDMOBYP17HUD_BoundingBox16 -- 212 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Advances the animation of a HUD model by a twenty-fifth of a second and draws
 * the model, clipped to the box when one is given.
 */

typedef struct HUD_BoundingBox16 {
    int left;
    int top;
    int right;
    int bottom;
} HUD_BoundingBox16;

typedef struct ApeGeomDef ApeGeomDef;

typedef struct HudModel {
    int unk_00;
    ApeGeomDef *geom;           /* 0x04 */
    char pad_08[0x18];
    int unk_20;                 /* 0x20 */
} HudModel;

typedef struct HUDMOBY {
    char pad_00[0x14];          /* starts with the animation mixer */
    unsigned char boneCount;    /* 0x14 */
    char pad_15[0x77];
    unsigned int color;         /* 0x8C */
    char pad_90[6];
    unsigned short unk_96;      /* 0x96 */
    HudModel *model;            /* 0x98 */
} HUDMOBY;

extern unsigned int g_pPackedMatrices[];
extern struct { unsigned int value; } g_CurrentAmbientColor;

extern void ANIM_Begin__Fv(void);
extern void ANIM_Update__FP10ANIM_MixerfPFP13GDE_AnimEventPv_vPv(void *mixer, float dt, void (*callback)(void *event, void *data), void *data);
extern void ANIM_AnimateMixer__FP10ANIM_Mixer(void *mixer);
extern void ANIM_End__Fv(void);
extern void HUD_SetScissoring__FP17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_DisableScissoring__Fv(void);
extern void SKIN_DrawMesh__FP10ApeGeomDefPUiUiUibiff(ApeGeomDef *geom, unsigned int *matrices, unsigned int boneCount, unsigned int mask, int lit, int mode, float a, float b);

void HUD_RenderMoby__FP7HUDMOBYP17HUD_BoundingBox16(HUDMOBY *moby, HUD_BoundingBox16 *box)
{
    unsigned int *matrices;

    if (moby->model != 0 && moby->model->unk_20 != 0) {
        ANIM_Begin__Fv();
        ANIM_Update__FP10ANIM_MixerfPFP13GDE_AnimEventPv_vPv(moby, 1.0f / 25.0f, 0, 0);
        ANIM_AnimateMixer__FP10ANIM_Mixer(moby);
        ANIM_End__Fv();
        matrices = g_pPackedMatrices;
        if (box != 0) {
            HUD_SetScissoring__FP17HUD_BoundingBox16(box);
        }
        g_CurrentAmbientColor.value = moby->color;
        SKIN_DrawMesh__FP10ApeGeomDefPUiUiUibiff(moby->model->geom, matrices, moby->boneCount, moby->unk_96, 1, 0, 0.0f, 0.0f);
        if (box != 0) {
            HUD_DisableScissoring__Fv();
        }
    }
}
