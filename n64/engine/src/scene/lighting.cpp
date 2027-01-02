/**
* @copyright 2025 - Max Bebök
* @license MIT
*/
#include "scene/lighting.h"

#include <t3d/t3d.h>

void P64::Lighting::apply() const
{
  constexpr int MAX_T3D_LIGHTS = 7;
  int lightIdx = 0;
  uint32_t ambientR = 0;
  uint32_t ambientG = 0;
  uint32_t ambientB = 0;
  uint32_t ambientA = 0;
  for(uint32_t i=0; i<lightCount; ++i)
  {
    const auto &l = lights[i];
    if (l.strength < 0)
    {
      ambientR += l.color.r;
      ambientG += l.color.g;
      ambientB += l.color.b;
      ambientA += l.color.a;
    } else if(lightIdx < MAX_T3D_LIGHTS) {
      if(l.strength == 0)
      {
        t3d_light_set_directional(lightIdx, l.color, l.dirOrPos);
        ++lightIdx;
      } else {
        t3d_light_set_point(lightIdx,
          l.color,
          l.dirOrPos,
          l.strength
          // @TODO: ignore normals setting
        );
        ++lightIdx;
      }
    }
  }

  color_t ambient{
    (uint8_t)(ambientR > 255 ? 255 : ambientR),
    (uint8_t)(ambientG > 255 ? 255 : ambientG),
    (uint8_t)(ambientB > 255 ? 255 : ambientB),
    (uint8_t)(ambientA > 255 ? 255 : ambientA),
  };
  t3d_light_set_ambient(ambient);
  t3d_light_set_count(lightIdx);
}
