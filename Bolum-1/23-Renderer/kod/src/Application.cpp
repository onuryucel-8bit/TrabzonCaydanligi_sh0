#include "Application.h"

Application::Application()
    :m_window(new Window(800, 600, "Trabzon Caydanligi"))
{
    
}

void Application::run()
{
    if (init() == false)
    {
        return;
    }

    //=================================================//
    //tanimlar
    using Clock = std::chrono::steady_clock;
    using Duration = std::chrono::duration<float>;
    using TimePoint = std::chrono::steady_clock::time_point;

    TimePoint previousTime = Clock::now();
    //=================================================//

    while (f_running)
    {
        //------------Delta time--------------------//
        TimePoint currentTime = Clock::now();

        Duration deltaTime = currentTime - previousTime;

        previousTime = currentTime;

        dt = deltaTime.count();
        FPS = 1.0f / dt;
        //------------------------------------------//

        inputs(dt);
        update(dt);

        draw();
        drawImgui();

        SDL_GL_SwapWindow(m_window->m_window);

        RenderState::reset();
    }
}

void Application::draw()
{
    m_renderer.clearColorBuffer(0.1f, 0.1f, 0.1f, 1.0f);
    m_renderer.clear();

    //glm::mat4x4 view = m_renderer.m_camera.getView();
    //m_mazgal.draw(view, m_projection, GL_LINES);
     
    //m_renderer.draw(m_mazgal, GL_LINES);

    //kubu ciz
    //m_renderer.draw(m_object, GL_TRIANGLES);        

    m_renderer.draw(m_cube);    

    //glad_glDisable(GL_CULL_FACE);
    //cimen ciz
    //m_cimen.draw(view, m_projection, GL_TRIANGLES);
    //glad_glEnable(GL_CULL_FACE);
      
    //isik.drawMarkers(view, m_projection);    
}
 
