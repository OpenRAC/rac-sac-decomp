/* ZillaBotMissile_TypeInit__FP8MobyType -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers the missile type, clears the shared volley data and registers the
 * sparks and the smoke of the missiles.
 */

struct MobyType;
struct Moby;

typedef struct MissileVolley {
    float unk_00;                   /* 0x00 */
    int unk_04;                     /* 0x04 */
    struct Moby *missiles[6];       /* 0x08 */
    unsigned char unk_20;           /* 0x20 */
    unsigned char unk_21;           /* 0x21 */
} MissileVolley;

extern MissileVolley D_L05_003378D0;
extern struct MobyType *D_L05_0020380C;
extern int D_L05_00203808;
extern int g_ParticleTextureHandles[];
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern int FIRESMOKE_RegisterSystem__FUi(unsigned int material);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);

static __inline__ void Reset(MissileVolley *volley)
{
    unsigned int i;

    volley->unk_20 = 0;
    volley->unk_21 = 0;
    volley->unk_04 = 0;
    volley->unk_00 = 0.0f;
    for (i = 0; i < 6; i++) {
        volley->missiles[i] = 0;
    }
}

void ZillaBotMissile_TypeInit__FP8MobyType(struct MobyType *type)
{
    D_L05_0020380C = type;
    Reset(&D_L05_003378D0);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(3);
    D_L05_00203808 = FIRESMOKE_RegisterSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x18, g_ParticleTextureHandles[88], 0, 1, 1, 1, 0, 7, 10, 2));
}
