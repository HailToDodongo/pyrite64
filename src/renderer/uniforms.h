/**
* @copyright 2025 - Max Bebök
* @license MIT
*/
#pragma once
#include "glm/mat4x4.hpp"

namespace Renderer
{
  struct UniformGlobal
  {
    glm::mat4 projMat{};
    glm::mat4 cameraMat{};
    glm::vec2 screenSize{};
    glm::vec2 spriteSize{};
    // fixed-point world units per meter
    float renderScale{100.0f};
    float _padding[3]{};
  };

  struct UniformN64Material
  {
    constexpr static uint32_t FLAG_SET_BLEND_COL = 1 << 24;
    constexpr static uint32_t FLAG_SET_ENV_COL   = 1 << 25;
    constexpr static uint32_t FLAG_SET_PRIM_COL  = 1 << 26;

    //Tile settings: xy = TEX0, zw = TEX1
    glm::vec4 mask; // clamped if < 0, mask = abs(mask)
    glm::vec4 shift;
    glm::vec4 low;
    glm::vec4 high; // if negative, mirrored, high = abs(high)

    // color-combiner
    glm::i32vec4 cc0Color;
    glm::i32vec4 cc0Alpha;
    glm::i32vec4 cc1Color;
    glm::i32vec4 cc1Alpha;

    // "vec4 modes" in shader:
    uint32_t vertexFX;
    uint32_t otherModeL;
    uint32_t otherModeH;
    uint32_t flags;

    glm::vec4 fogColor;
    std::array<glm::vec4, 6> lightColor;
    std::array<glm::vec4, 6> lightDir;
    glm::vec4 colPrim;
    glm::vec4 colEnv;
    glm::vec4 ambientColor;
    glm::vec4 ck_center;
    glm::vec4 ck_scale;
    glm::vec4 primLodDepth;
    glm::vec4 k_0123;
    glm::vec2 k_45;
    glm::vec2 vertexFxArgs;

    glm::u32vec2 blender;
    float alphaClip;
    float depthOffset; // clip-space, emulates 't3d_state_set_depth_offset'

    glm::vec2 fogRange;
  };

  struct UniformsObject
  {
    glm::mat4 modelMat{1.0f};
    UniformN64Material mat{};
    uint32_t objectID{};
  };

  struct UniformsOverrides
  {
    glm::vec4 colPrim{};
    glm::vec4 colEnv{};
    bool setPrim{false};
    bool setEnv{false};
  };

}
