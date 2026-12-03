/* Run the existing handlers in their original order. */

extern int HUDHELP_ForgetHelpWasShown__Fi(unsigned long long);

int Lvl02BotHelp_PostReset__FP8MobyType(void)
{
    int value1;

    HUDHELP_ForgetHelpWasShown__Fi(0xffffffffffffff8c);
    HUDHELP_ForgetHelpWasShown__Fi(0xffffffffffffff8b);
    HUDHELP_ForgetHelpWasShown__Fi(0xffffffffffffff88);
    value1 = HUDHELP_ForgetHelpWasShown__Fi(0xffffffffffffff8e);
    return value1;
}
