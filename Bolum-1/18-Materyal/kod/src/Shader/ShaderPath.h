#pragma once 

//Dosya yollarini yanlis yazarim diye
namespace shaderPath
{
	constexpr std::string_view spotIsik_fragShader = "Isik/spotIsik_fragShader.glsl";
	constexpr std::string_view spotIsik_vertexShader = "Isik/spotIsik_vertexShader.glsl";
	constexpr std::string_view pointLight_frag = "Isik/pointLight_frag.glsl";
	constexpr std::string_view pointLight_vertex = "Isik/pointLight_vertex.glsl";

	constexpr std::string_view standart_frag = "standart_frag.glsl";
	constexpr std::string_view standart_vertex = "standart_vertex.glsl";
	constexpr std::string_view obj_fragShader = "obj_fragShader.glsl";
	constexpr std::string_view obj_vertexShader = "obj_vertexShader.glsl";
}

namespace objPath
{
	constexpr std::string_view kupKaplama_standart1x1 = "kupKaplama_standart1x1.obj";
}