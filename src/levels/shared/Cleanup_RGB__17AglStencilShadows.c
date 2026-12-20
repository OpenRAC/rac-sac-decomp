/* Cleanup_RGB__17AglStencilShadows -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Restores the stencil-shadow render state into the scratchpad VIF1 packet
 * and closes the state block.
 */

struct sceVif1Packet;

struct PlatformGlobals {
    char pad_000[0x458];
    unsigned long field_458;    /* 0x458 */
    unsigned long field_460;    /* 0x460 */
};

extern struct PlatformGlobals gplatformGlobals;
extern void aglPs2RenderBeginState__FP13sceVif1Packet(struct sceVif1Packet *packet);
extern void aglPs2RenderSetState__FP13sceVif1PacketUiUl(struct sceVif1Packet *packet, unsigned int state, unsigned long value);
extern void aglPs2RenderEndState__FP13sceVif1Packet(struct sceVif1Packet *packet);

void Cleanup_RGB__17AglStencilShadows(void)
{
    aglPs2RenderBeginState__FP13sceVif1Packet((struct sceVif1Packet *)0x70000010);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl((struct sceVif1Packet *)0x70000010, 0x4C,
                                                gplatformGlobals.field_458);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl((struct sceVif1Packet *)0x70000010, 0x4E,
                                                gplatformGlobals.field_460);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl((struct sceVif1Packet *)0x70000010, 0x46, 1);
    aglPs2RenderEndState__FP13sceVif1Packet((struct sceVif1Packet *)0x70000010);
}
