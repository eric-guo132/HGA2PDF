#include "pch.h"
#include "Xlsx2PDF.h"
#include <io.h>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iostream>

namespace fs = std::filesystem;

Xlsx2PDF::Xlsx2PDF()
{
}

Xlsx2PDF::~Xlsx2PDF()
{
}

bool Xlsx2PDF::Transform2PDF(std::wstring fileName)
{
    CString name = L"D:\\IVS\\HGADATA_20250627_112147.csv";
    allhgadata.clear();
    if (CsvParser(name.GetString()))
    {
        if (OutPDF(RemoveExtension(fileName)))
        {
            return true;
        }
    }
    return false;
}

bool Xlsx2PDF::Xlsxpraser(std::wstring fileName)
{
    std::wstring file = fileName;
    Book* book = xlCreateXMLBook();
    if (book)
    {
        if (book->load(file.c_str()))
        {
            Sheet* sheet = book->getSheet(0);
            for (int row = 1; row < sheet->lastRow(); row++)
            {
                if (sheet->readStr(row, 0))
                {
                    HGAData hgadata;
                    hgadata.label = sheet->readStr(row, 0);
                    hgadata.valid = sheet->readStr(row, 1);
                    hgadata.pass = sheet->readStr(row, 2);
                    hgadata.threshold = sheet->readStr(row, 3);
                    hgadata.value = sheet->readStr(row, 4);
                    hgadata.test_abs = sheet->readStr(row, 5);
                    hgadata.abs = sheet->readStr(row, 6);
                    hgadata.oxy = sheet->readStr(row, 7);
                    hgadata.lt = sheet->readStr(row, 8);
                    hgadata.diameter = sheet->readStr(row, 9);
                    hgadata.path_length = sheet->readStr(row, 10);
                    hgadata.wall_thickness = sheet->readStr(row, 11);
                    hgadata.set_speed = sheet->readStr(row, 12);
                    hgadata.test_speed = sheet->readStr(row, 13);
                    hgadata.time = sheet->readStr(row, 14);
                    hgadata.real_time = sheet->readStr(row, 15);
                 /*   hgadata.warn_code = sheet->readStr(row, 16);
                    hgadata.err_code = sheet->readStr(row, 17);
                    hgadata.mode = sheet->readStr(row, 18);*/
                    //hgadata.reserved = sheet->readStr(row, 19);
                    allhgadata.push_back(hgadata);
                }
            }
            return true;
        }
        book->release();
    }
    return false;
}

bool Xlsx2PDF::CsvParser(const std::wstring& fileName)
{
    std::ifstream file(fileName);
    if (!file.is_open()) {

        return false;
    }

    std::string line;
    int row = 0;

    while (std::getline(file, line)) {
        // 跳过表头
        if (row++ == 0) continue;

        std::vector<std::string> fields = split(line, ',');

        if (fields.size() < 19) continue;  // 不足19列不处理

        HGAData hgadata;
        hgadata.label = StringToWString(fields[0]);
        hgadata.valid = StringToWString(fields[1]);
        hgadata.pass = StringToWString(fields[2]);
        hgadata.threshold = StringToWString(fields[3]);
        hgadata.value = StringToWString(fields[4]);
        hgadata.test_abs = StringToWString(fields[5]);
        hgadata.abs = StringToWString(fields[6]);
        hgadata.oxy = StringToWString(fields[7]);
        hgadata.lt = StringToWString(fields[8]);
        hgadata.diameter = StringToWString(fields[9]);
        hgadata.path_length = StringToWString(fields[10]);
        hgadata.wall_thickness = StringToWString(fields[11]);
        hgadata.set_speed = StringToWString(fields[12]);
        hgadata.test_speed = StringToWString(fields[13]);
        hgadata.time = StringToWString(fields[14]);
        hgadata.real_time = StringToWString(fields[15]);
        hgadata.warn_code = StringToWString(fields[16]);
        hgadata.err_code = StringToWString(fields[17]);
        hgadata.mode = StringToWString(fields[18]);


        allhgadata.push_back(hgadata);
    }

    return true;
}

void CALLBACK error_handler(HPDF_STATUS error_no, HPDF_STATUS detail_no, void* user_data)
{
    printf("ERROR: error_no=%04X, detail_no=%u\n", (HPDF_UINT)error_no,
        (HPDF_UINT)detail_no);
    HPDF_UINT8 errorNum = (HPDF_UINT8)error_no;
    if (errorNum > 117)
        errorNum = 0;
    jmp_buf env;
   
    longjmp(env, 1);
}

