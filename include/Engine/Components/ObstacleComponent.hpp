#pragma once

#include "../Component.hpp"
#include "../GameObject.hpp"
class ObstacleComponent : public Component{
    public:
        void OnCollision(GameObject *other) override;
};