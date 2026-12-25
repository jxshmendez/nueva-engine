#include "Mesh.hpp"
#include "Engine.hpp"
#include "eng.hpp"
#include "graphics/GraphicsAPI.hpp"
#include "graphics/ShaderProgram.hpp"
#include <algorithm>
#include <cstdint>
#include <memory>
#include <vector>

namespace eng {

Mesh::Mesh(const VertexLayout& layout, const std::vector<float>& vertices,
           const std::vector<uint32_t>& indices) {

  m_vertexLayout = layout;

  auto& graphicsAPI = Engine::GetInstance().GetGraphicsAPI();

  m_VBO = graphicsAPI.CreateVertexBuffer(vertices);
  m_EBO = graphicsAPI.CreateIndexBuffer(indices);

  glGenVertexArrays(1, &m_VAO);
  glBindVertexArray(m_VAO);

  glBindBuffer(GL_ARRAY_BUFFER, m_VBO);

  for (auto& element : m_vertexLayout.elements) {
    glVertexAttribPointer(element.index, element.size, element.type, GL_FALSE,
                          m_vertexLayout.stride,
                          (void*)(uintptr_t)element.offset);
    glEnableVertexAttribArray(element.index);
  }

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);

  glBindVertexArray(0);
  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

  m_vertexCount = (vertices.size() * sizeof(float) / m_vertexLayout.stride);
  m_indexCount = indices.size();
}

Mesh::Mesh(const VertexLayout& layout, const std::vector<float>& vertices) {

  m_vertexLayout = layout;

  auto& graphicsAPI = Engine::GetInstance().GetGraphicsAPI();

  m_VBO = graphicsAPI.CreateVertexBuffer(vertices);

  glGenVertexArrays(1, &m_VAO);
  glBindVertexArray(m_VAO);

  glBindBuffer(GL_ARRAY_BUFFER, m_VBO);

  for (auto& element : m_vertexLayout.elements) {
    glVertexAttribPointer(element.index, element.size, element.type, GL_FALSE,
                          m_vertexLayout.stride,
                          (void*)(uintptr_t)element.offset);
    glEnableVertexAttribArray(element.index);
  }

  glBindVertexArray(0);
  glBindBuffer(GL_ARRAY_BUFFER, 0);

  m_vertexCount = (vertices.size() * sizeof(float) / m_vertexLayout.stride);
}

void Mesh::Bind() { glBindVertexArray(m_VAO); }

void Mesh::Draw() {

  if (m_indexCount > 0) {
    glDrawElements(GL_TRIANGLES, m_indexCount, GL_UNSIGNED_INT, 0);
  } else {
    glDrawArrays(GL_TRIANGLES, 0, m_vertexCount);
  }
}

std::shared_ptr<Mesh> Mesh::CreateBox(const glm::vec3& extents) {

  const glm::vec3 half = extents * 0.5f;
  std::vector<float> vertices = {

      // Front face
      half.x, half.y, half.z, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f,
      -half.x, half.y, half.z, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
      -half.x, -half.y, half.z, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
      half.x, -half.y, half.z, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,

      // Top face
      half.x, half.y, -half.z, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f,
      -half.x, half.y, -half.z, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
      -half.x, half.y, half.z, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
      half.x, half.y, half.z, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,

      // Right face
      half.x, half.y, -half.z, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f,
      half.x, half.y, half.z, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f,
      half.x, -half.y, half.z, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
      half.x, -half.y, -half.z, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f,

      // Left face
      -half.x, half.y, half.z, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, -1.0f, 0.0f, 0.0f,
      -half.x, half.y, -half.z, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f, 0.0f,
      -half.x, -half.y, -half.z, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f,
      0.0f, -half.x, -half.y, half.z, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, -1.0f, 0.0f,
      0.0f,

      // Bottom face
      half.x, -half.y, half.z, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, -1.0f, 0.0f,
      -half.x, -half.y, half.z, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, -1.0f, 0.0f,
      -half.x, -half.y, -half.z, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, -1.0f,
      0.0f, half.x, -half.y, -half.z, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f,
      0.0f,

      // Back face
      -half.x, half.y, -half.z, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, -1.0f,
      half.x, half.y, -half.z, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f,
      half.x, -half.y, -half.z, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f,
      -half.x, -half.y, -half.z, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
      -1.0f};

  std::vector<unsigned int> indices = {// front face
                                       0, 1, 2, 0, 2, 3,
                                       // top face
                                       4, 5, 6, 4, 6, 7,
                                       // right face
                                       8, 9, 10, 8, 10, 11,
                                       // left face
                                       12, 13, 14, 12, 14, 15,
                                       // bottom face
                                       16, 17, 18, 16, 18, 19,
                                       // back face
                                       20, 21, 22, 20, 22, 23};

  eng::VertexLayout vertexLayout;

  // Postion
  vertexLayout.elements.push_back(
      {VertexElement::PositionIndex, 3, GL_FLOAT, 0});
  // Color
  vertexLayout.elements.push_back(
      {VertexElement::ColorIndex, 3, GL_FLOAT, sizeof(float) * 3});
  // UV
  vertexLayout.elements.push_back(
      {VertexElement::UVIndex, 2, GL_FLOAT, sizeof(float) * 6});
  // Normal
  vertexLayout.elements.push_back(
      {VertexElement::NormalIndex, 3, GL_FLOAT, sizeof(float) * 8});
  vertexLayout.stride = sizeof(float) * 11;

  auto result = std::make_shared<eng::Mesh>(vertexLayout, vertices, indices);

  return result;
}

