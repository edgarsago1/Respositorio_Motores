#include "../../../include/Engine/Components/ObstacleComponent.hpp"

#include "../../../include/Engine/Components/TransformComponent.hpp"
#include "../../../include/Engine/Components/ColliderComponent.hpp"
void ObstacleComponent::OnCollision(GameObject *other){
    if(!other || !owner) return;
    TransformComponent *transform_other = other->GetComponent<TransformComponent>();
    TransformComponent *transform_owner = owner->GetComponent<TransformComponent>();
    ColliderComponent *collider_other = other->GetComponent<ColliderComponent>();
    ColliderComponent *collider_owner = owner->GetComponent<ColliderComponent>();
    if(!transform_other || !transform_owner || !collider_other || !collider_owner) return;
    Vector2 diferencia1{0.0f, 0.0f};
    Vector2 diferencia2{0.0f, 0.0f};
    Vector2 diferencia_final{0.0f, 0.0f};
    diferencia1 = Vector2{transform_owner->position.x -  (collider_other->size.x + transform_other->position.x), transform_owner->position.y -  (collider_other->size.y + transform_other->position.y) };
    diferencia2 = Vector2{(collider_owner->size.x + transform_owner->position.x) - transform_other->position.x, (collider_owner->size.y + transform_owner->position.y) - transform_other->position.y };
    diferencia_final.x = (std::abs(diferencia1.x ) < std::abs(diferencia2.x )) ? diferencia1.x :  diferencia2.x;
    diferencia_final.y = (std::abs(diferencia1.y ) < std::abs(diferencia2.y )) ? diferencia1.y :  diferencia2.y;
    diferencia_final = (std::abs(diferencia_final.x ) < std::abs(diferencia_final.y )) ? Vector2{diferencia_final.x, 0.0f} : Vector2{0.0f, diferencia_final.y};
    transform_other->Translate(diferencia_final);

}