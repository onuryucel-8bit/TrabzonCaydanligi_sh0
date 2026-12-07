#include "Window.h"

//TODO kontrol kisimlarini duzelt
/*
    if (m_window == NULL)
    {
        spdlog::error("Pencere acilamadi");
        //return false;
    }
*/
Window::Window(int width, int height, std::string title)
{
    //SDL_init cagrilmadan derinlik tamponu 24 bit falan olmuyor 16 bitte takili kaliyor
    //sonunda sponza.obj deki hatalar gitti? 20.11.2026
    SDL_Init(SDL_INIT_VIDEO);

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(
        SDL_GL_CONTEXT_PROFILE_MASK,
        SDL_GL_CONTEXT_PROFILE_CORE
    );


    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);


    m_window = SDL_CreateWindow(title.c_str(), width, height, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);

    if (m_window == NULL)
    {
        spdlog::error("Pencere acilamadi");
        //return false;
    }

    m_glContext = SDL_GL_CreateContext(m_window);

    if (m_glContext == NULL)
    {
        spdlog::error("Context zimbirtisi olusturulamadi");
        //return false;
    }

    //glad kontrolu
    if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress))
    {
        spdlog::error("Failed to initialize GLAD");
        //return false;
    }
    //===========================================================================//
    //===========================================================================//
    //===========================================================================//

    spdlog::debug("=====Window.init()==========");
    spdlog::debug("============================");
    int bits = 0;
    SDL_GL_GetAttribute(SDL_GL_DEPTH_SIZE, &bits);
    spdlog::debug("depth bits: {}", bits);
    spdlog::debug("Ekran Karti: {}", (const char*)glad_glGetString(GL_RENDERER));
    spdlog::debug("OpenGL versiyonu:  {}", (const char*)glad_glGetString(GL_VERSION));
    spdlog::debug("============================");

    //===========================================================================//
    //===========================================================================//
    //===========================================================================//

    //cizimi alani
    glad_glViewport(0, 0, width, height);

    //initImgui()    
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    // Enable Docking
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    ImGui_ImplSDL3_InitForOpenGL(m_window, m_glContext);
    ImGui_ImplOpenGL3_Init("#version 330 core");


    

    //arka yuz elemeyi ac
    glad_glEnable(GL_CULL_FACE);
    glad_glCullFace(GL_BACK);
    glad_glFrontFace(GL_CCW);

    //stencil ac
    //glad_glEnable(GL_STENCIL_TEST);
    //glad_glStencilFunc(GL_NOTEQUAL, 1, 0xFF);
    //glad_glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);

    //blend ac
    glad_glEnable(GL_BLEND);
    glad_glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

bool Window::init(int width, int height, std::string title)
{
    //SDL_init cagrilmadan derinlik tamponu 24 bit falan olmuyor 16 bitte takili kaliyor
    //sonunda sponza.obj deki hatalar gitti? 20.11.2026
    SDL_Init(SDL_INIT_VIDEO);

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(
        SDL_GL_CONTEXT_PROFILE_MASK,
        SDL_GL_CONTEXT_PROFILE_CORE
    );


    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);


    m_window = SDL_CreateWindow(title.c_str(), width, height, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);

    if (m_window == NULL)
    {
        spdlog::error("Pencere acilamadi");
        return false;
    }

    m_glContext = SDL_GL_CreateContext(m_window);

    if (m_glContext == NULL)
    {
        spdlog::error("Context zimbirtisi olusturulamadi");
        return false;
    }
        
    //glad kontrolu
    if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress))
    {
        spdlog::error("Failed to initialize GLAD");
        return false;
    }
    //===========================================================================//
    //===========================================================================//
    //===========================================================================//
    
    spdlog::debug("=====Window.init()==========");
    spdlog::debug("============================");
    int bits = 0;
    SDL_GL_GetAttribute(SDL_GL_DEPTH_SIZE, &bits);
    spdlog::debug("depth bits: {}", bits);
    spdlog::debug("Ekran Karti: {}", (const char*)glad_glGetString(GL_RENDERER));
    spdlog::debug("OpenGL versiyonu:  {}", (const char*)glad_glGetString(GL_VERSION));
    spdlog::debug("============================");

    //===========================================================================//
    //===========================================================================//
    //===========================================================================//
   
    //cizimi alani
    glad_glViewport(0, 0, width, height);

    //initImgui()    
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    // Enable Docking
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    ImGui_ImplSDL3_InitForOpenGL(m_window, m_glContext);
    ImGui_ImplOpenGL3_Init("#version 330 core");


    //z tamponunu ac
    glad_glEnable(GL_DEPTH_TEST);

    //arka yuz elemeyi ac
    glad_glEnable(GL_CULL_FACE);
    glad_glCullFace(GL_BACK);
    glad_glFrontFace(GL_CCW);

    //stencil ac
    //glad_glEnable(GL_STENCIL_TEST);
    //glad_glStencilFunc(GL_NOTEQUAL, 1, 0xFF);
    //glad_glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);

    //blend ac
    glad_glEnable(GL_BLEND);
    glad_glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);


    return true;
}