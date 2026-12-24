/* func_0016BE68 -- 372 bytes.
 *
 * A function of the boot executable at 0x0016BE68; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Fills a 32-byte block with values of the object and of the settings, two of
 * them scaled by 256, and hands it to func_00174988 as command 13. Then calls
 * func_00137E38 once for each of the counts at 0xCC4 and 0xCC8 that is not
 * zero, to mark a run of blocks of the pool at 0x108 as used; its
 * start and length are divided by the block length at 0x254. Returns 0. As in
 * the retail code, the block is filled in one local and copied to the one that
 * is sent.
 */

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1C;
} Info;

typedef struct {
    char pad_000[0x100];
    int unk_100;           /* 0x100 */
    char pad_104[0x4];
    char pool[0x14C];      /* 0x108 */
    int blockLength;       /* 0x254 */
    char pad_258[0xA6C];
    int unk_CC4;           /* 0xCC4 */
    int unk_CC8;           /* 0xCC8 */
} Object;

typedef struct {
    char pad_00[0x4];
    int unk_04;            /* 0x04 */
    char pad_08[0x8];
    int unk_10;            /* 0x10 */
    char pad_14[0x3C];
    float unk_50;          /* 0x50 */
    float unk_54;          /* 0x54 */
    char pad_58[0x20];
    int unk_78;            /* 0x78 */
} Settings;

extern void *func_001848AC(void *block, int value, unsigned int size);
extern int func_00174988(int port, int type, void *data, int size, void *source,
                         void *destination, int length, int wait);
extern void func_00137E38(void *pool, int first, int used, int count);

int func_0016BE68(Object *self, Settings *settings)
{
    Info command;
    Info info;

    func_001848AC(&info, 0, sizeof(info));
    info.unk_00 = self->unk_100;
    info.unk_04 = settings->unk_04;
    info.unk_08 = settings->unk_10;
    info.unk_0C = (int)(settings->unk_50 * 256.0f);
    info.unk_10 = (int)(settings->unk_54 * 256.0f);
    info.unk_14 = settings->unk_78;
    info.unk_18 = self->unk_CC4;
    info.unk_1C = self->unk_CC8;
    command = info;
    func_00174988(0, 13, &command, sizeof(command), 0, 0, 0, 0);

    if (self->unk_CC4)
        func_00137E38(self->pool, 0x1E0000 / self->blockLength, 1,
                      0x20000 / self->blockLength);
    if (self->unk_CC8)
        func_00137E38(self->pool, 0x1C0000 / self->blockLength, 1,
                      0x20000 / self->blockLength);
    return 0;
}
