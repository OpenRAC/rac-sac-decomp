/* func_0013EC58 -- 432 bytes.
 *
 * A function of the boot executable at 0x0013EC58; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Brings the place of a channel in the order of importance up to date. The
 * channel is made virtual when its audibility is not above the limit of the
 * system and the system asks for this, except when only its second level can be
 * heard. Nothing is done for a channel with flag 0x100. Its sort key is made
 * from its priority and its audibility; when the key changes, the channel is
 * taken out of the sorted list of the system and put back at the place of the
 * new key. Returns 36 without a system.
 */

typedef struct Node {
    struct Node *next;    /* 0x0 */
    struct Node *prev;    /* 0x4 */
    void *data;           /* 0x8 */
    unsigned int key;     /* 0xC */
} Node;

typedef struct System {
    char pad_000[0x1C];
    int flags;            /* 0x01C */
    char pad_020[0x4C0];
    Node sorted;          /* 0x4E0 */
    char pad_4F0[0x35C];
    float limit;          /* 0x84C */
} System;

typedef struct Group {
    char pad_00[0x4C];
    float real_4C;
    float real_50;
} Group;

typedef struct Channel {
    char pad_000[0x10];
    Node node;            /* 0x010 */
    char pad_020[0xC];
    System *system;       /* 0x02C */
    char pad_030[0x48];
    int flags;            /* 0x078 */
    char pad_07C[4];
    int priority;         /* 0x080 */
    int key;              /* 0x084 */
    char pad_088[8];
    Group *group;         /* 0x090 */
    char pad_094[0xF4];
    float unk_188;
    float unk_18C;
    char pad_190[8];
    float unk_198;
    float unk_19C;
} Channel;

extern int func_00144E98(Channel *channel, float *audibility, int unk);
extern int func_0013EE08(Channel *channel, int isVirtual);

static __inline__ void Remove(Node *node)
{
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = node;
    node->next = node;
    node->key = 0xFFFFFFFF;
    node->data = 0;
}

static __inline__ void InsertBefore(Node *node, Node *place)
{
    node->prev = place->prev;
    node->next = place;
    place->prev = node;
    node->prev->next = node;
}

static __inline__ void SetData(Node *node, void *data)
{
    node->data = data;
}

int func_0013EC58(Channel *self)
{
    float audibility;
    float direct, second;
    int isVirtual = 0;
    int key, oldKey;

    if (self->flags & 0x100) return 0;
    if (!self->system) return 36;
    func_00144E98(self, &audibility, 0);
    direct = (1.0f - self->unk_188) * (1.0f - self->unk_198) * self->group->real_4C;
    second = (1.0f - self->unk_18C) * (1.0f - self->unk_19C) * self->group->real_50;
    if (audibility <= self->system->limit) {
        if (self->system->flags & 0x80) isVirtual = 1;
    }
    if (direct == 0.0f && second > 0.0f) isVirtual = 0;
    func_0013EE08(self, isVirtual);

    oldKey = self->key;
    key = self->priority * 1001 + 1000;
    self->key = key - (int)(audibility * 1000.0f);
    if (self->key != oldKey) {
        Node *node = &self->node;
        Node *head, *place;
        Remove(node);
        head = &self->system->sorted;
        place = head->next;
        do {
            if ((unsigned int)self->key < place->key) {
                node->key = self->key;
                InsertBefore(node, place);
                break;
            }
            place = place->next;
        } while (place->prev != head);
        SetData(&self->node, self);
    }
    return 0;
}
