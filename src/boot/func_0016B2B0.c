/* func_0016B2B0 -- 1444 bytes.
 *
 * Starts the sound output. Checks the three command numbers given by the
 * caller, installs one handler for each of them, reports the format (48000
 * samples a second), prepares the pool of sound memory and the group with its
 * channels, reserves the four stream buffers on both processors and their
 * locks, and starts the server with the default settings. Returns 0 or an
 * error number.
 */

typedef struct Group {
    char pad_00[0x18];
} Group;

typedef struct Pool {
    char pad_000[0x14C];
    int blockSize;              /* 0x14C */
} Pool;

typedef struct Settings {
    int values[31];
} Settings;

typedef struct Channel {
    char pad_00[0x5C];
} Channel;

typedef struct System {
    char pad_000[0x8A8];
    int unk_8A8;                /* 0x8A8 */
    int unk_8AC;                /* 0x8AC */
    int unk_8B0;                /* 0x8B0 */
    int unk_8B4;                /* 0x8B4 */
} System;

typedef struct Commands {
    int count;                  /* 0x00 */
    int first;                  /* 0x04 */
    int second;                 /* 0x08 */
    int third;                  /* 0x0C */
} Commands;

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
    char voices[0x900];         /* 0x3C4 */
    int unk_CC4;                /* 0xCC4 */
    int unk_CC8;                /* 0xCC8 */
} Output;

typedef struct Globals {
    int unk_00;
    void *pool;                 /* 0x04 */
} Globals;

extern Globals *D_001B7E50;
extern Output *D_001B8104;
extern int D_001B8108;
extern const Settings D_002022B0;
extern const char D_00202330[];

extern void func_00137E38(Pool *pool, int first, int used, int count);
extern void *func_00138058(void *pool, int size, const char *file, int line, unsigned int type, int clear);
extern int func_00138CD8(Pool *pool, void *memory, int size, int blockSize);
extern void *func_00139130(void *pool, int size, const char *file, int line, unsigned int type);
extern int func_00149F08(int *thread);
extern int func_0014A108(void **lock, int isStatic);
extern int func_0014A340(void **semaphore);
extern int func_0014A498(void *semaphore, int flag);
extern Group *func_00160D60(Group *group);
extern int func_00160D80(Group *group, System *system, Output *output, int count);
extern int func_00160F28(Group *group, int index, Channel *channel, int value);
extern int func_0016B858(Output *self);
extern int func_0016BE68(Output *self, Settings *settings);
extern void func_0016C028(void *data, void *user);
extern int func_001711D0(Channel *channel);
extern int func_001741A8(int index, int command, void (*function)(void *, void *), void *user);
extern int func_00174690(int size, int initialize);
extern int func_001748E8(int size);
extern int func_00174988(int port, int type, void *data, int size, void *source, void *destination, int length,
                         int wait);

int func_0016B2B0(Output *self, int driver, unsigned int flags, int *rate, int channels, int *format, int blockSize,
                  int blockCount, int unk_8, int unk_9, Commands *commands)
{
    int count = 48;
    Settings settings = D_002022B0;
    int size = 16;
    int first = 0;
    int second = 1;
    int third = 2;
    int value;
    int result;
    int i;
    int j;
    Group *group;
    Channel *channel;

    func_00149F08(&D_001B8108);
    if (commands) {
        size = commands->count;
        first = commands->first;
        second = commands->second;
        third = commands->third;
        if (size < 3 || first == second || first == third || second == third || first < 0 || second < 0 ||
            third < 0 || first >= size || second >= size || third >= size)
            return 37;
    }
    D_001B8104 = self;
    result = func_00174690(size, 1);
    if (result) return result;
    result = func_001741A8(0, first, func_0016C028, self);
    if (result) return result;
    result = func_001741A8(1, second, func_0016C028, self);
    if (result) return result;
    result = func_001741A8(2, third, func_0016C028, self);
    if (result) return result;

    *format = 5;
    *rate = 48000;
    self->unk_FC = 0xAC440;
    self->unk_F8 = 100;
    self->unk_CC4 = 1;
    self->unk_CC8 = 1;
    self->unk_104 = 0;
    if (flags & 0x80000)
        self->unk_100 = 1;
    else
        self->unk_100 = 0;

    result = func_00138CD8(&self->pool, 0, 0x200000, 0x400);
    if (result) return result;
    func_00137E38(&self->pool, 0, 1, 0x5400 / self->pool.blockSize);

    if (count < self->system->unk_8A8 + self->system->unk_8B0) count = 0;
    if (count > self->system->unk_8AC + self->system->unk_8B4) count = self->system->unk_8AC + self->system->unk_8B4;

    group = func_00138058(D_001B7E50->pool, sizeof(Group), D_00202330, 628, 0, 0);
    if (group) group = func_00160D60(group);
    self->ownGroup = group;
    if (!self->ownGroup) {
        func_0016B858(self);
        return 43;
    }
    result = func_00160D80(self->ownGroup, self->system, self, count);
    if (result) {
        func_0016B858(self);
        return result;
    }
    channel = func_00139130(D_001B7E50->pool, count * sizeof(Channel), D_00202330, 642, 0);
    if (!channel) {
        func_0016B858(self);
        return 43;
    }
    for (i = 0; i < count; i++) {
        if (channel + i) func_001711D0(channel + i);
        func_00160F28(self->ownGroup, i, channel + i, 0);
        self->positions[i] = -1;
    }
    self->group = self->ownGroup;

    for (j = 0; j < 4; j++) {
        self->blocks[j] = func_00138058(D_001B7E50->pool, 0x4010, D_00202330, 666, 0, 0);
        if (!self->blocks[j]) return 43;
        self->buffers[j] = ((unsigned int)self->blocks[j] + 15) & ~15;
        self->remoteBlocks[j] = func_001748E8(0x4010);
        if (!self->remoteBlocks[j]) return 45;
        self->remoteBuffers[j] = ((unsigned int)self->remoteBlocks[j] + 15) & ~15;
        self->ready[j] = 1;
        result = func_0014A108(&self->locks[j], 0);
        if (result) return result;
    }
    result = func_0014A340(&self->semaphore);
    if (result) return result;
    result = func_0014A498(self->semaphore, 0);
    if (result) return result;
    self->voiceBlock = func_001748E8(0x910);
    if (!self->voiceBlock) return 45;
    self->voiceBuffer = ((unsigned int)self->voiceBlock + 15) & ~15;
    value = self->unk_100;
    result = func_00174988(0, 0, &value, 4, 0, 0, 0, 1);
    if (result) return result;
    if (flags & 0x10000) self->unk_CC4 = 0;
    if (flags & 0x20000) self->unk_CC8 = 0;
    return func_0016BE68(self, &settings);
}
