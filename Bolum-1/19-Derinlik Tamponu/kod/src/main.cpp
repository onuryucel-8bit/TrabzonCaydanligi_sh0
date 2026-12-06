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

#include "Pencere/Window.h"

#include "makroVeTanimlar/TracyLib.h"
#include "Shader/Shader.h"
#include "Shader/ShaderPath.h"

#include "buffer/VertexBufferObject.h"
#include "buffer/VertexArrayObject.h"

#include "Kamera/Camera.h"
#include "Vertex.h"

#include "Mesh.h"
#include "Texture/Texture.h"

#include "Uniforms.h"
#include "Isik/Light.h"
#include "ObjLoader.h"



Window window;

glm::mat4 projection;

using Radian = float;

Radian FOV = glm::radians(45.0f);
float znear = 0.05f;
float zfar = 10000.0f;

Camera m_camera;

//TODO sinif yapisi olustur
//sinif yapisi olusturma usengecliginden isaretci yaptim 
//glad cagrilmadan kurucuyu cagirmak hata veriyor
Shader* mazgalShader;
Shader* zbufferShader;

bool f_running = true;

float FPS = 0;
float dt = 0;
float cameraSpeed = 40.0f;
//====================================================================================//

std::vector<Mesh> meshList;
Texture texture;
Texture specTexture;


int currentTexture = 0;
int lastTexture = 0;
const char* textureid[9] =
{
    "dama.png",
    "tombili.jpg",
    "cizgi.png",
    "colorstone.png",
    "container.jpg",
    "graystone.png",
    "redbrick.png",
    "wall.jpg",
    "wood.png"
};

//====================================================================================//

Light isik[10];

glm::vec3 objeRengi = glm::vec3(1.0f);
glm::vec3 isikRengi = { 1.0f, 1.0f, 1.0f };

//====================================================================================//
//====================================================================================//
//====================================================================================//

ImGui::FileBrowser fileDialog;

std::vector<std::string> modeller = 
{ 
    "apple.obj",
    "bottle_02.obj",    
};

int currentItemIndex = 0;


//====================================================================================//
//====================================================================================//
//====================================================================================//

#pragma region ISLEM

void updateProjection(int width, int height)
{
    if (height == 0)
    {
        return;
    }
    
    window.width = width;
    window.height = height;

    float aspect = static_cast<float>(width) / static_cast<float>(height);

    projection = glm::perspective(FOV, aspect, znear, zfar);
}

void drawImgui()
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
    ImGui::Begin("Kamera");

    ImGui::Text("Kamera.x %f \nKamera.y %f \nKamera.z %f \nKamera.pitch %f \nKamera.yav %f", m_camera.m_position.x, m_camera.m_position.y, m_camera.m_position.z, m_camera.m_pitch, m_camera.m_yav);
    

    ImGui::SliderFloat("hiz", &m_camera.m_speed, 1.0f, 50000.0f);
    ImGui::SliderFloat("donus hizi", &m_camera.m_rotSpeed, 1.0f, 350.0f);        

    ImGui::End();

    //===================================================//
    //===================================================//
    //===================================================//

    ImGui::Begin("Gazete Kagiti");

    if (ImGui::Combo("Kaplamalar", &currentTexture, textureid, IM_ARRAYSIZE(textureid)))
    {
        if (currentTexture != lastTexture)
        {                        
            texture.loadTexture(textureid[currentTexture]);

            lastTexture = currentTexture;
        }
    }

    ImGui::End();
    //===================================================//
    //===================================================//
    //===================================================//
    ImGui::Begin("Isik");

    //ImGui::DragFloat("isik.X", &isik[0].getPosition().x, 0.1f);
    //ImGui::DragFloat("isik.Y", &isik[0].getPosition().y, 0.1f);
    //ImGui::DragFloat("isik.Z", &isik[0].getPosition().z, 0.1f);

    ImGui::SliderFloat("isikRengi.r", &isikRengi.x, 0.0f, 1.0f);
    ImGui::SliderFloat("isikRengi.g", &isikRengi.y, 0.0f, 1.0f);
    ImGui::SliderFloat("isikRengi.b", &isikRengi.z, 0.0f, 1.0f);

    ImGui::SliderFloat("objeRengi.x", &objeRengi.x, 0.0f, 1.0f);
    ImGui::SliderFloat("objeRengi.y", &objeRengi.y, 0.0f, 1.0f);
    ImGui::SliderFloat("objeRengi.z", &objeRengi.z, 0.0f, 1.0f);
    
   /* ImGui::SliderFloat("u_ambient.x", &isik[0].getAmbient().x, 0.0f, 1.0f);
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
    ImGui::SliderFloat("znear", &znear, 0.5f, 10.0f);
    ImGui::SliderFloat("zfar", &zfar, 10.0f, 1000.0f);

    ImGui::End();
    //===================================================//
    //===================================================//
    //===================================================//

#pragma region Kontrol Paneli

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
        fileDialog.Open();
    }
    
    fileDialog.Display();

    if (fileDialog.HasSelected())
    {
        std::vector<Vertex> vertices = loadObj(fileDialog.GetSelected().string(), true);
        meshList[0].updateVBO(vertices);

        fileDialog.ClearSelected();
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
                meshList[0].updateVBO(vertices);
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
        meshList[0].m_pos = glm::vec3(0);
    }

    ImGui::DragFloat("pozisyon.x", &meshList[0].m_pos.x, 0.1f);
    ImGui::DragFloat("pozisyon.y", &meshList[0].m_pos.y, 0.1f);
    ImGui::DragFloat("pozisyon.z", &meshList[0].m_pos.z, 0.1f);

    if (ImGui::Button("R##1"))
    {
        meshList[0].m_scale = glm::vec3(1);
    }

    ImGui::DragFloat("olcek.x", &meshList[0].m_scale.x, 0.1f);
    ImGui::DragFloat("olcek.y", &meshList[0].m_scale.y, 0.1f);
    ImGui::DragFloat("olcek.z", &meshList[0].m_scale.z, 0.1f);

    if (ImGui::Button("R##2"))
    {
        meshList[0].m_rot = glm::vec3(0);
    }

    ImGui::SliderFloat("alfa.x", &meshList[0].m_rot.x, -360.0f, 360.0f);
    ImGui::SliderFloat("alfa.y", &meshList[0].m_rot.y, -360.0f, 360.0f);
    ImGui::SliderFloat("alfa.z", &meshList[0].m_rot.z, -360.0f, 360.0f);

    ImGui::End();
     
#pragma endregion

    //===================================================//
    //===================================================//
    //===================================================//
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void draw()
{    
    glad_glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glad_glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    //texture.bind();
    //specTexture.bind();
    meshList[0].draw(*zbufferShader);

    /*for (size_t i = 0; i < 10; i++)
    {
        isik[i].draw();        
    }*/

    //Mazgal
    glad_glUseProgram(mazgalShader->m_programId);

    glad_glBindVertexArray(meshList[1].vao.m_id);
    glad_glDrawArrays(GL_LINES, 0, meshList[1].m_vertices.size());
}

