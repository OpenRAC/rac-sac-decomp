/* GadgetBotController_RequestReset__FbT0 -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks for a reset of the controller at its next update and keeps the first
 * option for it. The second option is not used.
 */

extern unsigned char D_L04_00289C98;
extern unsigned char D_L04_00289C99;
extern unsigned char D_L04_00289C9A;

void GadgetBotController_RequestReset__FbT0(unsigned char a, unsigned char b)
{
    D_L04_00289C98 = 1;
    D_L04_00289C99 = a;
    D_L04_00289C9A = 1;
}
