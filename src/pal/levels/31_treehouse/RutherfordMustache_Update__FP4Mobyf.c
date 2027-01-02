/* RutherfordMustache_Update__FP4Mobyf -- 292 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Offers the mustache prompt while the player stands next to it, and shows
 * the mustache overlay with its own prompt until the player leaves it.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

extern char *GetStr__Fi(int id);
extern void HUD_PromptShow__FiPcN21i(int priority, char *text, char *text2, char *text3, int width);
extern int HUD_PromptGetLastInput__FPCc(const char *text);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void SCRNQUICKSEL_RefreshNoQuickSelect__FUi(unsigned int mode);
extern void DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(int layer, void (*callback)(int layer, void *arg), void *arg);
extern void RutherfordMustache_StageRenderCallback__F10DRAW_LayerPv(int layer, void *arg);

static __inline__ float DistSqXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

void RutherfordMustache_Update__FP4Mobyf(Moby *self, float dt)
{
    char *text;

    if (self->mode == 0) {
        if (DistSqXZ(&self->pos, &g_pActivePlayer->pos) <= 1.0f) {
            text = GetStr__Fi(0xA63);
            HUD_PromptShow__FiPcN21i(2, text, 0, 0, 0);
            if (HUD_PromptGetLastInput__FPCc(text) == 1) {
                self->mode = 1;
                CONTROLLER_SetActiveContext__FUi(0x200);
            }
        }
    } else {
        SCRNQUICKSEL_RefreshNoQuickSelect__FUi(20);
        DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(30, RutherfordMustache_StageRenderCallback__F10DRAW_LayerPv, 0);
        text = GetStr__Fi(0xA64);
        HUD_PromptShow__FiPcN21i(2, text, 0, 0, 150);
        if (HUD_PromptGetLastInput__FPCc(text) == 1) {
            self->mode = 0;
            CONTROLLER_SetActiveContext__FUi(2);
        }
    }
}
