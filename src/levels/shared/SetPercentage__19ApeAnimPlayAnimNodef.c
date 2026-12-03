/* Set the playback time from the fraction of the animation duration. */

struct ApeAnimPlayAnimNode {
    unsigned char prefix[0x38];
    float time;
};

extern float GetDuration__C19ApeAnimPlayAnimNode(const struct ApeAnimPlayAnimNode *node);

void SetPercentage__19ApeAnimPlayAnimNodef(struct ApeAnimPlayAnimNode *node, float fraction)
{
    float duration = GetDuration__C19ApeAnimPlayAnimNode(node);

    node->time = fraction * duration;
}
