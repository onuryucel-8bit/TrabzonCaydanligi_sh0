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

#include "buffer/VertexBufferObject.h"
#include "buffer/VertexArrayObject.h"

#include "Camera.h"
#include "Vertex.h"

#include "Mesh.h"
#include "Texture/Texture.h"

#include "Uniforms.h"

Window window;
glm::vec3 alfa = glm::vec3(0);
glm::vec3 olcek = glm::vec3(0.5f);
glm::vec3 pozisyon = glm::vec3(0, 0, 2.0f);

glm::mat4 projection;
//RADYAN BU KALKIP RADYANDAN RADYANA DONUSUM YAPMA!!
float FOV = glm::radians(45.0f);
float znear = 0.05f;
float zfar = 10000.0f;

Camera m_camera;

//sinif yapisi olusturma usengecliginden isaretci yaptim 
//glad cagrilmadan kurucuyu cagirmak hata veriyor
Shader* shader;
bool f_running = true;

float FPS = 0;
float dt = 0;
float cameraSpeed = 40.0f;
//====================================================================================//

Mesh mesh;
Texture texture;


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
glm::vec3 light = glm::vec3(0, 1, 0);
glm::vec3 isikRengi = glm::vec3(0, 1, 0);
float ambient = 0.5f;

//====================================================================================//
//====================================================================================//
//====================================================================================//

std::vector<Vertex> modelNoktalari;

ImGui::FileBrowser fileDialog;

std::vector<std::string> modeller = 
{ 
    "apple.obj",
    "bottle_02.obj",    
};

int currentItemIndex = 0;



std::vector<Vertex> loadObj(std::string model, bool fromFile = false)
{
    if (!fromFile)
    {
        model = cmake_PROJECT_MODELLER + model;
    }

    spdlog::info("Model yukleniyor = {}", model);

    tinyobj::attrib_t attrib;

    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> materials;

    std::string err;

    bool ret = tinyobj::LoadObj(&attrib, &shapes, &materials, &err, model.c_str(), cmake_PROJECT_MODELLER);

    if (!err.empty())
    {
        spdlog::debug("Model yuklenirken hata olustu {}", err);
        //return std::vector<Mesh>();
    }

    if (ret == true)
    {
        spdlog::debug("{} ret => true", __FUNCTION__);
    }

    std::vector<Vertex> vertexList;
    
    //dosya icindeki butun parcalari gez
    for (const auto& shape : shapes)
    {
        //Mesh mesh;
        //mesh.vertices.reserve(shape.mesh.indices.size());
        vertexList.reserve(shape.mesh.indices.size());

        //indeks ile yuklenen nokta dizisinden pozisyon ve kaplama koordinatlarini al
        for (const tinyobj::index_t& idx : shape.mesh.indices)
        {
            Vertex vertex;
            
            //pozisyonu al
            vertex.pos =
            {
                attrib.vertices[3 * idx.vertex_index + 0],
                attrib.vertices[3 * idx.vertex_index + 1],
                attrib.vertices[3 * idx.vertex_index + 2]               
            };

            //dik vektor varmi?
            if (idx.normal_index >= 0)
            {
                vertex.normal =
                {
                    attrib.normals[3 * idx.normal_index + 0],
                    attrib.normals[3 * idx.normal_index + 1],
                    attrib.normals[3 * idx.normal_index + 2]
                };
            }

            //kaplama varmi?
            if (idx.texcoord_index >= 0)
            {                
                vertex.uv =
                {
                    attrib.texcoords[2 * idx.texcoord_index + 0],
                    attrib.texcoords[2 * idx.texcoord_index + 1],
                };
            }

            //noktalari yukle
            vertexList.push_back(vertex);
        }

        //parcayi yukle
        //retMeshList.push_back(mesh);
    }

    //gonder
    //return retMeshList;

    return vertexList;
}

//====================================================================================//
//====================================================================================//
//====================================================================================//

#pragma region INIT

