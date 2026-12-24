/* func_0016BAE8 -- 504 bytes.
 *
 * A function of the boot executable at 0x0016BAE8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sends the state of the 48 voices of an output object with the command 12.
 * The states are copied to a static buffer first. Afterwards takes the new
 * position of each voice whose highest flag bit is clear, and clears all flags
 * of a voice except the highest one, which is cleared as well when bit 0 is
 * set. Counts the updates. Returns 0, or 78 when the system is not ready.
 * As in the retail code, the command data is filled in one local and copied to
 * the one that is sent.
 */

typedef struct Group Group;

typedef struct Pool {
    char pad_000[0x14C];
    int blockSize;              /* 0x14C */
} Pool;

typedef struct System {
    char pad_000[0x10];
    int unk_10;                 /* 0x010 */
    char pad_014[0x894];
    int unk_8A8;          /* 0x8A8 */
    int unk_8AC;          /* 0x8AC */
    int unk_8B0;          /* 0x8B0 */
    int unk_8B4;          /* 0x8B4 */
} System;

typedef struct Voice {
    int unk_00;
    unsigned int flags;         /* 0x04 */
    char pad_08[0x28];
} __attribute__((packed)) Voice;

typedef struct Output {
    char pad_000[0x28];
    Group *group;               /* 0x028 */
    char pad_02C[0x8];
    System *system;             /* 0x034 */
    Group *ownGroup;            /* 0x038 */
    char pad_03C[0xBC];
    int unk_F8;                 /* 0x0F8 */
    int unk_FC;                 /* 0x0FC */
    int unk_100;                /* 0x100 */
    int unk_104;                /* 0x104 */
    Pool pool;                  /* 0x108 */
    void *blocks[4];            /* 0x258 */
    unsigned int buffers[4];    /* 0x268 */
    void *blocks2[4];         /* 0x278 */
    unsigned int buffers2[4]; /* 0x288 */
    void *locks[4];             /* 0x298 */
    int ready[4];               /* 0x2A8 */
    void *semaphore;            /* 0x2B8 */
    void *voiceBlock;        /* 0x2BC */
    unsigned int voiceBuffer;     /* 0x2C0 */
    int positions[64];          /* 0x2C4 */
    Voice voices[48];           /* 0x3C4 */
    int unk_CC4;               /* 0xCC4 */
    int unk_CC8;               /* 0xCC8 */
} Output;

typedef struct VoiceCommand {
    unsigned int voices;        /* 0x00 */
    int *positions;             /* 0x04 */
    int updateCount;            /* 0x08 */
    int unk_0C;                 /* 0x0C */
} VoiceCommand;

typedef struct VoiceBuffer {
    Voice voices[48];
} VoiceBuffer;

extern int D_001B810C;
extern VoiceBuffer D_0028A1E0;
extern int D_0028AAE0[];
extern int func_0014A468(void *semaphore);
extern void *func_001848AC(void *dest, int value, unsigned int size);
extern void func_00190FE0(int mode);
extern int func_00174988(int port, int type, void *data, int size, void *source,
                         void *destination, int length, int wait);

int func_0016BAE8(Output *self)
{
    VoiceCommand packet;
    VoiceCommand command;
    int i;

    if (!self->system->unk_10) return 78;
    func_0014A468(self->semaphore);
    func_001848AC(&command, 0, sizeof(command));
    command.voices = self->voiceBuffer;
    command.positions = D_0028AAE0;
    command.updateCount = D_001B810C;
    packet = command;
    D_0028A1E0 = *(VoiceBuffer *)self->voices;
    func_00190FE0(0);
    func_00174988(0, 12, &packet, sizeof(packet), &D_0028A1E0, (void *)packet.voices, sizeof(D_0028A1E0), 0);
    for (i = 0; i < 48; i++) {
        Voice *voice = &self->voices[i];

        if (!(voice->flags & 0x80000000)) self->positions[i] = D_0028AAE0[i];
        if (voice->flags & 1) voice->flags &= ~0x80000000;
        voice->flags &= 0x80000000;
    }
    D_001B810C++;
    return 0;
}
