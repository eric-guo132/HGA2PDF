#include "pch.h"
#include "Xlsx2PDF.h"
#include <io.h>
#include <filesystem>

namespace fs = std::filesystem;

Xlsx2PDF::Xlsx2PDF()
{
}

Xlsx2PDF::~Xlsx2PDF()
{
}

bool Xlsx2PDF::Transform2PDF(std::wstring fileName)
{
    allhgadata.clear();
    if (Xlsxpraser(fileName))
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
    std::wstring file = L"D:\\IVS\\" + fileName;
    Book* book = xlCreateXMLBook();
    if (book)
    {
        if (book->load(file.c_str()))
        {
            Sheet* sheet = book->getSheet(0);
            if (sheet)
            {
                for (int row = 1; row < sheet->lastRow(); row++)
                {
                    if (sheet->readStr(row, 0))
                    {
                        HGAData hgadata;
                        hgadata.label = sheet->readStr(row, 0);
                        hgadata.airvalue = sheet->readStr(row, 1);
                        hgadata.threshold = sheet->readStr(row, 2);
                        allhgadata.push_back(hgadata);
                    }
                }
                return true;
            }
        }
        book->release();
    }
    return false;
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
    HPDF_REAL leftLine   = 20;
    HPDF_REAL rightLine  = width - 40;
    HPDF_REAL topLine    = height - 130;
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

   

    HPDF_Page_SetFontAndSize(page[iPageNum], def_font, 9);
    HPDF_REAL FirstSplitLine = 60;
    HPDF_REAL SecSplitLine = 280;

    HPDF_Page_SetRGBStroke(page[iPageNum], 0, 0, 0);
    HPDF_Page_MoveTo(page[iPageNum], 20, height - 68);
    HPDF_Page_LineTo(page[iPageNum], width - 20, height - 68);
    HPDF_Page_MoveTo(page[iPageNum], FirstSplitLine, height - 50);
    HPDF_Page_LineTo(page[iPageNum], FirstSplitLine, bottomLine);
    HPDF_Page_MoveTo(page[iPageNum], SecSplitLine, height - 50);
    HPDF_Page_LineTo(page[iPageNum], SecSplitLine, bottomLine);
 
    HPDF_Page_Stroke(page[iPageNum]);

    HPDF_Page_BeginText(page[iPageNum]);

    tw = HPDF_Page_TextWidth(page[iPageNum], "编号");
    HPDF_Page_TextOut(page[iPageNum], (FirstSplitLine - tw) / 2 + 10, height - 61, "编号");
   
    tw = HPDF_Page_TextWidth(page[iPageNum], "空气值");
    HPDF_Page_TextOut(page[iPageNum], (SecSplitLine - FirstSplitLine - tw) / 2 + FirstSplitLine, height - 61, "空气值");

    tw = HPDF_Page_TextWidth(page[iPageNum], "阈值");
    HPDF_Page_TextOut(page[iPageNum], (width - 20- SecSplitLine - tw) / 2 + SecSplitLine, height - 61, "阈值");
    HPDF_Page_EndText(page[iPageNum]);

 

    HPDF_REAL rowHeight = 25;
    HPDF_REAL currentHeight = 0;
    int iRowNum = 0;

    if (allhgadata.size() > 0)
    {
        for (const HGAData& data : allhgadata) {
            currentHeight = height - 70 - iRowNum * rowHeight;
            if (currentHeight < bottomLine+5 )
            {
                //new page
                iRowNum = 0;
                iPageNum++;
                page[iPageNum] = HPDF_AddPage(pdf);
                currentHeight = height - 65 - iRowNum * rowHeight;
                HPDF_Page_SetFontAndSize(page[iPageNum], def_font, 9);
                HPDF_Page_SetSize(page[iPageNum], HPDF_PAGE_SIZE_A4, HPDF_PAGE_PORTRAIT);
                height = HPDF_Page_GetHeight(page[iPageNum]);
                width = HPDF_Page_GetWidth(page[iPageNum]);

                HPDF_Page_SetLineWidth(page[iPageNum], 0.1);
                HPDF_Page_Rectangle(page[iPageNum], 20, bottomLine, width - 40, height - 130);
                HPDF_Page_Stroke(page[iPageNum]);
                HPDF_Page_SetRGBStroke(page[iPageNum], 0, 0, 0);
                HPDF_Page_MoveTo(page[iPageNum], 20, height - 68);
                HPDF_Page_LineTo(page[iPageNum], width - 20, height - 68);
                HPDF_Page_MoveTo(page[iPageNum], FirstSplitLine, height - 50);
                HPDF_Page_LineTo(page[iPageNum], FirstSplitLine, bottomLine);
                HPDF_Page_MoveTo(page[iPageNum], SecSplitLine, height - 50);
                HPDF_Page_LineTo(page[iPageNum], SecSplitLine, bottomLine);

                HPDF_Page_Stroke(page[iPageNum]);

                HPDF_Page_BeginText(page[iPageNum]);

                tw = HPDF_Page_TextWidth(page[iPageNum], "编号");
                HPDF_Page_TextOut(page[iPageNum], (FirstSplitLine  - tw) / 2 + 10, height - 61, "编号");

                tw = HPDF_Page_TextWidth(page[iPageNum], "空气值");
                HPDF_Page_TextOut(page[iPageNum], (SecSplitLine - FirstSplitLine - tw) / 2 + FirstSplitLine, height - 61, "空气值");

                tw = HPDF_Page_TextWidth(page[iPageNum], "阈值");
                HPDF_Page_TextOut(page[iPageNum], (width - 20 - SecSplitLine - tw) / 2 + SecSplitLine, height - 61, "阈值");
                HPDF_Page_EndText(page[iPageNum]);
               
            }
            HPDF_Page_BeginText(page[iPageNum]);
            tw = HPDF_Page_TextWidth(page[iPageNum], WStringToString(data.label).c_str());
            HPDF_Page_TextOut(page[iPageNum], (FirstSplitLine - tw) / 2 + 10, currentHeight - 12, WStringToString(data.label).c_str());
            tw = HPDF_Page_TextWidth(page[iPageNum], WStringToString(data.airvalue).c_str());
            HPDF_Page_TextOut(page[iPageNum], (SecSplitLine - FirstSplitLine - tw) / 2 + FirstSplitLine, currentHeight - 12, WStringToString(data.airvalue).c_str());
            tw = HPDF_Page_TextWidth(page[iPageNum], WStringToString(data.threshold).c_str());
            HPDF_Page_TextOut(page[iPageNum], (width - 20 - SecSplitLine - tw) / 2 + SecSplitLine, currentHeight - 12, WStringToString(data.threshold).c_str());
       
            iRowNum++;
            HPDF_Page_EndText(page[iPageNum]);
            HPDF_Page_SetRGBStroke(page[iPageNum], 0, 0, 0);
            HPDF_Page_MoveTo(page[iPageNum], 20, currentHeight - 20);
            HPDF_Page_LineTo(page[iPageNum], width - 20, currentHeight - 20);
            HPDF_Page_Stroke(page[iPageNum]);
          
        }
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

    draw_image(pdf, page[0], "D:\\IVS\\logo.png", 30, height - 45, "png");
    draw_image(pdf, page[0], "D:\\IVS\\logo.jpg", 30, height - 45, "jpg");

    std::string savePath = GetAvailableSavePath(fileName);
    HPDF_STATUS errorStatus = HPDF_SaveToFile(pdf, savePath.c_str());
    if (errorStatus != HPDF_OK) {
        HPDF_Free(pdf);
        return false;
    }
    HPDF_Free(pdf);

    return true;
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