bool Xlsx2PDF::OutPDF(std::wstring fileName)
{
    HPDF_Doc pdf;

    HPDF_Page page[10000];
    int iPageNum = 0;
    char cPageNum[256];
    char cTotalPage[256];
    HPDF_REAL tw;
    HPDF_REAL height;
    HPDF_REAL width;
    pdf = HPDF_New(error_handler, NULL);
    jmp_buf env;
    if (!pdf)
        return false;
    if (setjmp(env))
    {
        HPDF_Free(pdf);
        return false;
    }

    HPDF_Font def_font;
    HPDF_UseCNSEncodings(pdf);
    HPDF_UseCNSFonts(pdf);
    def_font = HPDF_GetFont(pdf, "SimSun", "GBK-EUC-H");
    page[iPageNum] = HPDF_AddPage(pdf);
    HPDF_Page_SetFontAndSize(page[iPageNum], def_font, 16);
    //Add a new page object
    HPDF_Page_SetSize(page[iPageNum], HPDF_PAGE_SIZE_A4, HPDF_PAGE_PORTRAIT);
    height = HPDF_Page_GetHeight(page[iPageNum]);
    width = HPDF_Page_GetWidth(page[iPageNum]);

    //bottom line
    HPDF_REAL leftLine = 20;
    HPDF_REAL rightLine = width - 40;
    HPDF_REAL topLine = height - 130;
    HPDF_REAL bottomLine = 80;
    //Print the rectangle of the page
    HPDF_Page_SetLineWidth(page[iPageNum], 0.1);
    HPDF_Page_Rectangle(page[iPageNum], leftLine, bottomLine, rightLine, topLine);
    HPDF_Page_Stroke(page[iPageNum]);

    string page_title = "HGA数据统计";
    tw = HPDF_Page_TextWidth(page[iPageNum], page_title.c_str());
    HPDF_Page_BeginText(page[iPageNum]);
    HPDF_Page_TextOut(page[iPageNum], (width - tw) / 2, height - 30, page_title.c_str());
    HPDF_Page_EndText(page[iPageNum]);



    const int columnCount = 16;
    const char* titles[columnCount] = {
        "序号", "有效性", "合格", "阈值", "检测值", "检测吸光度", "吸光度", "氧气浓度", "透光率", "瓶子直径",
        "有效光程", "瓶子壁厚", "设定线速度", "检测线速度", "检测时间", "实际时间"
    };

    HPDF_REAL usableWidth = rightLine - leftLine;

    // 整数等分，每列宽度
    int baseWidth = (int)(usableWidth / columnCount); // 26
    int extra = (int)(usableWidth)-baseWidth * columnCount; // 剩余多出的宽度

    std::vector<int> colWidths(columnCount, baseWidth);
    colWidths[0] += extra;  // 第1列多出一点

    // 计算所有列的起点
    std::vector<HPDF_REAL> colStartX(columnCount + 1);
    colStartX[0] = leftLine;
    for (int i = 1; i <= columnCount; ++i) {
        colStartX[i] = colStartX[i - 1] + colWidths[i - 1];
    }

    // --- 画横线
    HPDF_Page_SetRGBStroke(page[iPageNum], 0, 0, 0);
    HPDF_Page_MoveTo(page[iPageNum], 20, height - 68);
    HPDF_Page_LineTo(page[iPageNum], width - 20, height - 68);

    // --- 画竖线（共19条）
    for (int i = 1; i < columnCount; ++i) {
        HPDF_Page_MoveTo(page[iPageNum], colStartX[i], height - 50);
        HPDF_Page_LineTo(page[iPageNum], colStartX[i], bottomLine);
    }

    HPDF_Page_Stroke(page[iPageNum]);

    // --- 写列标题
    HPDF_Page_BeginText(page[iPageNum]);
    HPDF_Page_SetFontAndSize(page[iPageNum], def_font, 6);  // 字体略微调小

    for (int i = 0; i < columnCount; ++i) {
        HPDF_REAL tw = HPDF_Page_TextWidth(page[iPageNum], titles[i]);
        HPDF_REAL textX = colStartX[i] + (colWidths[i] - tw) / 2;
        HPDF_Page_TextOut(page[iPageNum], textX, height - 61, titles[i]);
    }

    HPDF_Page_EndText(page[iPageNum]);


    HPDF_REAL rowHeight = 25;
    HPDF_REAL currentHeight = 0;
    int iRowNum = 0;

    for (int i = 0; i < allhgadata.size(); i++) {
        HGAData data = allhgadata[i];
        currentHeight = height - 70 - iRowNum * rowHeight;

        if (currentHeight < bottomLine + 5) {
            // === 换页 ===
            iRowNum = 0;
            iPageNum++;
            page[iPageNum] = HPDF_AddPage(pdf);
            HPDF_Page_SetSize(page[iPageNum], HPDF_PAGE_SIZE_A4, HPDF_PAGE_PORTRAIT);
            height = HPDF_Page_GetHeight(page[iPageNum]);
            width = HPDF_Page_GetWidth(page[iPageNum]);

            HPDF_Page_SetFontAndSize(page[iPageNum], def_font, 9);
            HPDF_Page_SetLineWidth(page[iPageNum], 0.1);
            HPDF_Page_Rectangle(page[iPageNum], 20, bottomLine, width - 40, height - 130);
            HPDF_Page_Stroke(page[iPageNum]);

            // 列宽重新计算
            HPDF_REAL usableWidth = width - 40 - 20; // right - left
            int baseWidth = (int)(usableWidth / columnCount);
            int extra = (int)usableWidth - baseWidth * columnCount;
            std::vector<int> colWidths(columnCount, baseWidth);
            colWidths[0] += extra;
            std::vector<HPDF_REAL> colStartX(columnCount + 1);
            colStartX[0] = 20;
            for (int k = 1; k <= columnCount; ++k)
                colStartX[k] = colStartX[k - 1] + colWidths[k - 1];

            // --- 列线 ---
            HPDF_Page_SetRGBStroke(page[iPageNum], 0, 0, 0);
            HPDF_Page_MoveTo(page[iPageNum], 20, height - 68);
            HPDF_Page_LineTo(page[iPageNum], width - 20, height - 68);
            for (int j = 1; j < columnCount; ++j) {
                HPDF_Page_MoveTo(page[iPageNum], colStartX[j], height - 50);
                HPDF_Page_LineTo(page[iPageNum], colStartX[j], bottomLine);
            }
            HPDF_Page_Stroke(page[iPageNum]);

            // --- 表头 ---
            HPDF_Page_BeginText(page[iPageNum]);
            HPDF_Page_SetFontAndSize(page[iPageNum], def_font, 6);
            for (int j = 0; j < columnCount; ++j) {
                std::string text = titles[j];
                HPDF_REAL tw = HPDF_Page_TextWidth(page[iPageNum], text.c_str());
                HPDF_REAL textX = colStartX[j] + (colWidths[j] - tw) / 2;
                HPDF_Page_TextOut(page[iPageNum], textX, height - 61, text.c_str());
            }
            HPDF_Page_EndText(page[iPageNum]);
        }

        // --- 写一行数据 ---
        HPDF_Page_BeginText(page[iPageNum]);
        HPDF_Page_SetFontAndSize(page[iPageNum], def_font, 8);


        for (int j = 0; j < columnCount; ++j) {
            std::string text;
            switch (j) {
            case 0:  text = WStringToString(data.label); break;
            case 1:  text = WStringToString(data.valid); break;
            case 2:  text = WStringToString(data.pass); break;
            case 3:  text = WStringToString(data.threshold); break;
            case 4:  text = WStringToString(data.value); break;
            case 5:  text = WStringToString(data.test_abs); break;
            case 6:  text = WStringToString(data.abs); break;
            case 7:  text = WStringToString(data.oxy); break;
            case 8:  text = WStringToString(data.lt); break;
            case 9:  text = WStringToString(data.diameter); break;
            case 10: text = WStringToString(data.path_length); break;
            case 11: text = WStringToString(data.wall_thickness); break;
            case 12: text = WStringToString(data.set_speed); break;
            case 13: text = WStringToString(data.test_speed); break;
            case 14: text = WStringToString(data.time); break;
            case 15: text = WStringToString(data.real_time); break;
            case 16: text = WStringToString(data.warn_code); break;
            case 17: text = WStringToString(data.err_code); break;
            case 18: text = WStringToString(data.mode); break;
            default: text = ""; break;
            }
            HPDF_REAL tw = HPDF_Page_TextWidth(page[iPageNum], text.c_str());
            HPDF_REAL textX = colStartX[j] + (colWidths[j] - tw) / 2;
            HPDF_Page_TextOut(page[iPageNum], textX, currentHeight - 12, text.c_str());
        }

      

        iRowNum++;
        // --- 下划线分隔 ---
        HPDF_Page_EndText(page[iPageNum]);
        HPDF_Page_SetRGBStroke(page[iPageNum], 0, 0, 0);
        HPDF_Page_MoveTo(page[iPageNum], 20, currentHeight - 20);
        HPDF_Page_LineTo(page[iPageNum], width - 20, currentHeight - 20);
        HPDF_Page_Stroke(page[iPageNum]);
    }

    for (int i = 0; i <= iPageNum; ++i)
    {
        HPDF_Page_SetRGBFill(page[i], 0, 0, 0);
        HPDF_Page_BeginText(page[i]);
        sprintf_s(cPageNum, "%d/", i + 1);
        sprintf_s(cTotalPage, "%d", iPageNum + 1);
        strcat_s(cPageNum, sizeof(cPageNum), cTotalPage);
        tw = HPDF_Page_TextWidth(page[i], cPageNum);
        HPDF_Page_TextOut(page[i], (width - tw) / 2, 22, cPageNum);
        HPDF_Page_EndText(page[i]);
    }

    HPDF_Page_BeginText(page[iPageNum]);
    HPDF_Page_MoveTextPos(page[iPageNum], 60, height - 80);

    HPDF_Page_TextOut(page[iPageNum], 40, 50, "操作人及日期:");
    HPDF_Page_EndText(page[iPageNum]);
    tw = HPDF_Page_TextWidth(page[iPageNum], "操作人及日期:");
    HPDF_Page_MoveTo(page[iPageNum], 45 + tw, 50);
    HPDF_Page_LineTo(page[iPageNum], width / 2, 50);
    HPDF_Page_Stroke(page[iPageNum]);

    HPDF_Page_BeginText(page[iPageNum]);
    HPDF_Page_TextOut(page[iPageNum], width / 2 + 25, 50, "审核人及日期:");
    HPDF_Page_EndText(page[iPageNum]);
    tw = HPDF_Page_TextWidth(page[iPageNum], "审核人及日期:");
    HPDF_Page_MoveTo(page[iPageNum], width / 2 + 30 + tw, 50);
    HPDF_Page_LineTo(page[iPageNum], width - 40, 50);
    HPDF_Page_Stroke(page[iPageNum]);

    //draw_image(pdf, page[0], "D:\\IVS\\logo.png", 30, height - 45, "png");
    //draw_image(pdf, page[0], "D:\\IVS\\logo.jpg", 30, height - 45, "jpg");

    std::string savePath = GetAvailableSavePath(fileName);
    HPDF_STATUS errorStatus = HPDF_SaveToFile(pdf, savePath.c_str());
    if (errorStatus != HPDF_OK) {
        HPDF_Free(pdf);
        return false;
    }
    HPDF_Free(pdf);

    return true;
}

