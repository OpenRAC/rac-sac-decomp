struct TimedObject {
    unsigned char reserved[0x70];
    float timer;
};

void GadgetBotChallenge_Update__FP4Mobyf(struct TimedObject *object, float elapsed)
{
    object->timer = object->timer + 0.033333335f;
}
