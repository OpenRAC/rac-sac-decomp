/* PauseRumble__14ApeInputDeviceb -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs a one-time message the first time it is called; later calls do nothing.
 */

struct ApeLog;

extern struct ApeLog D_FE_00130758;
extern const char D_FE_00131FD0[];
extern const char D_FE_00132070[];
extern signed char D_FE_002567AE;
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void PauseRumble__14ApeInputDeviceb(void *self, int flag)
{
    if (!D_FE_002567AE) {
        D_FE_002567AE = 1;
        Printf__6ApeLogPCce(&D_FE_00130758, D_FE_00131FD0, 0x2E, D_FE_00132070);
    }
}
