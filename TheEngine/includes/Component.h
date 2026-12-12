#pragma once
#include <Entity.h>

namespace homer {
    class Component
    {
    public:
        virtual ~Component() = default;
        Component() = default;
        Component(homer::Entity* parent);

        virtual void Start() {}
        virtual void Destroy() {}

        homer::Entity* GetEntity() const { return m_Entity; }

    protected:
        homer::Entity* m_Entity = nullptr;
        friend class Entity;
    };
}