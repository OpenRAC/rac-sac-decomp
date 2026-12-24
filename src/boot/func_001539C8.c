/* func_001539C8 -- 368 bytes.
 *
 * A function of the boot executable at 0x001539C8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Updates the streams of the system and measures the time this takes. Calls
 * method 11 of every entry of the first list whose word at 0x5C is 0; the lock
 * of the lists is released during the call, so the position is kept in the
 * system. Then sets flag 0x40 of the entries of the second list that have flag
 * 8 or a voice whose word at 0x5C is not 0, and of their current sub-entry.
 * Returns 0.
 */

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
} Node;
typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self);
} Method;
typedef struct Voice {
    char pad_00[0x4C];
    Method *methods;
    char pad_50[0xC];
    int unk_5C;
} Voice;
typedef struct Sound Sound;
struct Sound {
    char pad_000[0x38];
    int flags;
    char pad_03C[0x44];
    Sound **items;
    Sound *current;
    char pad_088[0xC];
    int index;
    char pad_098[0xAC];
    Voice *voice;
};
typedef struct System {
    char pad_000[0xCE0];
    Node voices;
    Node *position;
    Node *following;
    Node sounds;
    char pad_D00[0x130];
    void *updateLock;
    void *listLock;
    int timer[1];
} System;

extern int func_0014A258(void *lock);
extern int func_0014A2C0(void *lock);
extern int func_0015D090(void *timer);
extern int func_0015D0C0(void *timer, int weight);

int func_001539C8(System *self)
{
    Node *node;
    func_0015D090(self->timer);
    func_0014A258(self->listLock);
    self->position = self->voices.next;
    while (self->position != &self->voices) {
        Voice *voice = self->position->data;
        self->following = self->position->next;
        func_0014A2C0(self->listLock);
        func_0014A258(self->updateLock);
        if (!voice->unk_5C) voice->methods[11].call((char *)voice + voice->methods[11].delta);
        func_0014A2C0(self->updateLock);
        func_0014A258(self->listLock);
        self->position = self->following;
    }
    self->following = 0;
    func_0014A2C0(self->listLock);
    func_0014A258(self->listLock);
    for (node = self->sounds.next; node != &self->sounds; node = node->next) {
        Sound *sound = node->data;
        if ((sound->voice && sound->voice->unk_5C) || (sound->flags & 8)) {
            sound->flags |= 0x40;
            if (sound->items) {
                Sound *item = sound->current;
                if (!item) item = sound->items[sound->index];
                if (item) item->flags |= 0x40;
            }
        }
    }
    func_0014A2C0(self->listLock);
    func_0015D0C0(self->timer, 95);
    return 0;
}
