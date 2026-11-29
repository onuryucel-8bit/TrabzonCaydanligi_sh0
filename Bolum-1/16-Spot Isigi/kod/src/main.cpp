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
#include "Isik.h"

Window window;

//TODO ilerde kaldir bunu 28.11.2026
//indeksleri gidip yanlis yazarim diye makro tanimladim [1] => isik [0] => cisim
#define m_isik meshList[1]

glm::mat4 projection;
//RADYAN BU KALKIP RADYANDAN RADYANA DONUSUM YAPMA!!
float FOV = glm::radians(45.0f);
float znear = 0.05f;
float zfar = 10000.0f;

Camera m_camera;

//TODO sinif yapisi olustur
//sinif yapisi olusturma usengecliginden isaretci yaptim 
//glad cagrilmadan kurucuyu cagirmak hata veriyor
Shader* isikShader;
Shader* objShader;
Shader* mazgalShader;

bool f_running = true;

float FPS = 0;
float dt = 0;
float cameraSpeed = 40.0f;
//====================================================================================//

std::vector<Mesh> meshList;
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

Isik isik;
glm::vec3 spotIsikYonu = glm::vec3(0, 0, 0);

glm::vec3 objeRengi = glm::vec3(0, 0, 1);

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

    ImGui::DragFloat("isik.X", &m_isik.m_pos.x, 0.1f);
    ImGui::DragFloat("isik.Y", &m_isik.m_pos.y, 0.1f);
    ImGui::DragFloat("isik.Z", &m_isik.m_pos.z, 0.1f);

    isik.m_pos = m_isik.m_pos;

    ImGui::SliderFloat("isikRengi.r", &isik.m_renk.x, 0.0f, 1.0f);
    ImGui::SliderFloat("isikRengi.g", &isik.m_renk.y, 0.0f, 1.0f);
    ImGui::SliderFloat("isikRengi.b", &isik.m_renk.z, 0.0f, 1.0f);

    ImGui::SliderFloat("objeRengi.x", &objeRengi.x, 0.0f, 1.0f);
    ImGui::SliderFloat("objeRengi.y", &objeRengi.y, 0.0f, 1.0f);
    ImGui::SliderFloat("objeRengi.z", &objeRengi.z, 0.0f, 1.0f);

    ImGui::SliderFloat("u_ambient", &isik.m_ambient, 0.0f, 1.0f);
    ImGui::SliderFloat("u_specularStrength", &isik.m_specularStrength, 0.0f, 1.0f);
    ImGui::SliderFloat("u_specPow", &isik.m_specPow, 0.0f, 500.0f);

    ImGui::SliderFloat("m_constant", &isik.m_constant, 0.1f, 2.0f);
    ImGui::SliderFloat("m_linear", &isik.m_linear, 0.0f, 5.0f);
    ImGui::SliderFloat("m_quadratic", &isik.m_quadratic, 0.0f, 5.0f);

    //ImGui::SliderFloat("m_direction.x", &isik.m_direction.x, -360.0f, 360.0f);
    //ImGui::SliderFloat("m_direction.y", &isik.m_direction.y, -360.0f, 360.0f);
    ImGui::SliderFloat("isik.m_yav", &isik.m_yav, -6, 6);
    ImGui::SliderFloat("isik.m_pitch", &isik.m_pitch, -6, 6);

    ImGui::SliderFloat("m_cutOff", &isik.m_cutOff, 0.0f, 1.0f);
    ImGui::SliderFloat("m_outerCutOff", &isik.m_outerCutOff, 0.0f, 1.0f);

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

    meshList[0].draw(*isikShader);
    m_isik.draw(*objShader);

    glad_glUseProgram(mazgalShader->m_programId);

    glad_glBindVertexArray(meshList[2].vao.m_id);
    glad_glDrawArrays(GL_LINES, 0, meshList[2].m_vertices.size());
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

    glad_glUseProgram(isikShader->m_programId);
    isikShader->setUniform(u_objectColor, objeRengi);
    isikShader->setUniform(u_isik, isik);
    isikShader->setUniform(u_transform, transform);
    isikShader->setUniform(u_normalMatrix, normalMatrix);
    isikShader->setUniform(u_cameraPos, m_camera.m_position);
    isikShader->setUniform(u_model, model);    
    //========================================================//
    
    //------------------------------------------//
    //T * Rz * Ry * Rx * S
    
    //tasima
    model = glm::translate(glm::mat4x4(1.0f), m_isik.m_pos);

    //dondurme
    model = glm::rotate(model, glm::radians(m_isik.m_rot.z), glm::vec3(0, 0, 1));
    model = glm::rotate(model, glm::radians(m_isik.m_rot.y), glm::vec3(0, 1, 0));
    model = glm::rotate(model, glm::radians(m_isik.m_rot.x), glm::vec3(1, 0, 0));

    
    glm::mat4x4 spotRot_yaw = glm::rotate(model, isik.m_yav, glm::vec3(0.0f, 1.0f, 0.0f));
    glm::mat4x4 spotRot_pitch = glm::rotate(spotRot_yaw, isik.m_pitch, glm::vec3(1.0f, 0.0f, 0.0f));

    isik.m_direction = glm::normalize(glm::vec3(spotRot_pitch * glm::vec4(target, 0.0f)));

    //olcekleme
    model = glm::scale(spotRot_pitch, m_isik.m_scale);
    //------------------------------------------//

    transform = projection * viewMatrix * model;

    glad_glUseProgram(objShader->m_programId);
    objShader->setUniform(u_transform, transform);
    //------------------------------------------//
    
    model = getWorldMatrix(meshList[2].m_pos, meshList[2].m_rot, meshList[2].m_scale);
    
    transform = projection * viewMatrix * model;

    glad_glUseProgram(mazgalShader->m_programId);
    mazgalShader->setUniform(u_transform, transform);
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

    isikShader = new Shader("isik_vertexShader.glsl", "isik_fragShader.glsl");
    isikShader->addAllUniform();

    objShader = new Shader("obj_vertexShader.glsl", "obj_fragShader.glsl");
    objShader->addAllUniform();

    mazgalShader = new Shader("standart_vertex.glsl", "standart_frag.glsl");
    mazgalShader->addAllUniform();
    
    Mesh mesh1, mesh2, mazgal;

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
    meshList.push_back(mesh2);
    meshList.push_back(mazgal);

    meshList[2].init();
    
    
    meshList[0].m_vertices = loadObj("sahneV0.1.obj");
    meshList[0].init();

    m_isik.m_vertices = loadObj("kamera.obj");
    m_isik.init();
    m_isik.m_scale = { 0.1f, 0.1f, 0.1f };
    m_isik.m_pos = { 1.2f, 0.5f, -1.0f };
    objeRengi = { 0.190f, 0.190f, 0.190f };

    isik.m_pos = { 1.2f, 0.5f, -1.0f };
    isik.m_renk = { 1.0f, 1.0f, 1.0f };
    isik.m_specPow = 160.0f;
    isik.m_specularStrength = 0.0f;
    isik.m_ambient = 0.0f;
    isik.m_constant = 1.0f;
    isik.m_linear = 0.5f;
    isik.m_quadratic = 0.5f;
    isik.m_cutOff = 0.5f;
    isik.m_direction = { -10.0f, -2.7f, 5.0f };

    m_camera.m_pitch = 0.36f;
    m_camera.m_yav = 0.12f;
    m_camera.m_position = { -0.55f, 1.71f, -4.0f };
    
    spdlog::info("Apple vertices: {}", meshList[0].m_vertices.size());
    spdlog::info("Cube vertices: {}", meshList[1].m_vertices.size());

    spdlog::info("Apple VAO: {}", meshList[0].vao.m_id);
    spdlog::info("Cube VAO: {}", meshList[1].vao.m_id);

    projection = glm::perspective(FOV, static_cast<float>(window.width) / static_cast<float>(window.height), znear, zfar);
