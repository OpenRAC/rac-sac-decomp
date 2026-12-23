/* HUDHELP_showHelp__FPCciUibT3 -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows a help message once, or queues it while help is disabled.
 */

extern unsigned char D_L01_0025CB96; /* help enabled */
extern const char *D_L01_0025CBA4;   /* queued text */
extern int D_L01_0025CBA8;           /* queued help id */
extern unsigned int D_L01_0025CBAC;  /* queued duration */
extern unsigned char D_L01_0025CBB0; /* queued flags */
extern unsigned char D_L01_0025CBB1;

extern void func_L01_08F3E8(const char *text, int id, unsigned int duration, int a, int b);
extern int HUDHELP_IsHelpOn__Fv(void);
extern int HUDHELP_WasShown__Fi(int id);

int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int duration, int a, int b)
{
    if (a && !HUDHELP_IsHelpOn__Fv()) {
        return 0;
    }
    if (HUDHELP_WasShown__Fi(id)) {
        return 0;
    }
    if (D_L01_0025CB96) {
        func_L01_08F3E8(text, id, duration, a, b);
    } else {
        D_L01_0025CBA4 = text;
        D_L01_0025CBA8 = id;
        D_L01_0025CBAC = duration;
        D_L01_0025CBB0 = a;
        D_L01_0025CBB1 = b;
    }
    return 1;
}
