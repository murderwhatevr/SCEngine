#pragma once

#include <iostream>
#include <vector>

#include <GL/glew.h>

#include "SillyMath.h"

namespace sc
{
    class Mesh
    {
    public:
        struct Vertex
        {
            scm::Vec3 position;
            scm::Vec3 normal;
            scm::Vec2 texCoord;
        };

    protected:
        GLuint VAO, VBO, EBO;

        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;

    public:
        Mesh() : VAO(0), VBO(0), EBO(0) {}

        Mesh(const std::vector<Vertex>& verts, const std::vector<unsigned int>& inds)
            : vertices(verts), indices(inds), VAO(0), VBO(0), EBO(0)
        {
            SetupMesh();
        }

        virtual ~Mesh()
        {
            if (EBO) glDeleteBuffers(1, &EBO);
            if (VBO) glDeleteBuffers(1, &VBO);
            if (VAO) glDeleteVertexArrays(1, &VAO);
        }

        void SetupMesh()
        {
            glGenVertexArrays(1, &VAO);
            glGenBuffers(1, &VBO);
            glGenBuffers(1, &EBO);

            glBindVertexArray(VAO);

            glBindBuffer(GL_ARRAY_BUFFER, VBO);
            glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
            glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

            // Position
            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
            glEnableVertexAttribArray(0);

            // Normal
            glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
            glEnableVertexAttribArray(1);

            // TexCoord
            glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoord));
            glEnableVertexAttribArray(2);

            glBindVertexArray(0);
        }

        void Draw()
        {
            glBindVertexArray(VAO);
            glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices.size()), GL_UNSIGNED_INT, 0);
            glBindVertexArray(0);
        }
    };

    class Geometry : public Mesh
    {
    public:
        // Create a unit cube centered at origin, size = 1
        static Geometry CreateCube(float size = 1.0f)
        {
            Geometry geom;

            float h = size * 0.5f;

            geom.vertices = {
                // Front face
                {{-h, -h,  h}, {0, 0, 1}, {0, 0}},
                {{ h, -h,  h}, {0, 0, 1}, {1, 0}},
                {{ h,  h,  h}, {0, 0, 1}, {1, 1}},
                {{-h,  h,  h}, {0, 0, 1}, {0, 1}},

                // Back face
                {{ h, -h, -h}, {0, 0, -1}, {0, 0}},
                {{-h, -h, -h}, {0, 0, -1}, {1, 0}},
                {{-h,  h, -h}, {0, 0, -1}, {1, 1}},
                {{ h,  h, -h}, {0, 0, -1}, {0, 1}},

                // Left face
                {{-h, -h, -h}, {-1, 0, 0}, {0, 0}},
                {{-h, -h,  h}, {-1, 0, 0}, {1, 0}},
                {{-h,  h,  h}, {-1, 0, 0}, {1, 1}},
                {{-h,  h, -h}, {-1, 0, 0}, {0, 1}},

                // Right face
                {{ h, -h,  h}, {1, 0, 0}, {0, 0}},
                {{ h, -h, -h}, {1, 0, 0}, {1, 0}},
                {{ h,  h, -h}, {1, 0, 0}, {1, 1}},
                {{ h,  h,  h}, {1, 0, 0}, {0, 1}},

                // Top face
                {{-h,  h,  h}, {0, 1, 0}, {0, 0}},
                {{ h,  h,  h}, {0, 1, 0}, {1, 0}},
                {{ h,  h, -h}, {0, 1, 0}, {1, 1}},
                {{-h,  h, -h}, {0, 1, 0}, {0, 1}},

                // Bottom face
                {{-h, -h, -h}, {0, -1, 0}, {0, 0}},
                {{ h, -h, -h}, {0, -1, 0}, {1, 0}},
                {{ h, -h,  h}, {0, -1, 0}, {1, 1}},
                {{-h, -h,  h}, {0, -1, 0}, {0, 1}}
            };

            geom.indices = {
                0, 1, 2, 2, 3, 0,       // Front
                4, 5, 6, 6, 7, 4,       // Back
                8, 9,10,10,11, 8,       // Left
               12,13,14,14,15,12,       // Right
               16,17,18,18,19,16,       // Top
               20,21,22,22,23,20        // Bottom
            };

            geom.SetupMesh();

            return geom;
        }

        // Create a UV sphere centered at origin
        static Geometry CreateSphere(float radius = 1.0f, unsigned int sectors = 36, unsigned int stacks = 18)
        {
            Geometry geom;
            std::vector<Vertex>& verts = geom.vertices;
            std::vector<unsigned int>& inds = geom.indices;

            for (unsigned int i = 0; i <= stacks; ++i)
            {
                float stackAngle = PI / 2 - i * (PI / stacks); // from pi/2 to -pi/2
                float xy = radius * cosf(stackAngle);
                float z = radius * sinf(stackAngle);

                for (unsigned int j = 0; j <= sectors; ++j)
                {
                    float sectorAngle = j * (2 * PI / sectors); // 0 to 2pi

                    float x = xy * cosf(sectorAngle);
                    float y = xy * sinf(sectorAngle);

                    scm::Vec3 position(x, y, z);
                    scm::Vec3 normal = Normalize(position);  // normal is position normalized
                    scm::Vec2 texCoord((float)j / sectors, (float)i / stacks);

                    verts.push_back({ position, normal, texCoord });
                }
            }

            for (unsigned int i = 0; i < stacks; ++i)
            {
                unsigned int k1 = i * (sectors + 1);
                unsigned int k2 = k1 + sectors + 1;

                for (unsigned int j = 0; j < sectors; ++j, ++k1, ++k2)
                {
                    if (i != 0)
                    {
                        inds.push_back(k1);
                        inds.push_back(k2);
                        inds.push_back(k1 + 1);
                    }

                    if (i != (stacks - 1))
                    {
                        inds.push_back(k1 + 1);
                        inds.push_back(k2);
                        inds.push_back(k2 + 1);
                    }
                }
            }

            geom.SetupMesh();

            return geom;
        }
    };
}
