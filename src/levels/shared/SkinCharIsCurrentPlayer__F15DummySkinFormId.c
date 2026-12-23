/* SkinCharIsCurrentPlayer__F15DummySkinFormId -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a skin belongs to the character that is being played. Skin 2
 * covers two player forms.
 */

typedef struct PlayerForm {
    char pad_00[0x44];
    int id;                     /* 0x44 */
} PlayerForm;

typedef struct PLAYER {
    char pad_000[0x574];
    PlayerForm *form;           /* 0x574 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

int SkinCharIsCurrentPlayer__F15DummySkinFormId(unsigned int skin)
{
    int form = g_pActivePlayer->form->id;

    if (skin == 0)
        return form == 1;
    if (skin == 1)
        return form == 0;
    if (skin == 2)
        return form == 2 || form == 3;
    return 0;
}
