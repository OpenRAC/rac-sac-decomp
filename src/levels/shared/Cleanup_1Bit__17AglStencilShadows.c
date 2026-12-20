/* Cleanup_1Bit__17AglStencilShadows -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Restores the one-bit stencil-shadow render state into the scratchpad VIF1
 * packet and closes the state block.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Cleanup_RGB__17AglStencilShadows.c.
 */

struct sceVif1Packet;

extern unsigned long D_FE_00226978;
extern void aglPs2RenderBeginState__FP13sceVif1Packet(struct sceVif1Packet *packet);
extern void aglPs2RenderSetState__FP13sceVif1PacketUiUl(struct sceVif1Packet *packet, unsigned int state, unsigned long value);
extern void aglPs2RenderEndState__FP13sceVif1Packet(struct sceVif1Packet *packet);

void Cleanup_1Bit__17AglStencilShadows(void)
{
    aglPs2RenderBeginState__FP13sceVif1Packet((struct sceVif1Packet *)0x70000010);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl((struct sceVif1Packet *)0x70000010, 0x4C, D_FE_00226978);
    aglPs2RenderEndState__FP13sceVif1Packet((struct sceVif1Packet *)0x70000010);
}
