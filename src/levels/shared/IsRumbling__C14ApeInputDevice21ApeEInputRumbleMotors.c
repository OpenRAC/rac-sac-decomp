/* IsRumbling__C14ApeInputDevice21ApeEInputRumbleMotors -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unimplemented stub: logs a diagnostic the first time it is called and
 * reports that the motors are not rumbling.
 */

struct ApeLog;
struct ApeInputDevice;

/* the function-local static "done" flag; its symbol name is not a C identifier */
extern signed char D_FE_002567AC;
extern struct ApeLog D_FE_00130758;
extern const char D_FE_00131FD0[];
extern const char D_FE_00131FF8[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

int IsRumbling__C14ApeInputDevice21ApeEInputRumbleMotors(const struct ApeInputDevice *self, int motors)
{
    if (!D_FE_002567AC) {
        D_FE_002567AC = 1;
        Printf__6ApeLogPCce(&D_FE_00130758, D_FE_00131FD0, 0x2C, D_FE_00131FF8);
    }
    return 0;
}
