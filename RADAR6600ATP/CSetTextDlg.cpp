// CSetTextDlg.cpp : implementation file
//
#include "stdafx.h"
#include "RadarATPTest.h"
#include "CSetTextDlg.h"
#include "afxdialogex.h"


// CSetTextDlg dialog

IMPLEMENT_DYNAMIC(CSetTextDlg, CDialog)

CSetTextDlg::CSetTextDlg(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_SERIAL_DIALOG1, pParent)
	, m_SN_text(_T(""))
	, m_maxLength(12) // Initialize m_maxLength to a suitable value
{
}

CSetTextDlg::~CSetTextDlg()
{
}

void CSetTextDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_SN_TEXT, m_SN_text);
}

BEGIN_MESSAGE_MAP(CSetTextDlg, CDialog)
END_MESSAGE_MAP()
BOOL CSetTextDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Set focus to the edit control with ID IDC_EDIT_SN_TEXT
	GetDlgItem(IDC_EDIT_SN_TEXT)->SetFocus();
	// Increase the font size of the edit control
	//CEdit* pEditControl = (CEdit*)GetDlgItem(IDC_EDIT_SN_TEXT);
	//CFont font;
	//font.CreatePointFont(120, _T("Arial"));  // 120 is the font size in tenths of a point
	//pEditControl->SetFont(&font);

	// Return FALSE to set the focus manually

	CFont font;
	font.CreatePointFont(120, _T("Arial"));  // 120 is the font size in tenths of a point

	// Iterate through all controls in the dialog
	CWnd* pChild = GetWindow(GW_CHILD);
	while (pChild)
	{
		// Set the font for each control
		pChild->SetFont(&font);

		// Move to the next control
		pChild = pChild->GetNextWindow();
	}
	return FALSE;
}

void CSetTextDlg::SetMaxLength(int maxLength)
{
	m_maxLength = maxLength;
	// Update the maximum length of the edit control if the dialog is already created
	if (GetSafeHwnd()) {
		GetDlgItem(IDC_EDIT_SN_TEXT)->SendMessage(EM_SETLIMITTEXT, m_maxLength, 0);
	}
}

// CSetTextDlg message handlers
