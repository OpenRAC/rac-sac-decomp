/* func_L01_182628 -- 148 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Once the opening fade of the first-person view has run out, enters the
 * active state and restarts its fade values.
 * The retail code also tests for state 2 and for the states above it, although
 * nothing is done for them; which state above 2 was named is not visible.
 */

typedef struct PLAYER {
    char pad_000[0x61C];
    int viewState;                                        /* 0x61C */
    char pad_620[0x78];
    float field_698;                                      /* 0x698 */
    char pad_69C[0x10];
    unsigned int flag6AC_0 : 1;                           /* 0x6AC */
    unsigned int flag6AC_1 : 1;
    unsigned int flags6AC_2 : 30;
    char pad_6B0[0x30];
    float fade;                                           /* 0x6E0 */
    float fadeSpeed;                                      /* 0x6E4 */
    char pad_6E8[0x8];
    float field_6F0;                                      /* 0x6F0 */
    char pad_6F4[0xC];
    float field_700;                                      /* 0x700 */
    float field_704;                                      /* 0x704 */
} PLAYER;

void func_L01_182628(PLAYER *self)
{
    switch (self->viewState) {
    case 1:
        if (self->fade <= 0.0f) {
            self->viewState = 2;
            self->flag6AC_1 = 1;
            self->fade = 1.0f;
            self->fadeSpeed = -(1.0f / (0.3f * 25.0f));
            self->field_698 = -0.5f;
            self->field_6F0 = 1.0f;
            self->field_700 = 1.0f;
            self->field_704 = 0.8f;
        }
        break;
    case 2:
        break;
    case 4:
        break;
    }
}
