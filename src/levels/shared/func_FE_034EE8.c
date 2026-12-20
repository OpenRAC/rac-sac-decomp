/* func_FE_034EE8 -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Maps one of two key codes to a pair of output codes when the global
 * mode is 2 and the extra flag is clear, returning 1 on success.
 */
extern char g_McpGlobals[];

int func_FE_034EE8(unsigned char key, unsigned char *out0, unsigned char *out1,
                   unsigned char *out2, unsigned char *out3, unsigned short flags)
{
    if (*(int *)&g_McpGlobals[0x41C] == 2) {
        if (flags == 0) {
            if (key == 0xB0 || key == 0xAB) {
                *out0 = 0xB1;
                *out1 = 0xA1;
                *out3 = 6;
                *out2 = 5;
                return 1;
            }
        }
    }
    return 0;
}
