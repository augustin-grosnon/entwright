#ifndef RESOURCES_RANDOM_HPP
#define RESOURCES_RANDOM_HPP

#include <random>

namespace ArenaSurvival
{

class Random
{
public:

    auto between(
        float minimum, float maximum
    ) -> float
    {
        return std::uniform_real_distribution{minimum, maximum}(engine_);
    }

private:

    std::mt19937 engine_{std::random_device{}()};
};

} // namespace ArenaSurvival

#endif // RESOURCES_RANDOM_HPP
