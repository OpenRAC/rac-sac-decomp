/* aglPs2VU1ResetVIFRowCol__FP13sceVif1Packet -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the VIF1 packet words that reset the VU1 row and column registers
 * from a four-word table.
 */

typedef struct sceVif1Packet sceVif1Packet;

extern int sceVif1PkCnt(sceVif1Packet *packet, int flags);
extern void sceVif1PkAddCode(sceVif1Packet *packet, int code);
extern void sceVif1PkAddUpkData32(sceVif1Packet *packet, int data);
extern int D_FE_00108F40[];

void aglPs2VU1ResetVIFRowCol__FP13sceVif1Packet(sceVif1Packet *packet)
{
    sceVif1PkCnt(packet, 0);
    sceVif1PkAddCode(packet, 0x30000000);
    sceVif1PkAddUpkData32(packet, D_FE_00108F40[0]);
    sceVif1PkAddUpkData32(packet, D_FE_00108F40[1]);
    sceVif1PkAddUpkData32(packet, D_FE_00108F40[2]);
    sceVif1PkAddUpkData32(packet, D_FE_00108F40[3]);
    sceVif1PkAddCode(packet, 0x31000000);
    sceVif1PkAddUpkData32(packet, D_FE_00108F40[0]);
    sceVif1PkAddUpkData32(packet, D_FE_00108F40[1]);
    sceVif1PkAddUpkData32(packet, D_FE_00108F40[2]);
    sceVif1PkAddUpkData32(packet, D_FE_00108F40[3]);
}
