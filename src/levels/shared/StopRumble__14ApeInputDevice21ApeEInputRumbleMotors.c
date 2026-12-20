/* StopRumble__14ApeInputDevice21ApeEInputRumbleMotors -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the rumble-stop diagnostic once; later calls do nothing.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header.c.
 */
struct ApeLog;
struct ApeInputDevice;

extern signed char D_FE_002567AD;
extern struct ApeLog D_FE_00130758;
extern const char D_FE_00131FD0[];
extern const char D_FE_00132038[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void StopRumble__14ApeInputDevice21ApeEInputRumbleMotors(struct ApeInputDevice *self, int motors)
{
    if (!D_FE_002567AD) {
        D_FE_002567AD = 1;
        Printf__6ApeLogPCce(&D_FE_00130758, D_FE_00131FD0, 0x2D, D_FE_00132038);
    }
}
