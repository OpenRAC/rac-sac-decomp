/* Keycard_GiveToPlayer__FP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks the keycard as collected and shows its name on the screen.
 */

typedef struct KeycardParams {
    unsigned char id;               /* 0x00 */
} KeycardParams;

typedef struct KeycardState {
    float angle;                    /* 0x00 */
    float height;                   /* 0x04 */
} KeycardState;

typedef struct KeycardInfo {
    unsigned int color;             /* 0x00 */
    int name;                       /* 0x04 */
} KeycardInfo;

typedef struct Moby {
    char pad_00[0x34];
    float height;                   /* 0x34 */
    char pad_38[0x1C];
    KeycardParams *params;          /* 0x54 */
    KeycardState *state;            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
} Moby;

extern const KeycardInfo D_L04_002CD4C8[];
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern char *GetStr__Fi(int id);
extern void HUD_ShowOneLiner__FPCcbi(const char *text, int flag, int frames);

void Keycard_GiveToPlayer__FP4Moby(Moby *self)
{
    KeycardParams *params = self->params;

    GLOBAL_SetFlagBit__FUiUcUc(170, 1, params->id);
    HUD_ShowOneLiner__FPCcbi(GetStr__Fi(D_L04_002CD4C8[params->id].name), 0, 120);
}