void Application::drawImgui()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    ImGui::DockSpaceOverViewport(
        0,
        ImGui::GetMainViewport(),
        ImGuiDockNodeFlags_PassthruCentralNode
    );

    //===================================================//
    //===================================================//
    //===================================================//
    ImGui::Begin("Isik");

    //ImGui::DragFloat("isik.X", &isik[0].getPosition().x, 0.1f);
    //ImGui::DragFloat("isik.Y", &isik[0].getPosition().y, 0.1f);
    //ImGui::DragFloat("isik.Z", &isik[0].getPosition().z, 0.1f);

    ImGui::SliderFloat("isikRengi.r", &m_isikRengi.x, 0.0f, 1.0f);
    ImGui::SliderFloat("isikRengi.g", &m_isikRengi.y, 0.0f, 1.0f);
    ImGui::SliderFloat("isikRengi.b", &m_isikRengi.z, 0.0f, 1.0f);

    ImGui::SliderFloat("objeRengi.x", &objeRengi.x, 0.0f, 1.0f);
    ImGui::SliderFloat("objeRengi.y", &objeRengi.y, 0.0f, 1.0f);
    ImGui::SliderFloat("objeRengi.z", &objeRengi.z, 0.0f, 1.0f);
    
    /*ImGui::SliderFloat("u_ambient.x", &isik[0].getAmbient().x, 0.0f, 1.0f);
    ImGui::SliderFloat("u_ambient.y", &isik[0].getAmbient().y, 0.0f, 1.0f);
    ImGui::SliderFloat("u_ambient.z", &isik[0].getAmbient().z, 0.0f, 1.0f);
    
    ImGui::SliderFloat("getDiffuse.x", &isik[0].getDiffuse().x, 0.0f, 1.0f);
    ImGui::SliderFloat("getDiffuse.y", &isik[0].getDiffuse().y, 0.0f, 1.0f);
    ImGui::SliderFloat("getDiffuse.z", &isik[0].getDiffuse().z, 0.0f, 1.0f);

    ImGui::SliderFloat("getSpec.x", &isik[0].getSpec().x, 0.0f, 1.0f);
    ImGui::SliderFloat("getSpec.y", &isik[0].getSpec().y, 0.0f, 1.0f);
    ImGui::SliderFloat("getSpec.z", &isik[0].getSpec().z, 0.0f, 1.0f);

    ImGui::SliderFloat("m_UpConstant", &isik[0].getUpConstant(),   0.1f, 2.0f);
    ImGui::SliderFloat("m_constant", &isik[0].getConstant(),       0.1f, 2.0f);
    ImGui::SliderFloat("m_linear", &isik[0].getLinear(),           0.1f, 2.0f);
    ImGui::SliderFloat("m_quadratic", &isik[0].getQuadratic(),     0.1f, 2.0f);*/
    
    /*if (float* yav = isik.getYav())
    {
        ImGui::SliderFloat("isik.m_yav", yav, -6, 6);
    }*/

    //ImGui::SliderFloat("isik.m_pitch", isik.getPitch(), -6, 6);

    //ImGui::SliderFloat("m_cutOff", isik.getCutOff(), 0.0f, 1.0f);
    //ImGui::SliderFloat("m_outerCutOff", isik.getOuterCutOff(), 0.0f, 1.0f);

    ImGui::End();


    //===================================================//
    //===================================================//
    //===================================================//
    ImGui::Begin("Ucak Motoru");

    ImGui::Text("FPS %f", FPS);
    ImGui::SliderFloat("znear", &m_renderer.m_camera.m_znear, 0.5f, 10.0f);
    ImGui::SliderFloat("zfar", &m_renderer.m_camera.m_zfar, 10.0f, 1000.0f);
    ImGui::Text("drawCalls %d", RenderState::m_drawCalls);
    ImGui::Text("triangle %d", RenderState::m_triangle);

    ImGui::End();


    //===================================================//
    //===================================================//
    //===================================================//
    ImGui::Begin("Kamera");

    ImGui::Text("Kamera.x %f \nKamera.y %f \nKamera.z %f \nKamera.pitch %f \nKamera.yav %f", 
        m_renderer.m_camera.m_position.x, 
        m_renderer.m_camera.m_position.y, 
        m_renderer.m_camera.m_position.z, 
        m_renderer.m_camera.m_pitch, 
        m_renderer.m_camera.m_yav);


    ImGui::SliderFloat("hiz", &m_renderer.m_camera.m_speed, 1.0f, 50000.0f);
    ImGui::SliderFloat("donus hizi", &m_renderer.m_camera.m_rotSpeed, 1.0f, 350.0f);

    ImGui::End();

    //===================================================//
    //===================================================//
    //===================================================//
    ImGui::Begin("Kontrol Paneli");
    
    if (ImGui::Button("Bos Ucgen"))
    {
        glad_glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    }
    
    if (ImGui::Button("Dolu Ucgen"))
    {
        glad_glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }
    
    if (ImGui::Button("Z tamponu aktif"))
    {
        //z tamponunu ac
        glad_glEnable(GL_DEPTH_TEST);
    }
    if (ImGui::Button("Z tamponu kapat"))
    {
        glad_glDisable(GL_DEPTH_TEST);
    }
    if (ImGui::Button("Arka Yuz eleme ac"))
    {
        glad_glEnable(GL_CULL_FACE);
        glad_glCullFace(GL_BACK);
        glad_glFrontFace(GL_CCW);
    }
    if (ImGui::Button("Arka Yuz eleme ac saat yonunde"))
    {
        glad_glEnable(GL_CULL_FACE);
        glad_glCullFace(GL_BACK);
        glad_glFrontFace(GL_CW);
    }
    if (ImGui::Button("Arka Yuz eleme kapat"))
    {
        glad_glDisable(GL_CULL_FACE);
    }
    
    if (ImGui::Button("Model sec"))
    {
        m_fileDialog.Open();
    }
    
    m_fileDialog.Display();
    
    if (m_fileDialog.HasSelected())
    {
        std::vector<Vertex> vertices = loadObj(m_fileDialog.GetSelected().string(), true);
        //m_object.updateVBO(vertices);
    
        m_fileDialog.ClearSelected();
    }
    
    //model bulamadiysa bos yazdir
    const char* preview = modeller.empty()
        ? "HATA: Model Yukleme"
        : modeller[currentItemIndex].c_str();
    
    if (ImGui::BeginCombo("##combo", preview))
    {        
        for (int n = 0; n < static_cast<int>(modeller.size()); n++)
        {
            
            bool is_selected = (currentItemIndex == n);
    
            //secilen objenin indeksini al
            if (ImGui::Selectable(modeller[n].c_str(), is_selected))
            {
                currentItemIndex = n;
    
                std::vector<Vertex> vertices = loadObj(modeller[currentItemIndex]);
                //m_object.updateVBO(vertices);
            }
    
            //modellerden hangisi secildiyse ona odaklan
            if (is_selected)
            {
                ImGui::SetItemDefaultFocus();
            }
        }
    
        ImGui::EndCombo();
    }

    if (ImGui::Button("R##0"))
    {
        m_cube.setPosition() = glm::vec3(0);
    }
    
    ImGui::DragFloat("pozisyon.x", &m_cube.setPosition().x, 0.1f);
    ImGui::DragFloat("pozisyon.y", &m_cube.setPosition().y, 0.1f);
    ImGui::DragFloat("pozisyon.z", &m_cube.setPosition().z, 0.1f);
    
    if (ImGui::Button("R##1"))
    {
        m_cube.setScale() = glm::vec3(1);
    }
    
    ImGui::DragFloat("olcek.x", &m_cube.setScale().x, 0.1f);
    ImGui::DragFloat("olcek.y", &m_cube.setScale().y, 0.1f);
    ImGui::DragFloat("olcek.z", &m_cube.setScale().z, 0.1f);
    
    if (ImGui::Button("R##2"))
    {
        m_cube.setRot() = glm::vec3(0);
    }
    
    ImGui::SliderFloat("alfa.x", &m_cube.setRot().x, -360.0f, 360.0f);
    ImGui::SliderFloat("alfa.y", &m_cube.setRot().y, -360.0f, 360.0f);
    ImGui::SliderFloat("alfa.z", &m_cube.setRot().z, -360.0f, 360.0f);
    
    ImGui::End();
    //===================================================//
    //===================================================//
    //===================================================//
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void Application::update(float dt)
{
    m_renderer.m_projection = glm::perspective(m_renderer.m_camera.m_FOV, static_cast<float>(m_window->width) / static_cast<float>(m_window->height), m_renderer.m_camera.m_znear, m_renderer.m_camera.m_zfar);

    // glm::mat4x4 viewMatrix = m_renderer.m_camera.getView();
    //glm::mat4x4 transform = m_projection * viewMatrix;

    ////mazgal
    //glm::mat4x4 model = m_mazgal.getModelMatrix();
    //glad_glUseProgram(m_mazgal.m_shader->m_programId);

    //m_mazgal.m_shader->setUniform(u_transform, transform * model);
    //
    ////cimen
    //glad_glUseProgram(m_cimen.m_shader->m_programId);
    //model = m_cimen.getModelMatrix();
    //m_cimen.m_shader->setUniform(u_transform, transform * model);

    ////tasima
    //model = m_object.getModelMatrix();


    //------------------------------------------//
        
    //glm::mat3x3 normalMatrix = glm::transpose(glm::inverse(glm::mat3x3(model)));

    //butun isiklar ayni shader i kullaniyor

    //isik.update(viewMatrix, m_projection, normalMatrix, m_renderer.m_camera.m_position, model);
}

