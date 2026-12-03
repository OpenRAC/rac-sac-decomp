/* Adapted from GCSFRAG_ActorDestroy in OpenRAC/rac5-sm-decomp. */

struct GCS_PlayerMissileActor;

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

extern void GCS_PlayerMissileDestroy__FP22GCS_PlayerMissileActor(struct GCS_PlayerMissileActor *actor);

void GCS_PlayerMissileActorDestroy__FP12ACTOR_Troupe(struct ActorTroupe *troupe)
{
    struct ActorGroup *group = troupe->groups;
    unsigned char *item;
    unsigned char *end;

    if (group != 0) {
        do {
            item = group->items;
            end = item + group->count * 0x8C;
            do {
                GCS_PlayerMissileDestroy__FP22GCS_PlayerMissileActor((struct GCS_PlayerMissileActor *)item);
                item += 0x8C;
            } while (item != end);
            group = group->next;
        } while (group != 0);
    }
}
