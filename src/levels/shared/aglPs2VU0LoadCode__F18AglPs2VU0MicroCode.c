/* aglPs2VU0LoadCode__F18AglPs2VU0MicroCode -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Uploads a VU0 microprogram by DMA unless it is already loaded.
 */

typedef struct {
    char pad_000[0x3EC];
    void *vif0Channel;   /* 0x3EC */
    char pad_3F0[0x20];
    void *vu0Packet;     /* 0x410 */
    char pad_414[0x0C];
    int vu0Code;         /* 0x420 */
} PlatformGlobals;

extern PlatformGlobals gplatformGlobals;
extern void *D_FE_00108F50[];
extern int sceDmaSend(void *channel, void *tag);
extern int sceDmaSync(void *channel, int mode, int timeout);

void aglPs2VU0LoadCode__F18AglPs2VU0MicroCode(int code)
{
    if (gplatformGlobals.vu0Code != code) {
        gplatformGlobals.vu0Code = code;
        gplatformGlobals.vu0Packet = D_FE_00108F50[code];
        sceDmaSend(gplatformGlobals.vif0Channel, gplatformGlobals.vu0Packet);
        sceDmaSync(gplatformGlobals.vif0Channel, 0, 0);
    }
}