void initBuffer()
{
    mesh.vao.genBuffer();
    mesh.vbo.genBuffer();

    mesh.vao.bind();
    //boyut, adres
    mesh.vbo.loadData(sizeof(Vertex) * mesh.m_vertices.size(), mesh.m_vertices.data());

    //loc, veri miktari, dizinin uzunlugu
    
    //pozisyon
    mesh.vao.loadAttrib(0, 3, sizeof(Vertex), offsetof(Vertex, pos));
    //dik vektorler
    mesh.vao.loadAttrib(1, 3, sizeof(Vertex), offsetof(Vertex, normal));

    mesh.vbo.unbind();
    mesh.vao.unbind();
}

#pragma endregion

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
    //===================================================//
    //===================================================//
    //===================================================//
    ImGui::Begin("Kamera");

    ImGui::Text("Kamera.x %f \nKamera.y %f \nKamera.z %f", m_camera.m_position.x, m_camera.m_position.y, m_camera.m_position.z);
    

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

    ImGui::SliderFloat("isik.x", &light.x, -1.0f, 1.0f);
    ImGui::SliderFloat("isik.y", &light.y, -1.0f, 1.0f);
    ImGui::SliderFloat("isik.z", &light.z, -1.0f, 1.0f);

    ImGui::SliderFloat("isikRengi.x", &isikRengi.x, 0.0f, 1.0f);
    ImGui::SliderFloat("isikRengi.y", &isikRengi.y, 0.0f, 1.0f);
    ImGui::SliderFloat("isikRengi.z", &isikRengi.z, 0.0f, 1.0f);

    ImGui::SliderFloat("u_ambient", &ambient, 0.0f, 1.0f);

    ImGui::End();
    //===================================================//
    //===================================================//
    //===================================================//
    ImGui::Begin("Ucak Motoru");

    ImGui::Text("FPS %f", FPS);
    ImGui::Text("modelNoktalari.size() %d", modelNoktalari.size());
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
        mesh.updateVBO(vertices);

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
                mesh.updateVBO(vertices);                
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
        pozisyon = glm::vec3(0);
    }

    ImGui::SliderFloat("pozisyon.x", &pozisyon.x, -10, 10);
    ImGui::SliderFloat("pozisyon.y", &pozisyon.y, -10, 10);
    ImGui::SliderFloat("pozisyon.z", &pozisyon.z, -10, 10);

    if (ImGui::Button("R##1"))
    {
        olcek = glm::vec3(1);
    }

    ImGui::SliderFloat("olcek.x", &olcek.x, -10, 10);
    ImGui::SliderFloat("olcek.y", &olcek.y, -10, 10);
    ImGui::SliderFloat("olcek.z", &olcek.z, -10, 10);

    if (ImGui::Button("R##2"))
    {
        alfa = glm::vec3(0);
    }

    ImGui::SliderFloat("alfa.x", &alfa.x, -360.0f, 360.0f);
    ImGui::SliderFloat("alfa.y", &alfa.y, -360.0f, 360.0f);
    ImGui::SliderFloat("alfa.z", &alfa.z, -360.0f, 360.0f);
 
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
    glad_glClearColor(0.3f ,0.3f ,0.3f, 1.0f);
    glad_glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    //program
    glad_glUseProgram(shader->m_programId);


    glad_glActiveTexture(GL_TEXTURE0);
    glad_glBindTexture(GL_TEXTURE_2D, texture.m_id);

    shader->setUniform(u_texture, 0);

    
    glad_glBindVertexArray(mesh.vao.m_id);

    glad_glDrawArrays(GL_TRIANGLES, 0, mesh.m_vertices.size());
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

