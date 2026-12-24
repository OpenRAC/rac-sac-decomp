/* func_0015A258 -- 1240 bytes.
 *
 * A function of the boot executable at 0x0015A258; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Creates a sound from a name or a block of memory. Without mode bit 0x10000
 * func_001551A8 does the work at once. With it a sound object is made, with a
 * record of the name, the mode and the extra settings; the record joins a list
 * under its lock and func_0015CFD0 is called to have it loaded later. Returns 78
 * when the system is not initialised, 37 for a bad argument, 62 without an
 * output, 50 for modes or voices that are not available, 43 without memory,
 * another error code of a part, or 0.
 * The output pointer is tested for null again when the address of its state is
 * formed, and the place for the number of voices is tested although it is a
 * local.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)();
} Method;
typedef struct Node Node;
struct Node {
    Node *next;
    Node *prev;
    void *data;
};
typedef struct Globals {
    int unk_00;
    void *pool;                     /* 0x04 */
} Globals;
typedef struct Loader {
    char pad_000[0xC];
    char event[0x12C];              /* 0x00C */
    Node list;                      /* 0x138 */
    void *lock;                     /* 0x144 */
} Loader;
typedef struct Settings {
    int size;                       /* 0x00 */
    char pad_04[0x5C];
    int unk_60;                     /* 0x60 */
    int unk_64;                     /* 0x64 */
    int unk_68;                     /* 0x68 */
} Settings;                         /* 0x6C */
typedef struct Sound Sound;
typedef struct Request {
    char name[0x200];               /* 0x000 */
    Loader *loader;                 /* 0x200 */
    Node node;                      /* 0x204 */
    const char *data;               /* 0x210 */
    Settings settings;              /* 0x214 */
    int hasSettings;                /* 0x280 */
    int unk_284;                    /* 0x284 */
} Request;                          /* 0x288 */
typedef struct OutputState {
    int unk_00;
    int unk_04;                     /* 0x20 of Output */
} OutputState;
typedef struct Output {
    char pad_00[0x1C];
    OutputState state;              /* 0x1C */
    char pad_24[4];
    void *voices2D;                 /* 0x28 */
    char pad_2C[0xC];
    void *voices3D;                 /* 0x38 */
    char pad_3C[8];
    int count2D;                    /* 0x44 */
    int count3D;                    /* 0x48 */
    int countAll;                   /* 0x4C */
    char pad_50[0x74];
    int (*create)(OutputState *state, int a, int b, Sound **out); /* 0xC4 */
} Output;
typedef struct System {
    char pad_000[0x10];
    int initialized;                /* 0x010 */
    char pad_014[0x4DC];
    Output *output;                 /* 0x4F0 */
    int outputType;                 /* 0x4F4 */
    char pad_4F8[0x3C4];
    int unk_8BC;                    /* 0x8BC */
} System;
struct Sound {
    char pad_000[0x18];
    unsigned int mode;              /* 0x018 */
    char pad_01C[0xD8];
    System *system;                 /* 0x0F4 */
    char pad_0F8[0x10];
    Request *request;               /* 0x108 */
    int state;                      /* 0x10C */
    char pad_110[0x20];
    Method *methods;                /* 0x130 */
};

extern Globals *D_001B7E50;
extern const char D_002015C0[];
extern void *func_00139130(void *pool, int size, const char *file, int line, int type);
extern Sound *func_001701D0(void *memory);
extern int func_00160EE8(void *voices, int *count);
extern int func_00157E68(System *self, int type);
extern char *func_00170518(char *to, const char *from, int count);
extern char *func_00153328(char *to, const char *from, int count);
extern int func_00160410(Sound *sound);
extern int func_0014A258(void *lock);
extern int func_0014A2C0(void *lock);
extern int func_0015CFD0(void *event, int value);
extern int func_001551A8(System *self, const char *name, unsigned int mode, Settings *settings, int unk, Sound **out);

