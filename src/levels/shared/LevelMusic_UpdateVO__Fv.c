/* LevelMusic_UpdateVO__Fv -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the queued voice-over once its waiting time is over, at the louder of the
 * music and effects volumes, then looks after the stream that is playing.
 */

struct SoundStreamInstance;

typedef struct GlobalVars {
    char pad_00[0x1C];
    int musicVolume;                /* 0x1C */
    int effectsVolume;              /* 0x20 */
} GlobalVars;

extern GlobalVars *pGV;
extern unsigned int g_frameCount;
extern unsigned int g_VOLockoutUntilFrame;
extern struct SoundStreamInstance *D_L01_0026C198;
extern char D_L01_0026C1A0[];

extern void SNDSTREAM_SetVOVolume__Ff(float volume);
extern struct SoundStreamInstance *SNDSTREAM_Play__FPCcPif11STREAM_TYPE(const char *name, int *status,
    float volume, int type);
extern void LevelMusic_UpdateVOStream__Fv(void);

/* The larger of two numbers. */
static __inline__ float Max(float a, float b)
{
    return (a + b + __builtin_fabsf(b - a)) * 0.5f;
}

void LevelMusic_UpdateVO__Fv(void)
{
    if (g_frameCount >= g_VOLockoutUntilFrame && D_L01_0026C1A0[0] != 0) {
        SNDSTREAM_SetVOVolume__Ff(Max(pGV->effectsVolume / 255.0f, pGV->musicVolume / 255.0f));
        D_L01_0026C198 = SNDSTREAM_Play__FPCcPif11STREAM_TYPE(D_L01_0026C1A0, 0, 1.0f, 2);
        D_L01_0026C1A0[0] = 0;
    }
    LevelMusic_UpdateVOStream__Fv();
}
