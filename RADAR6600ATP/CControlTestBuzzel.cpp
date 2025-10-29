// CControlTestBuzzel.cpp : implementation file
//
#include "stdafx.h"
#include "RadarATPTest.h"
#include "CControlTestBuzzel.h"
#include "afxdialogex.h"
#include "RadarATPTestDlg.h"

// CControlTestBuzzel dialog

IMPLEMENT_DYNAMIC ( CControlTestBuzzel, CDialog )

CControlTestBuzzel::CControlTestBuzzel ( RadarATPTestDlg* pParent /*=nullptr*/ )
  : CDialog ( IDD_CONTROL_TEST_BUZZEL, pParent ), m_Main ( pParent ) // it will automatically initialize m_Main to pParent which called the class
{
}

CControlTestBuzzel::~CControlTestBuzzel ( )
{
}

void CControlTestBuzzel::DoDataExchange ( CDataExchange* pDX )
{
  CDialog::DoDataExchange ( pDX );
  DDX_Control ( pDX, IDC_START1, m_startcheck [ 0 ] );
  DDX_Control ( pDX, IDC_START2, m_startcheck [ 1 ] );
  DDX_Control ( pDX, IDC_START3, m_startcheck [ 2 ] );
  DDX_Control ( pDX, IDC_START4, m_startcheck [ 3 ] );

  DDX_Control ( pDX, IDC_BUTTON_PASS1, m_buzzel_pass [ 0 ] );
  DDX_Control ( pDX, IDC_BUTTON_PASS2, m_buzzel_pass [ 1 ] );
  DDX_Control ( pDX, IDC_BUTTON_PASS3, m_buzzel_pass [ 2 ] );
  DDX_Control ( pDX, IDC_BUTTON_PASS4, m_buzzel_pass [ 3 ] );


  DDX_Control ( pDX, IDC_BUTTON_FAILED1, m_buzzel_failed [ 0 ] );
  DDX_Control ( pDX, IDC_BUTTON_FAILED2, m_buzzel_failed [ 1 ] );
  DDX_Control ( pDX, IDC_BUTTON_FAILED3, m_buzzel_failed [ 2 ] );
  DDX_Control ( pDX, IDC_BUTTON_FAILED4, m_buzzel_failed [ 3 ] );
}

BOOL CControlTestBuzzel::OnInitDialog ( )
{
  CDialog::OnInitDialog ( );
  for ( int i = 0; i < 4; ++i ) {
    m_startcheck [ i ].EnableWindow ( FALSE );
    m_buzzel_pass [ i ].EnableWindow ( FALSE );
    m_buzzel_failed [ i ].EnableWindow ( FALSE );

  }

  return TRUE;  // return TRUE unless you set the focus to a control
                // EXCEPTION: OCX Property Pages should return FALSE
}


BEGIN_MESSAGE_MAP ( CControlTestBuzzel, CDialog )
  ON_BN_CLICKED ( IDC_START1, &CControlTestBuzzel::OnBnClickedStart1 )
  ON_BN_CLICKED ( IDC_START2, &CControlTestBuzzel::OnBnClickedStart2 )
  ON_BN_CLICKED ( IDC_START3, &CControlTestBuzzel::OnBnClickedStart3 )
  ON_BN_CLICKED ( IDC_START4, &CControlTestBuzzel::OnBnClickedStart4 )
  ON_BN_CLICKED ( IDC_BUTTON_PASS1, &CControlTestBuzzel::OnBnClickedButtonPass1 )
  ON_BN_CLICKED ( IDC_BUTTON_FAILED1, &CControlTestBuzzel::OnBnClickedButtonFailed1 )
  ON_BN_CLICKED ( IDC_BUTTON_PASS2, &CControlTestBuzzel::OnBnClickedButtonPass2 )
  ON_BN_CLICKED ( IDC_BUTTON_FAILED2, &CControlTestBuzzel::OnBnClickedButtonFailed2 )
  ON_BN_CLICKED ( IDC_BUTTON_PASS3, &CControlTestBuzzel::OnBnClickedButtonPass3 )
  ON_BN_CLICKED ( IDC_BUTTON_FAILED3, &CControlTestBuzzel::OnBnClickedButtonFailed3 )
  ON_BN_CLICKED ( IDC_BUTTON_PASS4, &CControlTestBuzzel::OnBnClickedButtonPass4 )
  ON_BN_CLICKED ( IDC_BUTTON_FAILED4, &CControlTestBuzzel::OnBnClickedButtonFailed4 )
  ON_BN_CLICKED( IDC_OK_BUTTON, &CControlTestBuzzel::OnBnClickedOkButton )
END_MESSAGE_MAP ( )


// CControlTestBuzzel message handlers
void CControlTestBuzzel::OnBnClickedStart1 ( )
{
  m_Main->m_StartBuzzelCheck [ 0 ] = true;
  // TODO: Add your control notification handler code here
}
void CControlTestBuzzel::OnBnClickedStart2 ( )
{
  m_Main->m_StartBuzzelCheck [ 1 ] = true;
  // TODO: Add your control notification handler code here
}


void CControlTestBuzzel::OnBnClickedStart3 ( )
{
  m_Main->m_StartBuzzelCheck [ 2 ] = true;
  // TODO: Add your control notification handler code here
}


void CControlTestBuzzel::OnBnClickedStart4 ( )
{
  m_Main->m_StartBuzzelCheck [ 3 ] = true;
}




void CControlTestBuzzel::SetEnableStartButton ( int index, bool value )
{
  m_startcheck [ index ].EnableWindow ( value );
}



void CControlTestBuzzel::SetEnablePassFailButton ( int index , bool value)
{
  m_buzzel_pass [ index ].EnableWindow ( value );
  m_buzzel_failed [ index ].EnableWindow ( value );
}



void CControlTestBuzzel::OnBnClickedButtonPass1 ( )
{
  m_Main->userDidSelectedBuzzelMode [ 0 ] = I_PASS;
}

void CControlTestBuzzel::OnBnClickedButtonFailed1 ( )
{
  m_Main->userDidSelectedBuzzelMode [ 0 ] = I_FAIL;

}

void CControlTestBuzzel::OnBnClickedButtonPass2 ( )
{
  m_Main->userDidSelectedBuzzelMode [ 1 ] = I_PASS;
  // TODO: Add your control notification handler code here
}

void CControlTestBuzzel::OnBnClickedButtonFailed2 ( )
{
  m_Main->userDidSelectedBuzzelMode [ 1 ] = I_FAIL;
}

void CControlTestBuzzel::OnBnClickedButtonPass3 ( )
{
  m_Main->userDidSelectedBuzzelMode [ 2 ] = I_PASS;
}

void CControlTestBuzzel::OnBnClickedButtonFailed3 ( )
{
  m_Main->userDidSelectedBuzzelMode [ 2 ] = I_FAIL;
}

void CControlTestBuzzel::OnBnClickedButtonPass4 ( )
{
  m_Main->userDidSelectedBuzzelMode [ 3 ] = I_PASS;
}

void CControlTestBuzzel::OnBnClickedButtonFailed4 ( )
{
  m_Main->userDidSelectedBuzzelMode [ 3 ] = I_FAIL;
}


void CControlTestBuzzel::OnBnClickedOkButton( )
{
  EndDialog( IDOK );
  // TODO: Add your control notification handler code here
}
