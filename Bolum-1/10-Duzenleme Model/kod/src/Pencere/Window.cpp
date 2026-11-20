#include "Window.h"

bool Window::init()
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
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 32);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);


    m_window = SDL_CreateWindow("Trabzon Caydanligi", 800, 600, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);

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
    

    //ulan debug ile calistiriyorum aloooo visual studio 
//#ifdef _DEBUG
    int bits = 0;
    SDL_GL_GetAttribute(SDL_GL_DEPTH_SIZE, &bits);
    spdlog::debug("depth bits: {}", bits);
    //#endif
    spdlog::debug("GL_RENDERER: {}", (const char*)glGetString(GL_RENDERER));
    spdlog::debug("GL_VERSION:  {}", (const char*)glGetString(GL_VERSION));




    GLint depthBits = 0;
    GLint stencilBits = 0;

    glGetIntegerv(GL_DEPTH_BITS, &depthBits);
    glGetIntegerv(GL_STENCIL_BITS, &stencilBits);

    spdlog::debug("Actual depth bits: {}", depthBits);
    spdlog::debug("Actual stencil bits: {}", stencilBits);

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

    return true;
}