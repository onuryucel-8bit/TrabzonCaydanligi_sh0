#pragma once

#include <cstdint>

struct RenderState
{
	inline static uint32_t m_drawCalls = 0;
	inline static uint32_t m_triangle = 0;

	static void reset()
	{
		m_drawCalls = 0;
		m_triangle = 0;
	}

};