#pragma once

#include "pch.h"

#include "Vertex.h"

#define DEBUG_OBJ_LOAD

std::vector<Vertex> loadObj(std::string model, bool fromFile = false);

inline static size_t s_OBJ_index = 0;