//
//#ifdef _DEBUG
//    //https://stackoverflow.com/questions/440144/in-opengl-is-there-a-way-to-get-a-list-of-all-uniforms-attribs-used-by-a-shade
//    GLint count;
//    glad_glGetProgramiv(shader->m_programId, GL_ACTIVE_ATTRIBUTES, &count);    
//    spdlog::debug("Active Attributes: {}", count);
//
//    GLint size; // size of the variable
//    GLenum type; // type of the variable (float, vec3 or mat4, etc)
//
//    const GLsizei bufSize = 16; // maximum name length
//    GLchar name[bufSize]; // variable name in GLSL
//    GLsizei length; // name length
//
//    for (int i = 0; i < count; i++)
//    {
//        glad_glGetActiveAttrib(shader->m_programId, (GLuint)i, bufSize, &length, &size, &type, name);
//
//        spdlog::debug("Attribute {} Type: {} Name: {}", i, shader->glTypeToString(type), name);
//    }
//
//    GLint enabled = 0;
//    GLint attribtype = 0;
//    GLint stride = 0;
//
//    glad_glBindVertexArray(meshList[0].vao.m_id);
//    
//    for (size_t i = 0; i < count; i++)
//    {
//        glad_glGetVertexAttribiv(i, GL_VERTEX_ATTRIB_ARRAY_ENABLED, &enabled);
//        glad_glGetVertexAttribiv(i, GL_VERTEX_ATTRIB_ARRAY_SIZE, &size);
//        glad_glGetVertexAttribiv(i, GL_VERTEX_ATTRIB_ARRAY_TYPE, &attribtype);
//        glad_glGetVertexAttribiv(i, GL_VERTEX_ATTRIB_ARRAY_STRIDE, &stride);
//
//        spdlog::debug(
//            "Attribute {} | Enabled: {} Size: {} Type: {} Stride: {}",
//            i, enabled, size, shader->glTypeToString(static_cast<GLenum>(attribtype)), stride
//        );
//    }
//
//    glad_glGetProgramiv(shader->m_programId, GL_ACTIVE_UNIFORMS, &count);
//    spdlog::debug("Active Uniforms: {}", count);
//
//    for (int i = 0; i < count; i++)
//    {
//        glad_glGetActiveUniform(shader->m_programId, (GLuint)i, bufSize, &length, &size, &type, name);
//
//        spdlog::debug("Uniform {} Type: {} Name: {}", i, shader->glTypeToString(type), name);
//    }    
//    
//    
//#endif // _DEBUG



    //texture.generate();
    //texture.loadTexture("wall.jpg");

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