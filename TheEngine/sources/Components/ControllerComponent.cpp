#include "ControllerComponent.h"
#include "AtlasComponent.h"
#include "AnimationComponent.h"
#include "TiledComponent.h"

ControllerComponent::ControllerComponent()
{
    m_currentVolume = m_volumeBase;
}

ControllerComponent::~ControllerComponent()
{
    m_atlas = nullptr;
    m_animation = nullptr;
}

void ControllerComponent::Start()
{
    //musique du jeu
    m_musicId = homer::Engine::Get()->audio()->LoadMusic("Assets/Audio/battleCity.mp3");
    homer::Engine::Get()->audio()->PlayMusic(m_musicId, -1);

    //effet sonore (sfx)
    m_soundId = homer::Engine::Get()->audio()->LoadSound("Assets/Audio/faaah.mp3");

    m_atlas = m_Entity->GetComponent<AtlasComponent>();

    m_animation = m_Entity->GetComponent<AnimationComponent>();

    //map
    homer::Entity* mapEntity = homer::Engine::Get()->world()->Find("Map");
    if (mapEntity != nullptr)
    {
        m_map = mapEntity->GetComponent<TiledComponent>();
    }
}

void ControllerComponent::Update(float dt)
{
    //homer::Entity* fire = homer::Engine::Get()->world()->Find("Bullet_Player");

    //ancienne psosition
    const float oldX = m_Entity->GetX();
    const float oldY = m_Entity->GetY();

    if (homer::Engine::Get()->input()->IsKeyDown((int)Keys::Key_A)) {

        m_Entity->SetPositionX(m_Entity->GetX() - 100.0f * dt);
        m_atlas->SetFrame("gauche");

        //position du player
        m_dirX = -1.0f; m_dirY = 0.0f;

        //orientation image balle
        setFrameBullet("gauche");

    } else if (homer::Engine::Get()->input()->IsKeyDown((int)Keys::Key_W)) {

        m_Entity->SetPositionY(m_Entity->GetY() - 100.0f * dt);
        m_atlas->SetFrame("haut");

        //position du player
        m_dirX = 0.0f; m_dirY = -1.0f;

        //orientation image balle
        setFrameBullet("haut");

    } else if (homer::Engine::Get()->input()->IsKeyDown((int)Keys::Key_S)) {

        m_Entity->SetPositionY(m_Entity->GetY() + 100.0f * dt);
        m_atlas->SetFrame("bas");

        //position du player
        m_dirX = 0.0f; m_dirY = 1.0f;

        //orientation image balle
        setFrameBullet("bas");

    } else if (homer::Engine::Get()->input()->IsKeyDown((int)Keys::Key_D)) {

        m_Entity->SetPositionX(m_Entity->GetX() + 100.0f * dt);
        m_atlas->SetFrame("droite");

        //position du player
        m_dirX = 1.0f; m_dirY = 0.0f;

        //orientation image balle
        setFrameBullet("droite");
    }

    //si je suis bloquer, un mur devant moi je reste ou je suis
    const float w = 26.0f, h = 32.0f;   // taille du char à l'écran
    if (m_map != nullptr && m_map->IsBlocked(m_Entity->GetX(), m_Entity->GetY(), w, h))
    {
        m_Entity->SetPositionX(oldX);
        m_Entity->SetPositionY(oldY);
    }

    if (homer::Engine::Get()->input()->IsKeyUp((int)Keys::SPACE))
    {

        homer::Entity* bullet = FindFreeBullet(); //je récupère une balle libre dans la pool

        if (bullet != nullptr)
        {
            BulletComponent* b = bullet->GetComponent<BulletComponent>();
            if (b != nullptr)
            {
                b->GetEntity()->SetPositionX(m_Entity->GetX() + 12);
                b->GetEntity()->SetPositionY(m_Entity->GetY() + 12); //+12 pour centrer
                b->Fire(m_dirX, m_dirY, "Enemy");
                b->GetEntity()->SetActive(true);
            }
        }
    }

    //pour changer de scene
    //p pour scene suivante
	//q pour scene precedente
    if (homer::Engine::Get()->input()->IsKeyUp((int)Keys::Key_P))
    {
        homer::Engine::Get()->world()->LoadNext();
    }

    if (homer::Engine::Get()->input()->IsKeyUp((int)Keys::Key_Q))
    {
        homer::Engine::Get()->world()->LoadPrevious();
    }

    if (homer::Engine::Get()->input()->IsKeyUp((int)Keys::ESC))
    {

        homer::World* world = homer::Engine::Get()->world();

        if (world->GetCurrentSceneName() == "Aide")
        {
            // on copie le nom : Load modifie m_previousSceneName pendant qu'il s'exécute
            const std::string back = world->GetPreviousSceneName();
            world->Load(back);
        }
        else {
            world->Load("Aide");
        }
    }

    //audio
    if (homer::Engine::Get()->input()->IsKeyDown((int)Keys::Key_K)) {

        homer::Engine::Get()->audio()->PlayMusic(m_musicId);
    }

    if (homer::Engine::Get()->input()->IsKeyDown((int)Keys::Key_I)) {

        homer::Engine::Get()->audio()->PlaySFX(m_soundId, 0);
    }

    if (homer::Engine::Get()->input()->IsKeyDown((int)Keys::Key_O)) {

        homer::Engine::Get()->audio()->PauseMusic();
    }

    if (homer::Engine::Get()->input()->IsKeyDown((int)Keys::Key_R)) {

        homer::Engine::Get()->audio()->ResumeMusic();
    }

    if (homer::Engine::Get()->input()->IsKeyDown((int)Keys::Key_H)) {

        homer::Engine::Get()->audio()->StopMusic();
    }

    ////volume
    if (homer::Engine::Get()->input()->IsKeyDown((int)Keys::Key_J) && m_currentVolume > 0) {

        m_currentVolume--;
        homer::Engine::Get()->audio()->SetVolume(m_currentVolume);
    }

    if (homer::Engine::Get()->input()->IsKeyDown((int)Keys::Key_L) && m_currentVolume < 100) {

        m_currentVolume++;
        homer::Engine::Get()->audio()->SetVolume(m_currentVolume);
    }
}

void ControllerComponent::RegisterBullet(homer::Entity* bullet)
{
    if (bullet != nullptr) m_bullets.push_back(bullet);
}

homer::Entity* ControllerComponent::FindFreeBullet() const
{
    for (homer::Entity* e : m_bullets) {
        if (!e->IsActive()) {
            return e;
        }
    }
    return nullptr;
}

void ControllerComponent::setFrameBullet(const char* frameName)
{
    for (size_t i = 0; i < 10; i++)
    {
        homer::Entity* fire = homer::Engine::Get()->world()->Find("Bullet_Player_" + std::to_string(i));
        fire->GetComponent<AtlasComponent>()->SetFrame(frameName);
    }
}
