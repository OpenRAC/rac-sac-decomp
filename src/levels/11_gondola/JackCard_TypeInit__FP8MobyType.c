/* JackCard_TypeInit__FP8MobyType -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the particle system that draws the cards, works out the texture
 * corners of the sixteen card pictures and remembers the boss.
 */

struct Moby;

typedef struct MobyType {
    char pad_00[4];
    void *forms;                    /* 0x04 */
    char pad_08[4];
    struct Moby *mobys;             /* 0x0C */
    char pad_10[0x38];
    unsigned char numForms;         /* 0x48 */
} MobyType;

/* Texture coordinates of the four corners of one card, v in the high half. */
typedef struct CardCorners {
    int corner[4];                  /* 0x00 */
} CardCorners;

typedef struct PAR_System {
    char pad_00[0x20];
} PAR_System;

typedef struct CardMaterial {
    unsigned int id;                /* 0x00 */
} CardMaterial;

extern int D_L11_0033E898;
extern CardMaterial g_jcMaterial;
extern char D_L11_00284DC0[];
extern int D_L11_00284D84;
extern CardCorners D_L11_003CBF10[16];
extern struct Moby *D_L11_00284D88;
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern void *JackCard_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(
    void *data, int count, const void *group, const void *context);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    PAR_System *system, unsigned int material,
    void *(*update)(void *, int, const void *, const void *), int size, int first, int second,
    void (*destroy)(void *));
extern int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system);
extern MobyType *MOBY_GetType__FUi(unsigned int id);

#define CARD_SIZE 0x2000
#define PACK_UV(u, v) ((u) | ((v) << 16))

void JackCard_TypeInit__FP8MobyType(MobyType *type)
{
    PAR_System system;
    int i;

    g_jcMaterial.id = DRAW_SetMaterialTexHandle__FUii(g_jcMaterial.id, D_L11_0033E898);
    type->forms = D_L11_00284DC0;
    type->numForms = 1;
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        &system, g_jcMaterial.id,
        JackCard_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext, 0x38, 0, -1, 0);
    D_L11_00284D84 = PAR_RegisterSystem__FPC10PAR_System(&system);
    for (i = 0; i < sizeof(D_L11_003CBF10) / sizeof(D_L11_003CBF10[0]); i++) {
        int col = i % 4;
        int row = i / 4;
        int u = col * CARD_SIZE;
        int v = row * CARD_SIZE;
        int right = u + CARD_SIZE;
        int bottom = v + CARD_SIZE;

        D_L11_003CBF10[i].corner[0] = PACK_UV(u, v);
        D_L11_003CBF10[i].corner[1] = PACK_UV(u, bottom);
        D_L11_003CBF10[i].corner[2] = PACK_UV(right, v);
        D_L11_003CBF10[i].corner[3] = PACK_UV(right, bottom);
    }
    D_L11_00284D88 = MOBY_GetType__FUi(0xFBD8CFB5)->mobys;
}
