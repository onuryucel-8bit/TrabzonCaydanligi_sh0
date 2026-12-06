#include "ObjLoader.h"

std::vector<Vertex> loadObj(std::string model, bool fromFile)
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

    
#ifdef DEBUG_OBJ_LOAD
    spdlog::debug("model yukleniyor indeks ={} ", s_OBJ_index);
    s_OBJ_index++;
#endif // DEBUG_OBJ_LOAD

    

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