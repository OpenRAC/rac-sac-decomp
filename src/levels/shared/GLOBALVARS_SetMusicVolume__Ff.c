/* GLOBALVARS_SetMusicVolume__Ff -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the music volume of the global settings from a value between 0 and 1.
 * The result of the range check of the argument is never read; of the check the retail
 * code only keeps the break between the multiplication and the conversion.
 */

typedef struct GLOBALVARS {
    char pad_00[0x1C];
    int musicVolume;                    /* 0x1C */
    int fxVolume;                       /* 0x20 */
} GLOBALVARS;

extern GLOBALVARS *pGV;

void GLOBALVARS_SetMusicVolume__Ff(float volume)
{
    int valid;
    float value = volume * 255.0f;

    valid = volume >= 0.0f && volume <= 1.0f;
    pGV->musicVolume = (int)value;
}
