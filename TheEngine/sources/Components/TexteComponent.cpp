#include "Engine.h"
#include "TexteComponent.h"

TexteComponent::TexteComponent(const std::string& texte, int fontSize, int x, int y) : m_texte(texte), m_fontSize(fontSize), m_x(x), m_y(y)
{

}

void TexteComponent::Start()
{
	m_fontId = homer::Engine::Get()->gfx()->LoadFont("Assets/Fonts/Inter-VariableFont.ttf", m_fontSize);
}

void TexteComponent::Draw()
{

    homer::Engine::Get()->gfx()->DrawString(
            m_texte,
            m_fontId, 
            m_x, 
            m_y, 
            { 0, 0, 255, 255 }
        );
}