void Application::inputs(float dt)
{
    SDL_Event event;

    while (SDL_PollEvent(&event))
    {
        ImGui_ImplSDL3_ProcessEvent(&event);

        switch (event.type)
        {
        case SDL_EVENT_KEY_DOWN:
        {
            switch (event.key.key)
            {
                /*case SDLK_E:
                    m_objId++;

                    if (m_objId >= m_meshMatrixList.size())
                    {
                        m_objId = 0;
                    }
                    break;

                case SDLK_Q:
                    m_objId--;

                    if (m_objId <= 0)
                    {
                        m_objId = m_meshMatrixList.size() - 1;
                    }
                    break;*/

            case SDLK_UP:
                m_renderer.m_camera.m_position.y += dt * m_renderer.m_camera.m_speed;
                break;
            case SDLK_DOWN:
                m_renderer.m_camera.m_position.y -= dt * m_renderer.m_camera.m_speed;
                break;

            case SDLK_C:
                m_renderer.m_camera.m_pitch -= dt * m_renderer.m_camera.m_rotSpeed;
                break;

            case SDLK_V:
                m_renderer.m_camera.m_pitch += dt * m_renderer.m_camera.m_rotSpeed;
                break;

            case SDLK_A:
                m_renderer.m_camera.m_yav += dt * m_renderer.m_camera.m_rotSpeed;
                break;

            case SDLK_D:
                m_renderer.m_camera.m_yav -= dt * m_renderer.m_camera.m_rotSpeed;
                break;

            case SDLK_W:
                m_renderer.m_camera.m_forwardVel = m_renderer.m_camera.m_direction * m_renderer.m_camera.m_speed * dt;
                m_renderer.m_camera.m_position = m_renderer.m_camera.m_position + m_renderer.m_camera.m_forwardVel;
                break;

            case SDLK_S:
                m_renderer.m_camera.m_forwardVel = m_renderer.m_camera.m_direction * m_renderer.m_camera.m_speed * dt;
                m_renderer.m_camera.m_position = m_renderer.m_camera.m_position - m_renderer.m_camera.m_forwardVel;
                break;

            case SDLK_ESCAPE:
                f_running = false;
                break;
            }
            break;

        case SDL_EVENT_QUIT:
            f_running = false;
            break;


        }
        case SDL_EVENT_WINDOW_RESIZED:
        {
            int width = event.window.data1;
            int height = event.window.data2;

            glad_glViewport(0, 0, width, height);
            updateProjection(width, height);
            break;
        }
        }//switch case event.type


    }
}

