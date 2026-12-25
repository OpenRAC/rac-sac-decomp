/* sceGsSetDefStoreImage -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills the packet that reads an image back from GS memory and returns its
 * size in quadwords.
 */

typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct GifTag {
    u64 nloop : 15;  /* 0x00 */
    u64 eop : 1;
    u64 pad : 30;
    u64 pre : 1;
    u64 prim : 11;
    u64 flg : 2;
    u64 nreg : 4;
    u64 regs0 : 4;   /* 0x08 */
    u64 regs1 : 60;
} GifTag;

typedef struct GsRegister {
    u64 value;       /* 0x00 */
    u64 address;     /* 0x08 */
} GsRegister;

typedef struct StoreImage {
    unsigned int vifCode[4];  /* 0x00 */
    GifTag tag;               /* 0x10 */
    GsRegister bitbltbuf;     /* 0x20 */
    GsRegister trxpos;        /* 0x30 */
    GsRegister trxreg;        /* 0x40 */
    GsRegister finish;        /* 0x50 */
    GsRegister trxdir;        /* 0x60 */
} StoreImage;

int sceGsSetDefStoreImage(StoreImage *packet, short sbp, short sbw, short spsm,
                          short x, short y, short w, short h)
{
    packet->vifCode[0] = 0;
    packet->vifCode[1] = 0x06008000;
    packet->vifCode[2] = 0x13000000;
    packet->vifCode[3] = 0x50000006;
    *(u128 *)&packet->tag = 0;
    packet->tag.nloop = 5;
    packet->tag.eop = 1;
    packet->tag.nreg = 1;
    packet->tag.regs0 = 0xE;
    packet->bitbltbuf.value = (u64)sbp | ((u64)sbw << 16) | ((u64)spsm << 24);
    packet->bitbltbuf.address = 0x50;
    packet->trxpos.value = (u64)x | ((u64)y << 16);
    packet->trxpos.address = 0x51;
    packet->trxreg.value = (u64)w | ((u64)h << 32);
    packet->trxreg.address = 0x52;
    packet->finish.value = 0;
    packet->finish.address = 0x61;
    packet->trxdir.value = 1;
    packet->trxdir.address = 0x53;
    __builtin_rac5_sync();
    return 7;
}
