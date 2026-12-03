/* Adapted from GCSFRAG_ActorDestroy in OpenRAC/rac5-sm-decomp. */

struct GCS_EnemyBombActor;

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

extern void GCS_EnemyBombDestroy__FP18GCS_EnemyBombActor(struct GCS_EnemyBombActor *actor);

void GCS_EnemyBombActorDestroy__FP12ACTOR_Troupe(struct ActorTroupe *troupe)
{
    struct ActorGroup *group = troupe->groups;
    unsigned char *item;
    unsigned char *end;

    if (group != 0) {
        do {
            item = group->items;
            end = item + group->count * 0x64;
            do {
                GCS_EnemyBombDestroy__FP18GCS_EnemyBombActor((struct GCS_EnemyBombActor *)item);
                item += 0x64;
            } while (item != end);
            group = group->next;
        } while (group != 0);
    }
}
