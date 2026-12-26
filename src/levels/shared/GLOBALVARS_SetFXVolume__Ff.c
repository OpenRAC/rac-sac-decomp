/* GLOBALVARS_SetFXVolume__Ff -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the volume of the effects in the global settings from a value between 0 and 1.
 * The range of the argument is checked, but nothing reads the result. The compiler removed the
 * check. In the retail code it only shows in the order of the instructions: the settings are
 * looked up behind the multiplication and not in front of it.
 */

typedef struct GLOBALVARS {
    char pad_00[0x1C];
    int musicVolume;                    /* 0x1C */
    int fxVolume;                       /* 0x20 */
} GLOBALVARS;

extern GLOBALVARS *pGV;

void GLOBALVARS_SetFXVolume__Ff(float volume)
{
    int valid;
    float value = volume * 255.0f;

    valid = volume >= 0.0f && volume <= 1.0f;
    pGV->fxVolume = (int)value;
}
