/* LevelMusic_TypeUpdate__FP8MobyType -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the voice-over and the ambient volume, and after a short wait at the
 * start of the level also the two music channels.
 */

struct MobyType;

typedef struct GlobalVars {
    char pad_00[0x20];
    int effectsVolume;              /* 0x20 */
} GlobalVars;

extern GlobalVars *pGV;
extern int D_L01_0026C2A0;
extern float D_L01_0026C2A4;

extern void LevelMusic_UpdateVO__Fv(void);
extern void LevelMusic_UpdateMusicChannel__FP8MobyTypeUi(struct MobyType *type, unsigned int channel);
extern void SNDSTREAM_SetAmbientVolume__Ff(float volume);

void LevelMusic_TypeUpdate__FP8MobyType(struct MobyType *type)
{
    unsigned int channel;

    LevelMusic_UpdateVO__Fv();
    SNDSTREAM_SetAmbientVolume__Ff(pGV->effectsVolume / 255.0f * D_L01_0026C2A4 * 0.81225f);
    if (D_L01_0026C2A0 > 0) {
        D_L01_0026C2A0--;
    } else {
        for (channel = 0; channel < 2; channel++) {
            LevelMusic_UpdateMusicChannel__FP8MobyTypeUi(type, channel);
        }
    }
}