static __inline__ int GetVoiceCounts(System *self, int *out2D, int *out3D, int *outAll)
{
    int count2D;
    int count3D;
    int total;
    int result;

    count2D = count3D = 0;
    if (self->initialized) {
        if (self->output) {
            if (self->output->voices2D) {
                result = func_00160EE8(self->output->voices2D, &count2D);
                if (result) return result;
            }
            if (self->output->voices3D) {
                result = func_00160EE8(self->output->voices3D, &count3D);
                if (result) return result;
            }
        }
        total = count3D + count2D;
    } else {
        result = func_00157E68(self, self->outputType);
        if (result) return result;
        count2D = self->output->count2D;
        count3D = self->output->count3D;
        total = self->output->countAll;
    }
    if (out2D) *out2D = count2D;
    if (out3D) *out3D = count3D;
    if (outAll) *outAll = total;
    return 0;
}

static __inline__ Sound *CreateStreamSound(void)
{
    Sound *sound = func_00139130(D_001B7E50->pool, 348, D_002015C0, 8433, 0);
    if (sound) sound = func_001701D0(sound);
    return sound;
}

static __inline__ void AddBefore(Node *node, Node *head)
{
    node->prev = head->prev;
    node->next = head;
    head->prev = node;
    node->prev->next = node;
}

int func_0015A258(System *self, const char *name, unsigned int mode, Settings *settings, Sound **out)
{
    int result;

    if (!self->initialized) return 78;
    if (!out) return 37;
    if (!name && !(mode & 0x400)) return 37;
    if ((mode & 0x10060) == 0x10000) mode |= 0x20;
    if (!(mode & 0x40) && !self->output) return 62;
    if ((mode & 0x100000A0) == 0x10000020) return 50;
    *out = 0;
    if (mode & 0x10000) {
        Sound *sound;
        if (mode & 0x80) {
            Sound *stream = CreateStreamSound();
            if (!stream) return 43;
            *out = stream;
        } else {
            Sound *created = 0;
            int voices = 0;
            if (!(mode & 0x40)) GetVoiceCounts(self, 0, 0, &voices);
            if (voices && self->output->create) {
                self->output->state.unk_04 = 0;
                result = self->output->create(self->output ? &self->output->state : 0, 0, 0, &created);
                self->unk_8BC = 1;
            } else {
                result = 50;
            }
            if (result) return result;
            *out = created;
        }
        sound = *out;
        sound->request = func_00139130(D_001B7E50->pool, sizeof(Request), D_002015C0, 8482, 0);
        if (!sound->request) return 43;
        if (mode & 0x10000800) sound->request->data = name;
        else if (name) {
            if (mode & 0x1000000) func_00170518(sound->request->name, name, 256);
            else func_00153328(sound->request->name, name, 256);
        }
        sound->mode = mode;
        sound->system = self;
        sound->state = 1;
        if (settings) {
            sound->request->settings = *settings;
            sound->request->hasSettings = 1;
            if (settings->unk_60)
                sound->methods[32].call((char *)sound + sound->methods[32].delta, settings->unk_60);
        } else {
            sound->request->hasSettings = 0;
        }
        result = func_00160410(sound);
        if (result) {
            sound->state = 2;
            sound->methods[6].call((char *)sound + sound->methods[6].delta, 1);
            *out = 0;
        } else {
            func_0014A258(sound->request->loader->lock);
            sound->request->node.data = sound;
            AddBefore(&sound->request->node, &sound->request->loader->list);
            func_0014A2C0(sound->request->loader->lock);
            func_0015CFD0(sound->request->loader->event, 0);
        }
    } else {
        result = func_001551A8(self, name, mode, settings, 0, out);
        if (*out && settings && settings->unk_60)
            (*out)->methods[32].call((char *)*out + (*out)->methods[32].delta, settings->unk_60);
    }
    return result;
}
