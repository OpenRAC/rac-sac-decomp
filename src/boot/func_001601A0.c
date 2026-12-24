/* func_001601A0 -- 624 bytes.
 *
 * A function of the boot executable at 0x001601A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Runs one round of an asynchronous thread. Takes the first sound out of the
 * queue and, depending on its open state, creates it (1) or prepares it (5);
 * stores the result in the request and the new open state, 0 or 2, in the sound
 * and in the one its field 0x90 points to, and calls the callback of the request.
 * Then calls every callback of the thread and returns the first result that is
 * not 0, otherwise 0.
 */

typedef struct Node {
    struct Node *next; /* 0x00 */
    struct Node *prev; /* 0x04 */
    void *data;        /* 0x08 */
} Node;
typedef struct AsyncThread {
    Node node;               /* 0x000 */
    char thread[0x128];      /* 0x00C */
    int running;             /* 0x134 */
    Node queue;              /* 0x138 */
    void *lock;              /* 0x144 */
    int unk_148;             /* 0x148 */
    int busy;                /* 0x14C */
    int unk_150;             /* 0x150 */
    Node callbacks;          /* 0x154 */
} AsyncThread;
typedef struct Request {
    char name[0x200];                     /* 0x000 */
    AsyncThread *thread;                  /* 0x200 */
    char pad_204[0x210 - 0x204];
    const char *memory;                   /* 0x210 */
    char info[0x248 - 0x214];             /* 0x214 */
    int (*callback)(void *sound, int result); /* 0x248 */
    char pad_24C[0x258 - 0x24C];
    void *userData;                       /* 0x258 */
    char pad_25C[0x280 - 0x25C];
    int hasInfo;                          /* 0x280 */
    int result;                           /* 0x284 */
} Request;
typedef struct Sound {
    char pad_000[0x18];
    unsigned int mode;                    /* 0x018 */
    char pad_01C[0x38 - 0x1C];
    unsigned int flags;                   /* 0x038 */
    char pad_03C[0x90 - 0x3C];
    struct Sound *unk_90;                 /* 0x090 */
    int unk_94;                           /* 0x094 */
    char pad_098[0xEC - 0x98];
    void *userData;                       /* 0x0EC */
    char pad_0F0[0xF4 - 0xF0];
    void *system;                         /* 0x0F4 */
    char pad_0F8[0x108 - 0xF8];
    Request *request;                     /* 0x108 */
    int openState;                        /* 0x10C */
} Sound;

extern int func_0014A258(void *lock);
extern int func_0014A2C0(void *lock);
extern int func_00151BE8(Sound *sound, int part, int immediate);
extern int func_001551A8(void *system, const char *name, unsigned int mode, void *info, int a4, Sound **sound);
extern int func_0016FE50(Sound *sound, unsigned int position, int unit);
extern int func_00170230(Sound *sound);

static __inline__ void Node_Remove(Node *self)
{
    self->prev->next = self->next;
    self->next->prev = self->prev;
    self->prev = self;
    self->next = self;
    self->data = 0;
}

static __inline__ Node *Node_GetNext(Node *self)
{
    return self->next;
}

int func_001601A0(AsyncThread *self)
{
    int result = 0;
    Sound *sound = 0;
    Node *callback;

    if (self->running) {
        func_0014A258(self->lock);
        {
            Node *node = self->queue.next;

            if (node != &self->queue) {
                sound = node->data;
                Node_Remove(node);
                self->busy = 1;
            }
        }
        func_0014A2C0(self->lock);
        if (sound) {
            Sound *opened = sound;
            void *system = opened->system;

            if (opened->openState == 1) {
                if (opened->mode & 0x10000800) {
                    result = func_001551A8(system, opened->request->memory, opened->mode,
                                           opened->request->hasInfo ? opened->request->info : 0, 1, &sound);
                } else {
                    result = func_001551A8(system, opened->request->name, opened->mode,
                                           opened->request->hasInfo ? opened->request->info : 0, 1, &sound);
                }
            } else if (opened->openState == 5) {
                result = func_00151BE8(opened, opened->unk_94, 0);
                if (result == 0) {
                    result = func_0016FE50(opened, 0, 2);
                    if (result == 0) result = func_00170230(opened);
                }
            }
            sound->request->thread = 0;
            sound->request->result = result;
            sound->flags |= 1;
            sound->openState = result == 0 ? 0 : 2;
            if (sound->unk_90) sound->unk_90->openState = sound->openState;
            self->busy = 0;
            if (sound->request->hasInfo && sound->request->callback) {
                sound->userData = sound->request->userData;
                sound->request->callback(sound, result);
            }
            sound->flags &= ~1;
            if (self->unk_148) self->unk_150 = 1;
        }
        func_0014A258(self->lock);
        callback = Node_GetNext(&self->callbacks);
        func_0014A2C0(self->lock);
        while (callback != &self->callbacks) {
            result = ((int (*)(void))callback->data)();
            if (result != 0) return result;
            func_0014A258(self->lock);
            callback = Node_GetNext(callback);
            func_0014A2C0(self->lock);
        }
    }
    return 0;
}
