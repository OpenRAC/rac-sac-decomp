/* CanActivate__15GadgetBotAttack -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The attack can start when no prompt is on screen and its delay has run out.
 */

typedef struct GadgetBotAttack {
    char pad_00[0xC];
    float delay;                    /* 0x0C */
} GadgetBotAttack;

extern int HUD_PromptIsShowing__Fv(void);

int CanActivate__15GadgetBotAttack(GadgetBotAttack *self)
{
    if (HUD_PromptIsShowing__Fv())
        return 0;
    if (self->delay <= 0.0f)
        return 1;
    return 0;
}
