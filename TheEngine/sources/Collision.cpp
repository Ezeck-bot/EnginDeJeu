#include "Collision.h"
#include "CollisionComponent.h"
#include <algorithm>

namespace homer {

    void homer::Collision::Register(CollisionComponent* comp)
    {
        if (comp == nullptr) return;
        m_compList[comp->GetTag()].push_back(comp);
    }

    void homer::Collision::Unregister(CollisionComponent* comp)
    {
        if (comp == nullptr) return;

        auto it = m_compList.find(comp->GetTag());
        if (it == m_compList.end()) return;

        auto& vec = it->second;
        vec.erase(std::remove(vec.begin(), vec.end(), comp), vec.end());
    }

    bool homer::Collision::IsColliding(const std::string& group, float x, float y, float w, float h)
    {
        return GetColliding(group, x, y, w, h) != nullptr;
    }

    CollisionComponent* Collision::GetColliding(const std::string& group, float x, float y, float w, float h)
    {
        auto it = m_compList.find(group);
        if (it == m_compList.end()) return nullptr;

        for (CollisionComponent* other : it->second)
        {
            if (other == nullptr || !other->IsActive()) continue;

            // Rectangle vs Rectangle (cours page 7-8)
            float ox = other->GetX();
            float oy = other->GetY();
            float ow = other->GetW();
            float oh = other->GetH();

            if (x < ox + ow &&
                x + w > ox &&
                y < oy + oh &&
                y + h > oy)
            {
                return other;   // collision trouvée
            }
        }
        return nullptr;
    }
}
