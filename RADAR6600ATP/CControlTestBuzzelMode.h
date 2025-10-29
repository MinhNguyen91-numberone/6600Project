#pragma once


// CControlTestBuzzelMode dialog

class CControlTestBuzzelMode : public CDialog
{
	DECLARE_DYNAMIC(CControlTestBuzzelMode)

public:
	CControlTestBuzzelMode(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CControlTestBuzzelMode();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG1 };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
};
