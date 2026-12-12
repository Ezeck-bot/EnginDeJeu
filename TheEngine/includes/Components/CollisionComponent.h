#pragma once
#include "Component.h"

#include <string>

namespace homer {

	class Entity;
	class CollisionComponent;

	class CollisionComponent: public homer::Component {
	public:
		CollisionComponent(const std::string& tag, float w, float h);
		virtual ~CollisionComponent() = default;

		void Start() override;
		void Destroy() override;

		virtual void OnCollision(Entity* other);

		const std::string& GetTag() const { return m_tag; }
		float GetW() const { return m_w; }
		float GetH() const { return m_h; }

		// Position de l'Entity
		float GetX() const;
		float GetY() const;

		bool IsActive() const;

	private:
		std::string m_tag;
		float m_w = 0.0f;
		float m_h = 0.0f;
	};
}
