struct FireCard {
    unsigned char reserved[0x18];
    struct FireCard *next;
    struct FireCard *previous;
};

struct AnimatedFire {
    unsigned char reserved[8];
    struct FireCard batches[32];
    unsigned int field_408;
    unsigned int count;
};

void Add__12AnimatedFireP16AnimatedFireCardi(
    struct AnimatedFire *animation, struct FireCard *card, int index)
{
    struct FireCard *batch = &animation->batches[index];
    struct FireCard *next = batch->next;

    card->next = next;
    if (next != 0)
        next->previous = card;
    batch->next = card;
    card->previous = batch;
    ++animation->count;
}
