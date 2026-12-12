#include "World.h"
#include <Entity.h>
#include <IScene.h>

namespace homer {
    World::~World()
    {
        Unload();
        for (auto scene : m_scenes) {
            if(scene.second) delete scene.second;
        }
    }
    void World::Update(float dt)
    {
        for (auto entity : m_entityInWorld) {
            entity->Update(dt);
        }
    }

    void World::Draw()
    {
        for (auto entity : m_entityInWorld) {
            entity->Draw();
        }
    }


    //--
    void World::Add(Entity* entity)
    {
	    m_entityInWorld.emplace_back(entity);
	    m_entityMap.emplace(entity->GetName(), entity);
    }

    void World::Remove(Entity* entity)
    {
    }

    Entity* World::Create(const std::string& name)
    {
        Entity* _e = new Entity(name);
        Add(_e);
        return _e;
    }

    Entity* World::Find(const std::string& name)
    {
        if (m_entityMap.count(name) > 0) {
            return m_entityMap[name];
        }

        return nullptr;
    }

    //
    void World::Load(const std::string& scene)
    {
        // on retient la scène qu'on quitte (sauf si on recharge la même)
        if (!m_currentSceneName.empty() && m_currentSceneName != scene)
        {
            m_previousSceneName = m_currentSceneName;
        }

        if (m_scenes.count(scene) > 0) {
            Unload();
            m_currentScene = m_scenes[scene];
			m_currentSceneName = scene;
            m_currentScene->Load();

            //Quand je finis de Load la scene je charge les entity
            for (auto entity : m_entityInWorld) {
                entity->Start();
            }
        }
    }

    void World::InitSceneOrder()
    {
		//map pour les scenes suivante
        m_nextScene["Menu"] = "Niveau1";
        m_nextScene["Niveau1"] = "Niveau2";
        m_nextScene["Niveau2"] = "Niveau3";
        m_nextScene["Niveau3"] = "Fin";

        //map pour les scenes precedente
        m_prevScene["Niveau1"] = "Menu";
        m_prevScene["Niveau2"] = "Niveau1";
        m_prevScene["Niveau3"] = "Niveau2";
        m_prevScene["Fin"] = "Niveau3";
    }

    void World::LoadNext()
    {
        if (m_nextScene.count(m_currentSceneName) > 0) {
            Load(m_nextScene[m_currentSceneName]);
        }
    }

    void World::LoadPrevious()
    {
        if (m_prevScene.count(m_currentSceneName) > 0) {
            Load(m_prevScene[m_currentSceneName]);
        }
    }

    void World::Register(const std::string& name, IScene* scene)
    {
        if (m_scenes.count(name) == 0) {
            m_scenes[name] = scene;
        }
    }

    void World::Unload()
    {
        for (auto entity : m_entityInWorld) {
            entity->Destroy();
            delete entity;
        }
        m_entityInWorld.clear();
        m_entityMap.clear();
        m_currentScene = nullptr;
    }
}
