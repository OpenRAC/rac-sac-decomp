/* Setup__15StealthTakeDown -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the target and lets the help messages of the stealth takedown be shown
 * again.
 */

typedef struct StealthTakeDown {
    char pad_00[0x10];
    void *target;               /* 0x10 */
} StealthTakeDown;

extern int HUDHELP_ForgetHelpWasShown__Fi(int id);

void Setup__15StealthTakeDown(StealthTakeDown *self)
{
    self->target = 0;
    HUDHELP_ForgetHelpWasShown__Fi(-0x170);
    HUDHELP_ForgetHelpWasShown__Fi(-0x173);
    HUDHELP_ForgetHelpWasShown__Fi(-0x174);
    HUDHELP_ForgetHelpWasShown__Fi(-0x18B);
    HUDHELP_ForgetHelpWasShown__Fi(-0x18A);
    HUDHELP_ForgetHelpWasShown__Fi(-0x15E);
    HUDHELP_ForgetHelpWasShown__Fi(-0x161);
}
