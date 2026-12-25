/* Assert__9ApeAssertPCcUiT1UiUiiT1e -- 428 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports a failed assertion with the current context lines, then waits for
 * the first controller: START goes on, SELECT asks for a break. As in the original,
 * the expression is passed to the log only when it is null; otherwise only the
 * file and the line are logged.
 */

typedef struct AssertContext {
    int count;                              /* 0x00 */
    char lines[8][0x80];                    /* 0x04 */
} AssertContext;

typedef struct ApeController {
    char pad_00[0x10];
    unsigned int buttons;                   /* 0x10 */
} ApeController;

extern AssertContext D_FE_00229210;
extern const char D_FE_0012FCA0[];
extern const char D_FE_0012FCB8[];
extern const char D_FE_0012FCC0[];
extern const char D_FE_0012FCC8[];
extern const char D_FE_0012FCE0[];
extern const char D_FE_0012FCF0[];
extern const char D_FE_0012FD00[];
extern const char D_FE_0012FD10[];

extern void SetRecordMode__11ApeInputMgrQ211ApeInputMgr11ERecordMode(int mode);
extern void Printf__6ApeLogPCce(const char *format, ...);
extern int _Assert__9ApeAssertPCcUiT1T1(const char *file, unsigned int line, const char *expression, const char *reason);
extern ApeController *GetController__11ApeInputMgri(int index);
extern void WaitVSync__3Agl(void);
extern void ReadAll__11ApeInputMgr(void);

/* Logs the lines that callers have pushed to describe what they are doing. */
static __inline__ void DumpContext(const AssertContext *context)
{
    if (context->count != 0) {
        int i;

        Printf__6ApeLogPCce(D_FE_0012FCA0);
        for (i = 0; i < context->count && i < 8; i++)
            Printf__6ApeLogPCce(D_FE_0012FCB8, context->lines[i]);
    }
}

int Assert__9ApeAssertPCcUiT1UiUiiT1e(const char *file, unsigned int line, const char *expression,
    unsigned int arg3, unsigned int arg4, int arg5, const char *reason, ...)
{
    int result;
    ApeController *pad;

    SetRecordMode__11ApeInputMgrQ211ApeInputMgr11ERecordMode(0);
    Printf__6ApeLogPCce(D_FE_0012FCC0);
    Printf__6ApeLogPCce(D_FE_0012FCC8);
    Printf__6ApeLogPCce(D_FE_0012FCE0, reason);
    if (expression == 0)
        Printf__6ApeLogPCce(D_FE_0012FCF0, file, line, expression);
    else
        Printf__6ApeLogPCce(D_FE_0012FD00, file, line);
    DumpContext(&D_FE_00229210);
    result = _Assert__9ApeAssertPCcUiT1T1(file, line, expression, reason);
    pad = GetController__11ApeInputMgri(0);
    if (pad != 0) {
        Printf__6ApeLogPCce(D_FE_0012FD10);
        while (1) {
            WaitVSync__3Agl();
            ReadAll__11ApeInputMgr();
            if (pad->buttons & 0x4000) {
                result = 0;
                break;
            }
            if (pad->buttons & 0x8000) {
                result = 1;
                break;
            }
        }
    }
    return result;
}
