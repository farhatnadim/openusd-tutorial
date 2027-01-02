#include <pxr/base/tf/token.h>
#include <pxr/usd/sdf/path.h>
#include <pxr/usd/usd/prim.h>
#include <pxr/usd/usd/stage.h>
#include <pxr/usd/sdf/layer.h>
#include <expected>
#include <filesystem>
#include <format>
#include <print>
#include <string>

namespace fs = std::filesystem;
using namespace pxr;


using Result = std::expected<void, std::string>;

[[nodiscard]] Result print_info(const UsdStage& stage)
{
  std::string usda;
  if (!stage.ExportToString(&usda, /*addSourceFileComment=*/false)) {
    return std::unexpected("ExportToString failed");
  }
  std::println("{}", usda);
  return {};
}

[[nodiscard]] Result example_1(const fs::path& path)
{
  std::println("Example 1: Create Empty Stage");
  std::error_code ec;
  fs::remove(path, ec);

  UsdStageRefPtr stage = UsdStage::CreateNew(path.string());
  if (!stage) {
    return std::unexpected(std::format("Failed to create stage: {}", path.string()));
  }
  return print_info(*stage);
}

[[nodiscard]] Result example_2(const fs::path& in_path, const fs::path& out_path)
{
  std::println("Example 2: Open USD, add a Prim, then Export");
  UsdStageRefPtr stage = UsdStage::Open(in_path.string());
  if (!stage) {
    return std::unexpected(std::format("Failed to open stage: {}", in_path.string()));
  }

  stage->DefinePrim(SdfPath("/World"), TfToken("Xform"));
  if (!stage->Export(out_path.string())) {
    return std::unexpected(std::format("Failed to export stage: {}", out_path.string()));
  }
  return print_info(*stage);
}

[[nodiscard]] Result example_3(const fs::path& out_path)
{
  std::println("Example 3: In-Memory Stage");
  UsdStageRefPtr stage = UsdStage::CreateInMemory();
  if (!stage) {
    return std::unexpected("Failed to create in-memory stage");
  }

  stage->DefinePrim(SdfPath("/World"), TfToken("Xform"));
  if (!stage->Export(out_path.string())) {
    return std::unexpected(std::format("Failed to export stage: {}", out_path.string()));
  }
  return print_info(*stage);
}
[[nodiscard]] Result example_4(const fs::path & out_path)
{
  std::println("Example 4 : Extra Layer");
  // we create the stage 
  UsdStageRefPtr stage = UsdStage::CreateNew(out_path.string());
  // we extract the root layer 
  SdfLayerHandle root_layer = stage->GetRootLayer();
  fs::path relative_path = fs::relative(root_layer->GetIdentifier());
  std::println("Relative path {}\n", relative_path.string());
  stage->DefinePrim(SdfPath("/World"),TfToken("Xform"));
  // the extra layer has its own file 
  SdfLayerHandle extra_layer = SdfLayer::CreateNew("_assets/extra_layer.usdc");
  // tie it in to the roolayer 
  std::println("Basename {}", extra_layer->GetIdentifier());
  

}
int main()
{
  const fs::path dir = "_assets/01_Stage";
  std::error_code ec;
  fs::create_directories(dir, ec);
  if (ec) {
    std::println(stderr, "Failed to create directory {}: {}", dir.string(), ec.message());
    return 1;
  }

  const fs::path file_path_1 = dir / "example_1.usda";
  const fs::path file_path_2 = dir / "example_2.usda";
  const fs::path file_path_3 = dir / "example_3.usda";
  const fs::path file_path_4 = dir / "example_4.usda";
  const Result res = example_1(file_path_1)
                         .and_then([&] { return example_2(file_path_1, file_path_2); })
                         .and_then([&] { return example_3(file_path_3); }).and_then([&file_path_4]{return example_4(file_path_4);});

  if (!res) {
    std::println(stderr, "Error: {}", res.error());
    return 1;
  }
  return 0;
}
