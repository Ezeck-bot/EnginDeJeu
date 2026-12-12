#pragma once
#include "Component.h"
#include "IDrawable.h"

class TexteComponent : public homer::Component, public homer::IDrawable {
public :
    TexteComponent(const std::string& texte, int fontSize, int x, int y);
    virtual void Start() override;
    virtual void Draw() override;

private:
    std::string m_texte;
    size_t m_fontId = 0;
	int m_fontSize = 20;
	int m_x = 120;
	int m_y = 100;
};