#if 0
std::shared_ptr<Mesh> Mesh::Load(const std::string& path) {

  auto contents = Engine::GetInstance().GetFileSystem().LoadAssetFileText(path);

  if (contents.empty()) {
    return nullptr;
  }

  auto readFloats = [](const cgltf_accessor* acc, cgltf_size i, float* out,
                       int n) {
    std::fill(out, out + n, 0.0f);
    return cgltf_accessor_read_float(acc, i, out, n) != 0;
  };

  auto readIndex = [](const cgltf_accessor* acc, cgltf_size i) {
    cgltf_uint out = 0;
    cgltf_bool ok = cgltf_accessor_read_uint(acc, i, &out, 1);
    return ok ? static_cast<uint32_t>(out) : 0u;
  };

  cgltf_options options = {};
  cgltf_data* data = nullptr;

  cgltf_result res =
      cgltf_parse(&options, contents.data(), contents.size(), &data);
  if (res != cgltf_result_success) {
    return nullptr;
  }

  auto fullPath =
      Engine::GetInstance().GetFileSystem().GetAssetsFolder() / path;

  res = cgltf_load_buffers(&options, data, fullPath.string().c_str());
  if (res != cgltf_result_success) {
    cgltf_free(data);
    return nullptr;
  }

  std::shared_ptr<Mesh> result = nullptr;

  for (cgltf_size mi = 0; mi < data->meshes_count; ++mi) {

    auto mesh = data->meshes[mi];

    for (cgltf_size pi = 0; pi < mesh.primitives_count; ++pi) {

      auto& primitives = mesh.primitives[pi];
      if (primitives.type != cgltf_primitive_type_triangles) {
        continue;
      }

      VertexLayout vertexLayout;
      cgltf_accessor* accessors[4] = {nullptr, nullptr, nullptr};

      for (cgltf_size ai = 0; ai < primitives.attributes_count; ++ai) {

        auto& attr = primitives.attributes[ai];
        auto acc = attr.data;
        if (!acc) {

          continue;
        }

        VertexElement element;
        element.type = GL_FLOAT;

        switch (attr.type) {

        case cgltf_attribute_type_position: {

          accessors[VertexElement::PositionIndex] = acc;
          element.index = VertexElement::PositionIndex;
          element.size = 3;

        } break;
        case cgltf_attribute_type_color: {

          if (attr.index != 0) {
            continue;
          }
          accessors[VertexElement::ColorIndex] = acc;
          element.index = VertexElement::ColorIndex;
          element.size = 3;

        } break;
        case cgltf_attribute_type_texcoord: {

          if (attr.index != 0) {
            continue;
          }
          accessors[VertexElement::UVIndex] = acc;
          element.index = VertexElement::UVIndex;
          element.size = 2;

        } break;
        case cgltf_attribute_type_normal: {

          accessors[VertexElement::NormalIndex] = acc;
          element.index = VertexElement::NormalIndex;
          element.size = 3;

        } break;
        default:
          continue;
        }

        if (element.size > 0) {

          element.offset = vertexLayout.stride;
          vertexLayout.stride += element.size * sizeof(float);
          vertexLayout.elements.push_back(element);
        }
      }

      if (!accessors[VertexElement::PositionIndex]) {
        continue;
      }

      auto vertexCount = accessors[VertexElement::PositionIndex]->count;

      std::vector<float> vertices;
      vertices.resize(vertexLayout.stride / sizeof(float) * vertexCount);

      for (cgltf_size vi = 0; vi < vertexCount; ++vi) {

        for (auto& el : vertexLayout.elements) {

          if (!accessors[el.index]) {
            continue;
          }

          auto index = (vi * vertexLayout.stride + el.offset) / sizeof(float);
          float* outData = &vertices[index];
          readFloats(accessors[el.index], vi, outData, el.size);
        }
      }

      if (primitives.indices) {

        auto indexCount = primitives.indices->count;
        std::vector<uint32_t> indices(indexCount);

        for (cgltf_size i = 0; i < indexCount; ++i) {

          indices[i] = readIndex(primitives.indices, i);
        }
        result = std::make_shared<Mesh>(vertexLayout, vertices, indices);
      } else {
        result = std::make_shared<Mesh>(vertexLayout, vertices);
      }

      if (result) {
        break;
      }
    }

    if (result) {
      break;
    }
  }

  cgltf_free(data);

  return result;
}
#endif
} // namespace eng
