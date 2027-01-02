#include <pxr/usd/usd/stage.h>
#include <filesystem>
#include <pxr/base/tf/token.h>
#include <print>
#include <string>
#include <pxr/usd/sdf/path.h>
#include <pxr/usd/usd/prim.h>

namespace fs = std::filesystem;
using namespace pxr;


void print_info(UsdStageRefPtr stage)
{
  std::string print_info;
  stage->ExportToString(&print_info,false);
  println("{}\n",print_info);
}
void example_1(const fs::path & path)
{
  std::println("Example 1 Create Empty Stage \n");
  UsdStageRefPtr stage = UsdStage::CreateNew(path.string());
  print_info(stage); 
}

void example_2(const fs::path & in_path, const fs::path & out_path)
{
  std::println("Example 2 Open Usd, add a Prim then Save \n");
  UsdStageRefPtr stage = UsdStage::Open(in_path.string());
  stage->DefinePrim(SdfPath("/World"),TfToken("Xform"));
  stage->Export(out_path.string());
  print_info(stage);  

}

void example_3(const fs::path & in_path)
{
  std::println("Example 3 In Stage Memory \n");
  UsdStageRefPtr stage = UsdStage::CreateInMemory();
  stage->DefinePrim(SdfPath("/world"),TfToken("Xform"));
  stage->Export(in_path);
  print_info(stage);
}
int main ()
{
  fs::path dir = "_assests/01_Stage";
  fs::path file_path_1 = dir / "example_1.usda";
  fs::path file_path_2 = dir / "example_2.usda";
  fs::path file_path_3 = dir / "example_3.usda";
  example_1(file_path_1);
  example_2(file_path_1, file_path_2);
  example_3(file_path_3);
}