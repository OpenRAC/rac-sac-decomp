/* HUDHELP_Enable__Fb -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns help messages on or off and shows the queued message, if any.
 */

extern unsigned char D_L01_0025CB96; /* help enabled */
extern const char *D_L01_0025CBA4;   /* queued text */
extern int D_L01_0025CBA8;           /* queued help id */
extern unsigned int D_L01_0025CBAC;  /* queued duration */
extern unsigned char D_L01_0025CBB0; /* queued flags */
extern unsigned char D_L01_0025CBB1;

extern void func_L01_08F3E8(const char *text, int id, unsigned int duration, int a, int b);

void HUDHELP_Enable__Fb(unsigned char enable)
{
    D_L01_0025CB96 = enable;
    if (D_L01_0025CBA8 != 0) {
        func_L01_08F3E8(D_L01_0025CBA4, D_L01_0025CBA8, D_L01_0025CBAC, D_L01_0025CBB0, D_L01_0025CBB1);
        D_L01_0025CBA8 = 0;
    }
}
