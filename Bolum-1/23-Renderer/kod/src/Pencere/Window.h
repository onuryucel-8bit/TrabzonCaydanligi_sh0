#pragma once

#include "pch.h"

class Window
{
public:
	Window(int width, int height, std::string title);
	bool init(int width, int height, std::string title);

	SDL_Window* m_window = nullptr;
	SDL_GLContext m_glContext = nullptr;
	int width = 800;
	int height = 600;
};