/* CLANKSTEALTH_DisplayText__FP4Mobyi -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets a text float up from a moby.
 */

typedef struct Moby Moby;

typedef struct FloatUpTextConfig {
    int unk_00;
    int textId; /* 0x04 */
} FloatUpTextConfig;

extern FloatUpTextConfig D_L01_0026B5F8;
extern void FloatUpText_Spawn__FP4MobyPC17FloatUpTextConfig(Moby *moby, const FloatUpTextConfig *config);

void CLANKSTEALTH_DisplayText__FP4Mobyi(Moby *moby, int textId)
{
    D_L01_0026B5F8.textId = textId;
    FloatUpText_Spawn__FP4MobyPC17FloatUpTextConfig(moby, &D_L01_0026B5F8);
}
