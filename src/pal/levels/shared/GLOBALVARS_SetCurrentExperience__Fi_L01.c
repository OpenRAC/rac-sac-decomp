/* GLOBALVARS_SetCurrentExperience__Fi -- 84 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Stores the experience of the active character and shows the health display.
 * Always returns 1.
 */

typedef struct CharacterInfo {
    char pad_00[0x44];
    int character;                  /* 0x44 */
} CharacterInfo;

typedef struct PLAYER {
    char pad_000[0x574];
    CharacterInfo *info;            /* 0x574 */
} PLAYER;

typedef struct CharacterData {
    unsigned int quickSelect[8];    /* 0x00 */
    int experience;                 /* 0x20 */
    char pad_24[0x10];
} CharacterData;

typedef struct GlobalVars {
    char pad_00[0x198DC];
    CharacterData characters[2];    /* 0x198DC */
} GlobalVars;

extern GlobalVars *pGV;
extern PLAYER *g_pActivePlayer;
extern void HUD_ShowHealth__Fi(int time);

int GLOBALVARS_SetCurrentExperience__Fi(int experience)
{
    pGV->characters[g_pActivePlayer->info->character].experience = experience;
    HUD_ShowHealth__Fi(75);
    return 1;
}
