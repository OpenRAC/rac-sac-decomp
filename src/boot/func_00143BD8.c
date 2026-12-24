/* func_00143BD8 -- 284 bytes.
 *
 * A function of the boot executable at 0x00143BD8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Fills a record that describes a channel: its first voice, its table of
 * levels, and the values given by a number of query functions. The object at
 * 0x30 is asked for only when the flag 0x20 of the channel is set, and is
 * dropped again when its own flag 0x20 is not set. The function asked for it
 * only returns 50 in this program, so the field stays 0. Returns 0.
 */

typedef struct Real Real;
typedef struct Unit {
    char pad_00[0x104];
    unsigned int flags;
} Unit;
typedef struct Channel {
    char pad_00[0x34];
    Real *reals[16];
    char pad_74[0x4];
    unsigned int flags;
    char pad_7C[0xBC];
    float *levels;
} Channel;
typedef struct ChannelInfo {
    float *levels;
    int unk_04;
    int unk_08;
    int unk_0C;
    Real *real;
    int unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
    int unk_24;
    char pad_28[0x8];
    Unit *unk_30;
    int unk_34;
} ChannelInfo;
extern int func_001452C0(Channel *self, int *out);
extern int func_00145190(Channel *self, int *out, int unit);
extern int func_00143620(Channel *self, int *start, int startUnit, int *end, int endUnit);
extern int func_00145068(Channel *self, int *out);
extern int func_001450A8(Channel *self, int *out);
extern int func_00145390(Channel *self, int *out);
extern int func_00144438(Channel *self, int *out);
extern int func_00143F80(Channel *self, int *out);
extern int func_001451D8(Channel *self, Unit **out);
extern int func_00148738(Unit *self, int index, Unit **input, int unk_0C, int unk_10);

int func_00143BD8(Channel *self, ChannelInfo *info)
{
    Unit *head;
    info->real = self->reals[0];
    info->levels = self->levels;
    info->unk_14 = 0;
    info->unk_18 = 0;
    info->unk_30 = 0;
    func_001452C0(self, &info->unk_34);
    func_00145190(self, &info->unk_04, 2);
    func_00143620(self, &info->unk_08, 2, &info->unk_0C, 2);
    func_00145068(self, &info->unk_14);
    if (!info->unk_14) func_001450A8(self, &info->unk_18);
    func_00145390(self, &info->unk_1C);
    func_00144438(self, &info->unk_20);
    func_00143F80(self, &info->unk_24);
    func_001451D8(self, &head);
    if (head && (self->flags & 0x20)) {
        if (!func_00148738(head, 0, &info->unk_30, 0, 1)) {
            if (info->unk_30 && !(info->unk_30->flags & 0x20)) info->unk_30 = 0;
        }
    }
    return 0;
}
