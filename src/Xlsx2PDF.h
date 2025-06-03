#pragma once
#include "libxl.h"
#include <string>
#include <vector>
#include "hpdf.h"
#include "hpdf_error.h"

using namespace std;
using namespace libxl;

//std::wstring filedir = L"D:\\IVS\\";
//jmp_buf env;

struct HGAData
{
	std::wstring label;
	std::wstring airvalue;
	std::wstring threshold;

};

class Xlsx2PDF
{
public:
	Xlsx2PDF();
	~Xlsx2PDF();

	bool Transform2PDF(std::wstring fileName);
	bool Xlsxpraser(std::wstring fileName);
	bool OutPDF(std::wstring fileName);

private:
	std::vector<HGAData> allhgadata;

	std::wstring RemoveExtension(const std::wstring& fileName);
	std::string WStringToString(const std::wstring& wstr);
	std::string GetAvailableSavePath(const std::wstring& fileName, const std::string& directory = "D:\\IVS\\");
	void draw_image(HPDF_Doc pdf, HPDF_Page   page, const char* image_path, float x, float y, const char* image_type);
	
	
};

