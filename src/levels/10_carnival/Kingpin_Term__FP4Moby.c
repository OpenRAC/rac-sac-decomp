/* Kingpin_Term__FP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unlinks the record from its list neighbours, then destroys the attached
 * spotlight when present.
 */

extern void Spotlight_Destroy__FP9Spotlight(void *);

struct Node {
    struct Node *next;          /* 0x00 */
    unsigned char pad04[0x10];
    struct Node *prev;          /* 0x14 */
};

struct Rec {
    unsigned char pad00[8];
    struct Node link;           /* 0x08 */
    unsigned char pad20[0x84];
    void *spot;                 /* 0xA4 */
};

struct Object {
    unsigned char pad00[0x58];
    struct Rec *field_58;
};

void Kingpin_Term__FP4Moby(struct Object *object)
{
    struct Rec *r = object->field_58;
    struct Node *l = &r->link;
    struct Node *prev = l->prev;
    struct Node *next;
    void *spot;

    if (prev != 0) {
        prev->next = l->next;
        next = l->next;
        if (next != 0) {
            next->prev = l->prev;
        }
        l->prev = 0;
    }
    spot = r->spot;
    if (spot != 0) {
        Spotlight_Destroy__FP9Spotlight(spot);
    }
}
