
// HGA2PDFDlg.h: 头文件
//

#pragma once
#include "Xlsx2PDF.h"

// CHGA2PDFDlg 对话框
class CHGA2PDFDlg : public CDialogEx
{
// 构造
public:
	CHGA2PDFDlg(CWnd* pParent = nullptr);	// 标准构造函数

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_HGA2PDF_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 支持


// 实现
protected:
	HICON m_hIcon;

	// 生成的消息映射函数
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnBtnClickedTrans();
	DECLARE_MESSAGE_MAP()
private:
	void LoadExcelFileList();


	Xlsx2PDF transform;

	CComboBox* m_pComboExcel;
};
