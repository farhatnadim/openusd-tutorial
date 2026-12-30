#include <pxr/usd/usd/stage.h>
#include <filesystem>
#include <print>
#include <string>
namespace fs = std::filesystem;
using namespace pxr;



int main ()
{
  
  fs::path file_path = "_assests/first_stage.usda";
  UsdStageRefPtr stage = UsdStage::CreateNew(file_path.string());
  std::string print_info;
  stage->ExportToString(&print_info,true);
  println("info {}\n", print_info);

}
