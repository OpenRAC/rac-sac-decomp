/* agxSetScissor__Fiiii -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits a VIF packet that sets the GS scissor rectangle inside a
 * begin/end render-state bracket.
 */

extern void aglPs2RenderBeginState__FP13sceVif1Packet(void *value);
extern void aglPs2RenderSetState__FP13sceVif1PacketUiUl(void *value, unsigned int reg, unsigned long data);
extern void aglPs2RenderEndState__FP13sceVif1Packet(void *value);

void agxSetScissor__Fiiii(int x0, int y0, int x1, int y1)
{
    unsigned long scissor;

    aglPs2RenderBeginState__FP13sceVif1Packet((void *)0x70000010);
    scissor = (unsigned long)x0 | ((unsigned long)x1 << 16);
    scissor = scissor | ((unsigned long)y0 << 32);
    scissor = scissor | ((unsigned long)y1 << 48);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl((void *)0x70000010, 0x40, scissor);
    aglPs2RenderEndState__FP13sceVif1Packet((void *)0x70000010);
}
