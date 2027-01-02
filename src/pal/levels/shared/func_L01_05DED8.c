/* func_L01_05DED8 -- 484 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Fades four cheat levels in or out by one frame, each between 0 and 1, depending on
 * whether its cheat is active.
 */

extern float D_L01_00254FC8;
extern float D_L01_00254FCC;
extern float D_L01_00254FD0;
extern float D_L01_00254FD4;

extern int CHEAT_IsActive__FUi(unsigned int cheat);

#define FADE(level, cheat)                  \
    if (CHEAT_IsActive__FUi(cheat)) {       \
        level += 1.0f / 50.0f;              \
        if (level > 1.0f)                   \
            level = 1.0f;                   \
    } else if (level > 0.0f) {              \
        level -= 1.0f / 50.0f;              \
        if (level < 0.0f)                   \
            level = 0.0f;                   \
    }

void func_L01_05DED8(void)
{
    FADE(D_L01_00254FC8, 2)
    FADE(D_L01_00254FCC, 0)
    FADE(D_L01_00254FD0, 0)
    FADE(D_L01_00254FD4, 1)
}
