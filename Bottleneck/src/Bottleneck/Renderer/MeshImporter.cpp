#include "pch.h"

#include "MeshImporter.h"

namespace Bottleneck {
    static glm::mat4 toMat4(const aiMatrix4x4& from) {
        glm::mat4 to;
        to[0][0] = static_cast<float>(from.a1);
        to[0][1] = static_cast<float>(from.b1);
        to[0][2] = static_cast<float>(from.c1);
        to[0][3] = static_cast<float>(from.d1);
        to[1][0] = static_cast<float>(from.a2);
        to[1][1] = static_cast<float>(from.b2);
        to[1][2] = static_cast<float>(from.c2);
        to[1][3] = static_cast<float>(from.d2);
        to[2][0] = static_cast<float>(from.a3);
        to[2][1] = static_cast<float>(from.b3);
        to[2][2] = static_cast<float>(from.c3);
        to[2][3] = static_cast<float>(from.d3);
        to[3][0] = static_cast<float>(from.a4);
        to[3][1] = static_cast<float>(from.b4);
        to[3][2] = static_cast<float>(from.c4);
        to[3][3] = static_cast<float>(from.d4);
        return to;
    }

    static void processMesh(const aiMesh* mesh, const Ref<Mesh>& outMesh) {
        std::vector<MeshVertex> vertices;
        std::vector<uint32_t> indices;

        // process vertices
        vertices.resize(mesh->mNumVertices);
        for (unsigned int i = 0; i < mesh->mNumVertices; i++) {
            auto& [Position, TexCoord, Normal] = vertices[i];
            // process vertex positions, normals and texture coordinates
            Position.x = mesh->mVertices[i].x;
            Position.y = mesh->mVertices[i].y;
            Position.z = mesh->mVertices[i].z;

            Normal.x = mesh->mNormals[i].x;
            Normal.y = mesh->mNormals[i].y;
            Normal.z = mesh->mNormals[i].z;

            if (mesh->mTextureCoords[0]) {
                TexCoord.x = mesh->mTextureCoords[0][i].x;
                TexCoord.y = mesh->mTextureCoords[0][i].y;
            } else {
                TexCoord = glm::vec2(0.0f, 0.0f);
            }
        }

        // process indices
        const unsigned int faceIndicesCount = mesh->mFaces[0].mNumIndices;
        indices.resize(mesh->mNumFaces * faceIndicesCount);
        for (unsigned int i = 0; i < mesh->mNumFaces; i++) {
            const aiFace& face = mesh->mFaces[i];
            for (unsigned int j = 0; j < face.mNumIndices; j++) {
                indices[i * faceIndicesCount + j] = face.mIndices[j];
            }
        }

        const auto vertexArray = VertexArray::Create();
        const auto vertexBuffer = VertexBuffer::Create(reinterpret_cast<float*>(vertices.data()),
                                                       vertices.size() * sizeof(MeshVertex));
        vertexBuffer->setLayout(MeshVertex::s_layout);
        const auto indexBuffer = IndexBuffer::Create(indices.data(), indices.size());

        vertexArray->addVertexBuffer(vertexBuffer);
        vertexArray->setIndexBuffer(indexBuffer);

        outMesh->addVertexArray(vertexArray, mesh->mMaterialIndex);
    }

    Ref<Mesh> MeshImporter::Import(const std::filesystem::path& path) {
        const unsigned int flags = aiProcess_Triangulate | aiProcess_JoinIdenticalVertices | aiProcess_OptimizeMeshes |
                                   aiProcess_OptimizeGraph;

        Assimp::Importer importer;
        const aiScene* scene = importer.ReadFile(path.string().c_str(), flags);

        if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
            BN_CORE_ERROR("Mesh import failed: {0}", importer.GetErrorString());
            assert(false);
            return nullptr;
        }

        auto mesh = CreateRef<Mesh>(path);

        for (int i = 0; i < scene->mNumMeshes; i += 1) {
            processMesh(scene->mMeshes[i], mesh);
            mesh->m_materialNames.emplace_back(scene->mMaterials[mesh->getMaterialIndices()[i]]->GetName().C_Str());
        }

        return mesh;
    }
}
