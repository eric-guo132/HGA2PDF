
// HGA2PDFDlg.cpp: 实现文件
//

#include "pch.h"
#include "framework.h"
#include "HGA2PDF.h"
#include "HGA2PDFDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// 用于应用程序“关于”菜单项的 CAboutDlg 对话框

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

// 实现
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CHGA2PDFDlg 对话框



CHGA2PDFDlg::CHGA2PDFDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_HGA2PDF_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CHGA2PDFDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CHGA2PDFDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BTN_TRANS, &CHGA2PDFDlg::OnBtnClickedTrans)
END_MESSAGE_MAP()


// CHGA2PDFDlg 消息处理程序

BOOL CHGA2PDFDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 将“关于...”菜单项添加到系统菜单中。

	// IDM_ABOUTBOX 必须在系统命令范围内。
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 设置此对话框的图标。  当应用程序主窗口不是对话框时，框架将自动
	//  执行此操作
	SetIcon(m_hIcon, TRUE);			// 设置大图标
	SetIcon(m_hIcon, FALSE);		// 设置小图标

	m_pComboExcel = (CComboBox*)GetDlgItem(IDC_COMBO1);

	// 初始化加载Excel文件列表
	LoadExcelFileList();
	// TODO: 在此添加额外的初始化代码

	return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}

void CHGA2PDFDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 如果向对话框添加最小化按钮，则需要下面的代码
//  来绘制该图标。  对于使用文档/视图模型的 MFC 应用程序，
//  这将由框架自动完成。

void CHGA2PDFDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 用于绘制的设备上下文

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 使图标在工作区矩形中居中
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 绘制图标
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

//当用户拖动最小化窗口时系统调用此函数取得光标
//显示。
HCURSOR CHGA2PDFDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CHGA2PDFDlg::OnBtnClickedTrans()
{
	int nSel = m_pComboExcel->GetCurSel();
	CString strText;
	if (nSel != CB_ERR) {
		m_pComboExcel->GetLBText(nSel, strText);
		if (transform.Transform2PDF(strText.GetBuffer())) 
		{
			AfxMessageBox(L"导出成功！");

		}
		else
		{
			AfxMessageBox(L"导出失败！");
		}	
	}
}

void CHGA2PDFDlg::LoadExcelFileList()
{
	if (m_pComboExcel == NULL)
		return;

	// 清空ComboBox
	m_pComboExcel->ResetContent();

	// 设置搜索路径和文件模式
	CString strPath = _T("D:\\ivs\\*.xlsx");  // 匹配.xls和.xlsx文件

	CFileFind finder;
	BOOL bWorking = finder.FindFile(strPath);

	while (bWorking)
	{
		bWorking = finder.FindNextFile();

		// 跳过目录
		if (finder.IsDirectory())
			continue;

		// 获取文件名（不包含路径）
		CString strFileName = finder.GetFileName();

		// 添加到ComboBox中
		m_pComboExcel->AddString(strFileName);
	}

	finder.Close();

	// 可选：设置默认选中第一项
	if (m_pComboExcel->GetCount() > 0)
	{
		m_pComboExcel->SetCurSel(0);
	}
}


