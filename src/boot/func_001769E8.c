/* func_001769E8 -- 92 bytes.
 *
 * A function of the boot executable at 0x001769E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Shows one half of a double buffer: sets the display registers from the display
 * environment of the given half and sends the drawing environment that belongs to
 * it. Returns the result of the second step.
 */

typedef struct DisplayEnv {
    unsigned long long pmode;
    unsigned long long smode2;
    unsigned long long dispfb;
    unsigned long long display;
    unsigned long long bgcolor;
} DisplayEnv;

typedef struct DrawBuffer {
    unsigned long long tag[2];
    unsigned long long unk_10[28];
} DrawBuffer;

typedef struct DoubleBuffer {
    DisplayEnv display[2];      /* 0x000 */
    DrawBuffer draw0;           /* 0x050 */
    DrawBuffer draw1;           /* 0x140 */
} DoubleBuffer;

extern void func_00176FA8(DisplayEnv *display);
extern int sceGsPutDrawEnv(unsigned long long *env);

int func_001769E8(DoubleBuffer *buffer, int index)
{
    int half = index & 1;
    int result;

    func_00176FA8(&buffer->display[half]);
    if (half)
        result = sceGsPutDrawEnv(buffer->draw1.tag);
    else
        result = sceGsPutDrawEnv(buffer->draw0.tag);
    return result;
}
