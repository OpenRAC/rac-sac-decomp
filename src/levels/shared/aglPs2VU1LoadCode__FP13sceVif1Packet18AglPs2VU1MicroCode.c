/* aglPs2VU1LoadCode__FP13sceVif1Packet18AglPs2VU1MicroCode -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends the upload of a VU1 microprogram and its double buffer setup to a packet,
 * unless that program is already loaded.
 */

typedef struct sceVif1Packet sceVif1Packet;

typedef struct {
    void *code;            /* 0x00 */
    unsigned int base;     /* 0x04 */
    unsigned int offset;   /* 0x08 */
    int packetSize;        /* 0x0C */
} VU1Micro;

typedef struct {
    char pad_000[0x424];
    int vu1Code;           /* 0x424 */
} PlatformGlobals;

extern PlatformGlobals gplatformGlobals;
extern VU1Micro D_FE_00108EB0[];
extern void sceVif1PkCall(sceVif1Packet *packet, void *tag, int flags);
extern void sceVif1PkCnt(sceVif1Packet *packet, int flags);
extern void sceVif1PkAddCode(sceVif1Packet *packet, unsigned int code);

void aglPs2VU1LoadCode__FP13sceVif1Packet18AglPs2VU1MicroCode(sceVif1Packet *packet, int code)
{
    if (gplatformGlobals.vu1Code != code) {
        void *program = D_FE_00108EB0[code].code;
        unsigned int base = D_FE_00108EB0[code].base;
        unsigned int offset = D_FE_00108EB0[code].offset;

        gplatformGlobals.vu1Code = code;
        sceVif1PkCall(packet, program, 0);
        sceVif1PkAddCode(packet, 0x13000000);
        sceVif1PkAddCode(packet, 0);
        sceVif1PkCnt(packet, 0);
        sceVif1PkAddCode(packet, 0x13000000);
        sceVif1PkAddCode(packet, base | 0x03000000);
        sceVif1PkAddCode(packet, offset | 0x02000000);
    }
}
