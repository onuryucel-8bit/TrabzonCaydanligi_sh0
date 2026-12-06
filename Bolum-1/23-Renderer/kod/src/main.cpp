/*
TODO

===21.11.2026===
-vao vbo aciklama satirlarini duzelt
-EBO ekle
================

*/

#include "pch.h"

//stb
#define STB_IMAGE_IMPLEMENTATION

#include "Application.h"

int main()
{   

#ifdef _DEBUG
    spdlog::set_level(spdlog::level::debug);
#endif // _DEBUG

    Application app;
    app.run();
}