void inputs(float dt)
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
                m_camera.m_position.y += dt * cameraSpeed;
                break;
            case SDLK_DOWN:
                m_camera.m_position.y -= dt * cameraSpeed;
                break;

            case SDLK_C:
                m_camera.m_pitch -= dt * m_camera.m_rotSpeed;
                break;

            case SDLK_V:
                m_camera.m_pitch += dt * m_camera.m_rotSpeed;
                break;

            case SDLK_A:
                m_camera.m_yav += dt * m_camera.m_rotSpeed;
                break;

            case SDLK_D:
                m_camera.m_yav -= dt * m_camera.m_rotSpeed;
                break;

            case SDLK_W:
                m_camera.m_forwardVel = m_camera.m_direction * m_camera.m_speed * dt;
                m_camera.m_position = m_camera.m_position + m_camera.m_forwardVel;
                break;

            case SDLK_S:
                m_camera.m_forwardVel = m_camera.m_direction * m_camera.m_speed * dt;
                m_camera.m_position = m_camera.m_position - m_camera.m_forwardVel;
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
}//inputs(float dt)

glm::mat4x4 getWorldMatrix(glm::vec3 pos, glm::vec3 rot, glm::vec3 scale)
{
    //------------------------------------------//
    //T * Rz * Ry * Rx * S

    //tasima
    glm::mat4x4 model = glm::translate(glm::mat4x4(1.0f), pos);

    //dondurme
    model = glm::rotate(model, glm::radians(rot.z), glm::vec3(0, 0, 1));
    model = glm::rotate(model, glm::radians(rot.y), glm::vec3(0, 1, 0));
    model = glm::rotate(model, glm::radians(rot.x), glm::vec3(1, 0, 0));

    //olcekleme
    return glm::scale(model, scale);
    //------------------------------------------//
}

