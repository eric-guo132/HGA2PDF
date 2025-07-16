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

struct HGAData {

    std::wstring label;              // 序号
    std::wstring valid;              // 有效性
    std::wstring pass;               // 合格
    std::wstring threshold;          // 阈值
    std::wstring value;              // 检测值
    std::wstring test_abs;           // 检测吸光度
    std::wstring abs;                // 吸光度
    std::wstring oxy;                // 氧气浓度
    std::wstring lt;                 // 透光率
    std::wstring diameter;           // 瓶子直径
    std::wstring path_length;        // 有效光程长度
    std::wstring wall_thickness;     // 瓶子壁厚
    std::wstring set_speed;          // 设定线速度
    std::wstring test_speed;         // 检测线速度
    std::wstring time;               // 检测时间
    std::wstring real_time;          // 检测实际时间
    std::wstring warn_code;          // 警告代码
    std::wstring err_code;           // 故障代码
    std::wstring mode;               // 测量模式
    std::wstring reserved;           // 备用
};

class Xlsx2PDF
{
public:
	Xlsx2PDF();
	~Xlsx2PDF();

	bool Transform2PDF(std::wstring fileName);
	bool Xlsxpraser(std::wstring fileName);
    bool CsvParser(const std::wstring& fileName);
	bool OutPDF(std::wstring fileName);

private:
	std::vector<HGAData> allhgadata;
    std::vector<std::string> split(const std::string& line, char delimiter);
	std::wstring RemoveExtension(const std::wstring& fileName);
	std::string WStringToString(const std::wstring& wstr);
    std::wstring StringToWString(const std::string& wstr);
	std::string GetAvailableSavePath(const std::wstring& fileName, const std::string& directory = "D:\\IVS\\");
	void draw_image(HPDF_Doc pdf, HPDF_Page   page, const char* image_path, float x, float y, const char* image_type);
	
	
};

