/* Store the values used by the error-reporting context. */

extern unsigned int D_FE_1086B4;
extern const char *D_FE_1E14E8;
extern const char *D_FE_1E14EC;
extern int D_FE_1E14F0;
extern const char *D_FE_1E14F4;

void _errmsg_setcontext___F10ErrmsgTypePCcT1iT1(
    unsigned int type, const char *first, const char *second, int line, const char *third)
{
    D_FE_1086B4 = type;
    D_FE_1E14E8 = first;
    D_FE_1E14EC = second;
    D_FE_1E14F0 = line;
    D_FE_1E14F4 = third;
}
