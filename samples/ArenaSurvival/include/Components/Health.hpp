#ifndef COMPONENTS_HEALTH_HPP
#define COMPONENTS_HEALTH_HPP

namespace ArenaSurvival
{

struct Health
{
    int current = 100;

    int maximum = 100;

    float recoveryTime = 0.0F;
};

} // namespace ArenaSurvival

#endif // COMPONENTS_HEALTH_HPP
