#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/System/Vector2.hpp>
#include <expected>
#include <filesystem>
#include <system_error>
#include <vector>
namespace cards {
namespace fonts {

namespace {
inline std::filesystem::path project_root() {
  return std::filesystem::path(__FILE__).parent_path();
}
} // namespace

static inline std::filesystem::path font_Sony{project_root() / "fonts" / "Sony_Sketch_EF.ttf"}; //exceptional
static inline std::filesystem::path font_Samsung{project_root() / "fonts" / "SamsungOne-700.ttf"}; //text only
static inline std::filesystem::path font_Overpass{project_root() / "fonts" / "OverpassMono-Regular.ttf"}; //bit round
static inline std::filesystem::path font_NotoSans{project_root() / "fonts" / "NotoSansSymbols-Regular.ttf"}; //standard 
static inline std::filesystem::path font_DejaVuSans{project_root() / "fonts" / "DejaVuSans.ttf"}; //standard
static inline std::vector<std::filesystem::path *> fontPaths = {
  &font_Sony,
  &font_NotoSans,
  &font_DejaVuSans,
  &font_Overpass
};

bool static fontLoaded = false;
std::filesystem::path static loadedFont;

static inline std::expected<std::filesystem::path, std::error_code> getValidFont() {
  sf::Font font;

  for (auto &path : fontPaths) {
    if (!std::filesystem::exists(*path))
      continue;
    if (!font.openFromFile(*path))
      continue;

    if (!font.hasGlyph(U'♠') || !font.hasGlyph(U'♥') || !font.hasGlyph(U'♦') ||
        !font.hasGlyph(U'♣'))
      continue;

    fontLoaded = true;
    return *path;
  }
  if (!fontLoaded) {
    return std::unexpected(
        std::make_error_code(std::errc::no_such_file_or_directory));
  };
  return std::unexpected(
      std::make_error_code(std::errc::resource_unavailable_try_again));
};

} // namespace fonts
} // namespace cards