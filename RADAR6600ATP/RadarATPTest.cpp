
// RadarATPTest.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "RadarATPTest.h"
#include "RadarATPTestDlg.h"
#include "./json/json.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CRadarATPTestApp

BEGIN_MESSAGE_MAP(CRadarATPTestApp, CWinAppEx)
	ON_COMMAND(ID_HELP, &CWinApp::OnHelp)
END_MESSAGE_MAP()


// CRadarATPTestApp construction

CRadarATPTestApp::CRadarATPTestApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}


// The one and only CRadarATPTestApp object

CRadarATPTestApp theApp;


// CRadarATPTestApp initialization

BOOL CRadarATPTestApp::InitInstance()
{
	// InitCommonControlsEx() is required on Windows XP if an application
	// manifest specifies use of ComCtl32.dll version 6 or later to enable
	// visual styles.  Otherwise, any window creation will fail.
	INITCOMMONCONTROLSEX InitCtrls;
	InitCtrls.dwSize = sizeof(InitCtrls);
	// Set this to include all the common control classes you want to use
	// in your application.
	InitCtrls.dwICC = ICC_WIN95_CLASSES;
	InitCommonControlsEx(&InitCtrls);

	CWinAppEx::InitInstance();

	AfxEnableControlContainer();

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	// of your final executable, you should remove from the following
	// the specific initialization routines you do not need
	// Change the registry key under which our settings are stored
	// TODO: You should modify this string to be something appropriate
	// such as the name of your company or organization
	SetRegistryKey(_T("Local AppWizard-Generated Applications"));

	/*RadarATPTestDlg dlg;
	m_pMainWnd = &dlg;*/
	RadarATPTestDlg* pDlg = new RadarATPTestDlg;
	CWnd* pWnd = static_cast<CWnd*>(pDlg);
	m_pMainWnd = pWnd;

	if (m_pMainWnd == nullptr)
	{
		// Handle the error condition if the cast fails
		// ...

		// Don't forget to delete the allocated memory
		delete pDlg;
		return FALSE;
	}
	INT_PTR nResponse = pDlg->DoModal();

	if (nResponse == IDOK)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with OK
	}
	else if (nResponse == IDCANCEL)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with Cancel
	}

	// Since the dialog has been closed, return FALSE so that we exit the
	//  application, rather than start the application's message pump.
	// Don't forget to delete the allocated memory
	delete pDlg;
	return FALSE;
}
