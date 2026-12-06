#pragma once

//std lib
#include <iostream>
#include <string>
#include <memory>
#include <algorithm>
#include <cstdint>
#include <utility>

//dosya sistemi
#include <filesystem>
namespace fs = std::filesystem;
#include <fstream>
#include <sstream>

//veri yapilari
#include <vector>
#include <unordered_map>

//glad - glfw - logger
#include <glad/glad.h>

#include <GLFW/glfw3.h>
#include <spdlog/spdlog.h>

//imgui
#include <imgui.h>
#include <imgui_filebrowser.h>
#include <backends/imgui_impl_opengl3.h>

#ifdef cmake_IMGUI_USE_SDL3

#include <SDL3/SDL.h>
	#include <backends/imgui_impl_sdl3.h>

#elif defined(cmake_IMGUI_USE_GLFW)
	#include <GLFW/glfw3.h>
	#include <backends/imgui_impl_glfw.h>

#endif
//GLM
#include <glm/glm/glm.hpp>
#include <glm/glm/gtc/matrix_transform.hpp>
#include <glm/glm/gtc/type_ptr.hpp>

//tiny_obj_loader
#include <tiny_obj_loader.h>

