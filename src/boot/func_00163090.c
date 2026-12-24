/* func_00163090 -- 64 bytes.
 *
 * A function of the boot executable at 0x00163090; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls the method at offset 0x120 of the method table of the first entry of the
 * object's list with the arguments given and returns its result.
 * A second function, at 0x001630C0, initialises a list node: both links point
 * to the node itself and the word after them is 0.
 */

typedef struct Voice Voice;

typedef struct {
    short delta;                                                /* 0x120 */
    short index;
    int (*call)(void *self, int value);                         /* 0x124 */
} Method;

typedef struct {
    char pad_000[0x120];
    Method method;                                              /* 0x120 */
} MethodTable;

struct Voice {
    char pad_000[0x4C];
    const MethodTable *methods;                                 /* 0x04C */
};

typedef struct {
    char pad_000[0x84];
    int voiceCount;                                             /* 0x084 */
    Voice *voices[16];                                          /* 0x088 */
} Channel;

int func_00163090(Channel *self, int value)
{
    Voice *voice = self->voices[0];

    return voice->methods->method.call((char *)voice + voice->methods->method.delta, value);
}

typedef struct Node {
    struct Node *next;                                          /* 0x000 */
    struct Node *previous;                                      /* 0x004 */
    int unk_08;                                                 /* 0x008 */
} Node;

void func_001630C0(Node *self)
{
    self->next = self;
    self->previous = self;
    self->unk_08 = 0;
}