void update(float dt)
{    
    //------------------------------------------//
    //T * Rz * Ry * Rx * S

    //tasima
    glm::mat4x4 model = glm::translate(glm::mat4x4(1.0f), pozisyon);

    //dondurme
    model = glm::rotate(model, glm::radians(alfa.z), glm::vec3(0, 0, 1));
    model = glm::rotate(model, glm::radians(alfa.y), glm::vec3(0, 1, 0));
    model = glm::rotate(model, glm::radians(alfa.x), glm::vec3(1, 0, 0));

    //olcekleme
    model = glm::scale(model, olcek);

    glm::mat3x3 normalMatrix = glm::transpose(glm::inverse(glm::mat3x3(model)));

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

    //=============================================//
    projection = glm::perspective(FOV, static_cast<float>(window.width) / static_cast<float>(window.height), znear, zfar);


    //=============================================//
    //glm::mat4 MVP = projeksiyon * view * model;
    glm::mat4 MVP = projection * viewMatrix * model;

    shader->setUniform(u_transform, MVP);
    shader->setUniform(u_light, light);
    shader->setUniform(u_isikRengi, isikRengi);
    shader->setUniform(u_normalMatrix, normalMatrix);
    shader->setUniform(u_ambient, ambient);
    //------------------------------------------//
}

#pragma endregion

//====================================================================================//
//====================================================================================//
//====================================================================================//

int main()
{   

#ifdef _DEBUG
    spdlog::set_level(spdlog::level::debug);
#endif // _DEBUG


    if (!window.init())
    {
        return -1;
    }

    shader = new Shader("isik_vertexShader.glsl", "isik_fragShader.glsl");
    shader->addAllUniform();
    

    mesh.m_vertices = loadObj("apple.obj");   
        
    mesh.init();

    projection = glm::perspective(FOV, static_cast<float>(window.width) / static_cast<float>(window.height), znear, zfar);

#ifdef _DEBUG
    //https://stackoverflow.com/questions/440144/in-opengl-is-there-a-way-to-get-a-list-of-all-uniforms-attribs-used-by-a-shade
    GLint count;
    glad_glGetProgramiv(shader->m_programId, GL_ACTIVE_ATTRIBUTES, &count);    
    spdlog::debug("Active Attributes: {}", count);

    GLint size; // size of the variable
    GLenum type; // type of the variable (float, vec3 or mat4, etc)

    const GLsizei bufSize = 16; // maximum name length
    GLchar name[bufSize]; // variable name in GLSL
    GLsizei length; // name length

    for (int i = 0; i < count; i++)
    {
        glad_glGetActiveAttrib(shader->m_programId, (GLuint)i, bufSize, &length, &size, &type, name);

        spdlog::debug("Attribute {} Type: {} Name: {}", i, shader->glTypeToString(type), name);
    }

    GLint enabled = 0;
    GLint attribtype = 0;
    GLint stride = 0;

    glad_glBindVertexArray(mesh.vao.m_id);
    
    for (size_t i = 0; i < count; i++)
    {
        glad_glGetVertexAttribiv(i, GL_VERTEX_ATTRIB_ARRAY_ENABLED, &enabled);
        glad_glGetVertexAttribiv(i, GL_VERTEX_ATTRIB_ARRAY_SIZE, &size);
        glad_glGetVertexAttribiv(i, GL_VERTEX_ATTRIB_ARRAY_TYPE, &attribtype);
        glad_glGetVertexAttribiv(i, GL_VERTEX_ATTRIB_ARRAY_STRIDE, &stride);

        spdlog::debug(
            "Attribute {} | Enabled: {} Size: {} Type: {} Stride: {}",
            i, enabled, size, shader->glTypeToString(static_cast<GLenum>(attribtype)), stride
        );
    }

    glad_glGetProgramiv(shader->m_programId, GL_ACTIVE_UNIFORMS, &count);
    spdlog::debug("Active Uniforms: {}", count);

    for (int i = 0; i < count; i++)
    {
        glad_glGetActiveUniform(shader->m_programId, (GLuint)i, bufSize, &length, &size, &type, name);

        spdlog::debug("Uniform {} Type: {} Name: {}", i, shader->glTypeToString(type), name);
    }    
    
    
#endif // _DEBUG



    texture.generate();
    texture.loadTexture("wall.jpg");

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