void update(float dt)
{    
    //isik[0].setColor(isikRengi);

    glm::mat4x4 model = getWorldMatrix(meshList[0].m_pos, meshList[0].m_rot, meshList[0].m_scale);        

    //kamera
    //=============================================//
    glm::vec3 target(0.0f, 0.0f, 1.0f);
    glm::vec3 upDirection(0.0f, 1.0f, 0.0f);
    glm::mat4x4 cameraRot_yaw = glm::rotate(glm::mat4x4(1.0f), m_camera.m_yav, glm::vec3(0.0f, 1.0f, 0.0f));
    glm::mat4x4 cameraRot_pitch = glm::rotate(cameraRot_yaw, m_camera.m_pitch, glm::vec3(1.0f, 0.0f, 0.0f));

    m_camera.m_direction = glm::vec3(cameraRot_pitch * glm::vec4(target, 0.0f));

    target = m_camera.m_position + m_camera.m_direction;
    glm::mat4 viewMatrix = glm::lookAt(m_camera.m_position, target, upDirection);

    //=============================================//
    projection = glm::perspective(FOV, static_cast<float>(window.width) / static_cast<float>(window.height), znear, zfar);
    //=============================================//

    glm::mat4 transform = projection * viewMatrix;

    glm::mat3x3 normalMatrix = glm::transpose(glm::inverse(glm::mat3x3(model)));

    glad_glUseProgram(zbufferShader->m_programId);
    zbufferShader->setUniform(u_transform, transform);

    //glad_glUseProgram(isik[0].m_shader.m_programId);

    //glad_glActiveTexture(GL_TEXTURE0);
    //glad_glBindTexture(GL_TEXTURE_2D, texture.m_id);
    //isik[0].m_shader.setUniform("u_material.m_diffuse", 0);

    //glad_glActiveTexture(GL_TEXTURE1);
    //glad_glBindTexture(GL_TEXTURE_2D, specTexture.m_id);
    //isik[0].m_shader.setUniform("u_material.m_specular", 1);

    //isik[0].m_shader.setUniform("u_material.m_diffuse", 0);
    //isik[0].m_shader.setUniform("u_material.m_specular", 1);

    /*for (size_t i = 0; i < 10; i++)
    {
        glad_glUseProgram(isik[i].m_shader.m_programId);       
      
        isik[i].m_shader.setUniform(u_objectColor, objeRengi);
        isik[i].m_shader.setUniform(u_transform, transform);
        isik[i].m_shader.setUniform(u_normalMatrix, normalMatrix);
        isik[i].m_shader.setUniform(u_cameraPos, m_camera.m_position);
        isik[i].m_shader.setUniform(u_model, model);
        isik[i].update(viewMatrix, projection);
    }*/
    

    
    //========================================================//       
        
    model = getWorldMatrix(meshList[1].m_pos, meshList[1].m_rot, meshList[1].m_scale);
    
    transform = projection * viewMatrix * model;

    glad_glUseProgram(mazgalShader->m_programId);
    mazgalShader->setUniform(u_transform, transform);
    //------------------------------------------//    
}

#pragma endregion

//====================================================================================//
//====================================================================================//
//====================================================================================//

void init()
{
    //objShader = new Shader("obj_vertexShader.glsl", "obj_fragShader.glsl");  
    mazgalShader = new Shader("standart_vertex.glsl", "standart_frag.glsl");
    zbufferShader = new Shader(shaderPath::standart_vertex, shaderPath::zbuffer_frag);

    Mesh mesh1, mazgal;

    //TODO gunes isigi olacak zimbirti (directional light) icin golge falan lazim onu sonra yap 29.11.2026
    /*for (size_t i = 0; i < 10; i++)
    {
        isik[i].init(LightType::Point);
    }

    isik[0].getPosition() = { -4.5, 1.5, 6.0 };
    isik[1].getPosition() = { -4.5, 1.5, 3.0 };
    isik[2].getPosition() = { -4.5, 1.5, 0.0 };
    isik[3].getPosition() = { -4.5, 1.5, -3.0 };
    isik[4].getPosition() = { -4.5, 1.5, -6.0 };

    isik[5].getPosition() = { 4.5, 1.5, 6.0 };
    isik[6].getPosition() = { 4.5, 1.5, 3.0 };
    isik[7].getPosition() = { 4.5, 1.5, 0.0 };
    isik[8].getPosition() = { 4.5, 1.5, -3.0 };
    isik[9].getPosition() = { 4.5, 1.5, -6.0 };*/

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

    mazgal.m_vertices = mazgalVeri;

    meshList.push_back(mesh1);
    meshList.push_back(mazgal);

    //mazgal
    meshList[1].init();


    meshList[0].m_vertices = loadObj(std::string(objPath::sahneV0_1));
    meshList[0].init();

    //texture.generate();
    //texture.loadTexture("container2.png");

    //specTexture.generate();
    //specTexture.loadTexture("container2_specular.png");

    m_camera.m_pitch = 0.36f;
    m_camera.m_yav = 0.12f;
    m_camera.m_position = { -0.55f, 1.71f, -4.0f };
}

int main()
{   

#ifdef _DEBUG
    spdlog::set_level(spdlog::level::debug);
#endif // _DEBUG


    if (!window.init())
    {
        return -1;
    }
    
    init();
        
    projection = glm::perspective(FOV, static_cast<float>(window.width) / static_cast<float>(window.height), znear, zfar);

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

        SDL_GL_SwapWindow(window.m_window);
    }          
}