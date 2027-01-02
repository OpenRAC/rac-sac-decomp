/* HUD_oneLiner__FPCcUi -- 76 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Plays a voice line when one is given and shows the matching text for 75
 * frames.
 */

extern float G_levelMusicDefaultDuckVolume;

extern void LevelMusic_PlayVO__FPCcf(const char *name, float duckVolume);
extern char *GetStr__Fi(int id);
extern void HUD_ShowOneLiner__FPCcbi(const char *s, int b, int t);

void HUD_oneLiner__FPCcUi(const char *voice, unsigned int textId)
{
    char *text;

    if (voice != 0) {
        LevelMusic_PlayVO__FPCcf(voice, G_levelMusicDefaultDuckVolume);
    }
    text = GetStr__Fi(textId);
    if (text != 0) {
        HUD_ShowOneLiner__FPCcbi(text, 0, 75);
    }
}
