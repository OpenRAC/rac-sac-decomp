/* Adapted from GCSFRAG_ActorDestroy in OpenRAC/rac5-sm-decomp. */

struct GCSASTEROID_Actor;

struct ActorGroup {
    struct ActorGroup *next;
    unsigned char reserved[8];
    unsigned char *items;
    int count;
};

struct ActorTroupe {
    unsigned char reserved[8];
    struct ActorGroup *groups;
};

extern void GCS_AsteroidDestroy__FP17GCSASTEROID_Actor(struct GCSASTEROID_Actor *actor);

void GCSASTEROID_ActorDestroy__FP12ACTOR_Troupe(struct ActorTroupe *troupe)
{
    struct ActorGroup *group = troupe->groups;
    unsigned char *item;
    unsigned char *end;

    if (group != 0) {
        do {
            item = group->items;
            end = item + group->count * 0x58;
            do {
                GCS_AsteroidDestroy__FP17GCSASTEROID_Actor((struct GCSASTEROID_Actor *)item);
                item += 0x58;
            } while (item != end);
            group = group->next;
        } while (group != 0);
    }
}