std::vector<std::string> Xlsx2PDF::split(const std::string& line, char delimiter) {
    std::vector<std::string> result;
    std::istringstream ss(line);
    std::string item;

    while (std::getline(ss, item, delimiter)) {
        result.push_back(item);
    }

    return result;
}

std::wstring Xlsx2PDF::RemoveExtension(const std::wstring& fileName)
{
    size_t pos = fileName.rfind(L".xlsx");
    if (pos != std::wstring::npos) {
        return fileName.substr(0, pos);
    }
    return fileName;
}

std::string Xlsx2PDF::WStringToString(const std::wstring& wstr)
{
    if (wstr.empty()) return "";

    int size_needed = WideCharToMultiByte(
        CP_UTF8, 0, wstr.c_str(), -1, nullptr, 0, nullptr, nullptr
    );
    std::string strTo(size_needed - 1, 0);  // 减1是为了去除 null terminator
    WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1,
        &strTo[0], size_needed, nullptr, nullptr);
    return strTo;
}

std::wstring Xlsx2PDF::StringToWString(const std::string& wstr)
{
    if(wstr.empty()) return L"";

    int size_needed = MultiByteToWideChar(
        CP_UTF8, 0, wstr.c_str(), -1, nullptr, 0
    );
    std::wstring wstrTo(size_needed - 1, 0);
    MultiByteToWideChar(
        CP_UTF8, 0, wstr.c_str(), -1,
        &wstrTo[0], size_needed);
    return wstrTo;
}

std::string Xlsx2PDF::GetAvailableSavePath(const std::wstring& fileName, const std::string& directory)
{
    std::string baseName = WStringToString(fileName);
    std::string basePath = directory + baseName;
    std::string savePath = basePath + ".pdf";
    int counter = 1;

    while (fs::exists(savePath)) {
        savePath = basePath + "_" + std::to_string(counter++) + ".pdf";
    }

    return savePath;
}

void Xlsx2PDF::draw_image(HPDF_Doc pdf, HPDF_Page page, const char* image_path, float x, float y, const char* image_type)
{
    if (access(image_path, 0) != -1)
    {
        HPDF_Image image = nullptr;
        if (!strncmp(image_type, "jpg", 3)) image = HPDF_LoadJpegImageFromFile(pdf, image_path);
        if (!strncmp(image_type, "png", 3)) image = HPDF_LoadPngImageFromFile(pdf, image_path);
        if (image) HPDF_Page_DrawImage(page, image, x, y, HPDF_Image_GetWidth(image), HPDF_Image_GetHeight(image));
    }
}

