/* aglPs2RenderSetMtlState__FP13sceVif1PacketRC15AglPs2BlitState -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the blending and the pixel test used to copy one picture to another. The state is not looked at.
 *
 * The retail frame has room for two register values that nothing uses; they are declared here as
 * `registers`.
 */

typedef struct sceVif1Packet sceVif1Packet;
typedef struct AglPs2BlitState AglPs2BlitState;
extern void aglPs2RenderSetState__FP13sceVif1PacketUiUl(sceVif1Packet *packet, unsigned int reg, unsigned long value);

void aglPs2RenderSetMtlState__FP13sceVif1PacketRC15AglPs2BlitState(sceVif1Packet *packet, const AglPs2BlitState *state)
{
    unsigned long registers[2];

    aglPs2RenderSetState__FP13sceVif1PacketUiUl(packet, 0x42, 0x8000000064UL);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(packet, 0x47, 0x31001);
}