bool Application::init()
{    
    m_renderer.m_camera.m_pitch = 0;
    m_renderer.m_camera.m_yav = 0;
    m_renderer.m_camera.m_position = glm::vec3(0, 0, -5);
    
    m_renderer.enableDepth();
    

    //Mazgal noktalari olusturuluyor
    std::vector<Vertex> mazgalVeri;

    float size = 30.0f;
    float spacing = 0.5f;

    for (float i = -size; i <= size; i += spacing)
    {
        Vertex v1, v2, v3, v4;

        v1.pos = { -size, 0.0f, i };
        v2.pos = { size, 0.0f, i };

        v3.pos = { i, 0.0f, -size };
        v4.pos = { i, 0.0f,  size };

        mazgalVeri.push_back(v1);
        mazgalVeri.push_back(v2);

        mazgalVeri.push_back(v3);
        mazgalVeri.push_back(v4);
    }

    //m_mazgal.init(shaderPath::standart_vertex, shaderPath::standart_frag, mazgalVeri);
    
    isik.init();
    
    float px = -4.5f, pz = 6.0f;

    for (size_t i = 0; i < 5; i++)
    {
        PointLight pl;
        pl.m_pos = { px, 1.5, pz};
        pz -= 3.0f;
        isik.add(pl);
    }

    px = 4.5f;
    pz = 6.0f;
    for (size_t i = 0; i < 5; i++)
    {
        PointLight pl;
        pl.m_pos = { px, 1.5, pz };
        pz -= 3.0f;
        isik.add(pl);
    }    

    //m_object.init(std::string(objPath::kupKaplama_standart1x1),"container2.png","container2_specular.png", isik.m_shader);           
    
    glm::vec2 pos = glm::vec2(1.0f, 2.0f);
    size = 1.0f;

    std::vector<Vertex> vert =
    {
        //sol ust
        { glm::vec3(pos.x,  pos.y, 0.0f),               glm::vec3(0, 0, 0), glm::vec2(0.0f, 1.0f) },
        //sag alt
        { glm::vec3(pos.x - size, pos.y - size, 0.0f),  glm::vec3(0, 0, 0), glm::vec2(1.0f, 0.0f) },
        //sag ust
        { glm::vec3(pos.x - size, pos.y, 0.0f),         glm::vec3(0, 0, 0), glm::vec2(1.0f, 1.0f) },
        //sol ust
        { glm::vec3(pos.x,  pos.y, 0.0f),               glm::vec3(0, 0, 0), glm::vec2(0.0f, 1.0f) },
        //sol alt
        { glm::vec3(pos.x,  pos.y - size, 0.0f),        glm::vec3(0, 0, 0), glm::vec2(0.0f, 0.0f) },
        //sag alt
        { glm::vec3(pos.x - size, pos.y - size, 0.0f),  glm::vec3(0, 0, 0), glm::vec2(1.0f, 0.0f) }
    };

    //m_cimen.init(shaderPath::blend_vertex, shaderPath::blend_frag, std::string(TexturePath::blending_transparent_window), vert);

    //m_object.m_mesh.vbo.getData();

    return true;
}

void Application::updateProjection(int width, int height)
{
    if (height == 0)
    {
        return;
    }

    m_window->width = width;
    m_window->height = height;

    float aspect = static_cast<float>(width) / static_cast<float>(height);

    m_renderer.m_projection = glm::perspective(m_renderer.m_camera.m_FOV, aspect, m_renderer.m_camera.m_znear, m_renderer.m_camera.m_zfar);
}
