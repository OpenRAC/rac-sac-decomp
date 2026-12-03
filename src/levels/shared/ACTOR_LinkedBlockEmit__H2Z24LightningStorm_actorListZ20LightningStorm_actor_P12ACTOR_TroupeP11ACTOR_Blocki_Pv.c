/* Move one record from the free chain to the used chain. */

struct ACTOR_Troupe;

struct ActorRecord {
    unsigned char prefix[0x78];
    struct ActorRecord *next;
};

struct ActorChain {
    struct ActorRecord *used;
    struct ActorRecord *free;
};

struct ACTOR_Block {
    unsigned char prefix[0xC];
    struct ActorChain *records;
    unsigned int usedCount;
};

void *ACTOR_LinkedBlockEmit__H2Z24LightningStorm_actorListZ20LightningStorm_actor_P12ACTOR_TroupeP11ACTOR_Blocki_Pv(
    struct ACTOR_Troupe *troupe, struct ACTOR_Block *block, int index)
{
    struct ActorChain *chain = block->records;
    struct ActorRecord *record = chain->free;

    chain->free = record->next;
    record->next = chain->used;
    chain->used = record;
    ++block->usedCount;
    return record;
}
