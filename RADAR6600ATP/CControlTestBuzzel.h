#pragma once
#include "stdafx.h"

// CControlTestBuzzel dialog
class RadarATPTestDlg;

class CControlTestBuzzel : public CDialog
{
  DECLARE_DYNAMIC ( CControlTestBuzzel )

public:
  CControlTestBuzzel ( RadarATPTestDlg* pParent = nullptr );   // standard constructor
  virtual ~CControlTestBuzzel ( );


  // Dialog Data
#ifdef AFX_DESIGN_TIME
  enum {
    IDD = IDD_CONTROL_TEST_BUZZEL
  };
#endif

protected:
  virtual void DoDataExchange ( CDataExchange* pDX );    // DDX/DDV support
  virtual BOOL OnInitDialog ( ) override; // Add this line

  DECLARE_MESSAGE_MAP ( )
public:
  RadarATPTestDlg* m_Main;
  CButton m_startcheck [ 4 ];
  CButton m_buzzel_pass [ 4 ];
  CButton m_buzzel_failed [ 4 ];
  afx_msg void OnBnClickedStart1 ( );
  afx_msg void OnBnClickedStart2 ( );
  afx_msg void OnBnClickedStart3 ( );
  afx_msg void OnBnClickedStart4 ( );
  void SetEnableStartButton ( int index , bool value);
 // bool GetCurrentStatus ( int index );
  void SetEnablePassFailButton ( int index , bool value );
  // void SetParent ( RadarATPTestDlg* parent );
 

private:
  bool m_currentStatusStartButton [ 4 ];
public:
  afx_msg void OnBnClickedButtonPass1 ( );
  afx_msg void OnBnClickedButtonFailed1 ( );
  afx_msg void OnBnClickedButtonPass2 ( );
  afx_msg void OnBnClickedButtonFailed2 ( );
  afx_msg void OnBnClickedButtonPass3 ( );
  afx_msg void OnBnClickedButtonFailed3 ( );
  afx_msg void OnBnClickedButtonPass4 ( );
  afx_msg void OnBnClickedButtonFailed4 ( );
  afx_msg void OnBnClickedOkButton( );
};
