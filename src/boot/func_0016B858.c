/* func_0016B858 -- 652 bytes.
 *
 * A function of the boot executable at 0x0016B858; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Shuts an output object down: sends the default settings and the command 1,
 * closes the semaphore, releases the four pairs of buffers with their locks,
 * the group and the memory of its channels, the buffer of the voices and the
 * pool of sound memory. The four flags at 0x2A8 are set by the message handler
 * func_0016C028 and are volatile for that reason. The results of the
 * calls that send the settings, fetch the channels and release the parts are
 * ignored. Returns the
 * result of func_00174730 or the first error.
 */

typedef struct Group Group;

typedef struct Pool {
    char pad_000[0x14C];
    int blockSize;              /* 0x14C */
} Pool;

typedef struct Settings {
    int values[31];
} Settings;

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
    int remoteBlocks[4];        /* 0x278 */
    unsigned int remoteBuffers[4]; /* 0x288 */
    void *locks[4];             /* 0x298 */
    volatile int ready[4];      /* 0x2A8 */
    void *semaphore;            /* 0x2B8 */
    int voiceBlock;             /* 0x2BC */
    unsigned int voiceBuffer;   /* 0x2C0 */
    int positions[64];          /* 0x2C4 */
    Voice voices[48];           /* 0x3C4 */
    int unk_CC4;                /* 0xCC4 */
    int unk_CC8;                /* 0xCC8 */
} Output;

typedef struct Globals {
    int unk_00;
    void *pool;                 /* 0x04 */
} Globals;

typedef struct Channel Channel;

extern Globals *D_001B7E50;
extern const char D_00202330[];
extern const Settings D_00202348;
extern void func_00138E28(Pool *pool);
extern void func_00138FD8(void *pool, void *block, const char *file, int line, unsigned int type);
extern int func_0014A1E8(void *lock);
extern int func_0014A400(void *semaphore);
extern int func_00160E10(Group *group);
extern int func_00160FB0(Group *group, int index, Channel **channel);
extern int func_0016BE68(Output *self, Settings *settings);
extern int func_00174730(void);
extern int func_00174948(int block);
extern int func_00174988(int port, int type, void *data, int size, void *source,
                         void *destination, int length, int wait);

int func_0016B858(Output *self)
{
    Settings settings = D_00202348;
    Channel *channels;
    int result;
    int i;

    func_0016BE68(self, &settings);
    result = func_00174988(0, 1, 0, 0, 0, 0, 0, 1);
    if (result) return result;
    result = func_0014A400(self->semaphore);
    if (result) return result;
    for (i = 0; i < 4; i++) {
        if (self->blocks[i]) {
            func_00138FD8(D_001B7E50->pool, self->blocks[i], D_00202330, 818, 0);
            self->blocks[i] = 0;
            self->buffers[i] = 0;
        }
        if (self->remoteBlocks[i]) {
            func_00174948(self->remoteBlocks[i]);
            self->remoteBuffers[i] = 0;
            self->remoteBlocks[i] = 0;
        }
        if (self->locks[i]) {
            func_0014A1E8(self->locks[i]);
            self->locks[i] = 0;
        }
        self->ready[i] = 0;
    }
    func_00160FB0(self->ownGroup, 0, &channels);
    func_00160E10(self->ownGroup);
    func_00138FD8(D_001B7E50->pool, channels, D_00202330, 846, 0);
    if (self->voiceBuffer) {
        func_00174948(self->voiceBlock);
        self->voiceBlock = 0;
        self->voiceBuffer = 0;
    }
    func_00138E28(&self->pool);
    return func_00174730();
}
