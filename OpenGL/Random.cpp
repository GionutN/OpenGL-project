#include "Random.h"

static std::mt19937 s_Engine;

float Random::GetFloat(float min, float max)
{
    std::uniform_int_distribution<int> dist(0, INT32_MAX);
    float decimal = dist(s_Engine) / (float)INT32_MAX;
    return decimal * (max - min) + min;
}

int Random::GetInt(int min, int max)
{
    std::uniform_int_distribution<int> dist(min, max);
    return dist(s_Engine);
}

glm::vec3 Random::GetVector(float min, float max)
{
    glm::vec3 res;
    res.x = GetFloat(min, max);
    res.y = GetFloat(min, max);
    res.z = GetFloat(min, max);

    return res;
}

void Random::Init() {
    s_Engine.seed(std::random_device()());
}
