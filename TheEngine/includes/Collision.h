#pragma once
#include <map>
#include <string>
#include <vector>

namespace homer {

    class CollisionComponent;

    class Collision {
    public:
        virtual ~Collision() = default;

        void Register(CollisionComponent* comp);

        void Unregister(CollisionComponent* comp);

        bool IsColliding(const std::string& group, float x, float y, float w, float h);

        CollisionComponent* GetColliding(const std::string& group, float x, float y, float w, float h);

    private:
        std::map<std::string, std::vector<CollisionComponent*>> m_compList;
    };

}