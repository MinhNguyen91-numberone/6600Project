// RadarATPTestDlg.cpp : implementation file
//

#include "stdafx.h"
#include "RadarATPTestDlg.h"
#include "Resource.h"
#include <memory>
#include "ListAllComPort.h"
#include "ComType\ATComDetector.h"
#include "ComType\PLCComDetector.h"
#include "ComType\GDM360ComDetector.h"
//#include "CSmtp.h"
#include <iostream>
#include <regex>
#include <chrono>
#include "ForseToEndDSlite.h"

//#include "byte_order_reverser.h"
#define LOG_DIRECTORY L"RADAR_LOG"
#define RADAR_FAILED_LOG L"RADAR_FAILED_LOG"
#ifdef _DEBUG
#define WRITE_LOG_IN_DEBUG_BUILD(pMain, strLogMessage) (pMain->WriteLogFile(strLogMessage))
#else
#define WRITE_LOG_IN_DEBUG_BUILD(pMain, strLogMessage)
#endif
DWORD WINAPI ThreadCheckMCUVer( LPVOID lParam );
DWORD WINAPI ThreadCheckFlashECU( LPVOID lParam );
DWORD WINAPI ThreadCheckECUActiveCurrentRst( LPVOID lParam );
DWORD WINAPI ThreadCheckFlashRADAR( LPVOID lParam );
DWORD WINAPI ThreadCheckCPUVer( LPVOID lParam );

DWORD WINAPI ThreadCheckActiveCurrentRst( LPVOID lParam );
DWORD WINAPI ThreadCheckWSN( LPVOID lParam );
DWORD WINAPI ThreadCheckRSN( LPVOID lParam );
DWORD WINAPI ThreadCheckWID( LPVOID lParam );
DWORD WINAPI ThreadCheckRID( LPVOID lParam );


DWORD WINAPI ThreadDoTestInit( LPVOID lParam );
DWORD WINAPI ThreadCheckDataCollect( LPVOID lParam );
DWORD WINAPI ThreadCheckMIXTest( LPVOID lParam );

DWORD WINAPI ThreadCheckDT_G0_0( LPVOID lParam );
DWORD WINAPI ThreadCheckDT_G0_1( LPVOID lParam );
DWORD WINAPI ThreadCheckDT_G0_2( LPVOID lParam );
DWORD WINAPI ThreadCheckDT_G1_0( LPVOID lParam ); // Corresponds to DT_8201_G0_0 from your original
DWORD WINAPI ThreadCheckDT_G1_1( LPVOID lParam ); // Corresponds to DT_8201_G0_1 from your original
DWORD WINAPI ThreadCheckDT_G1_2( LPVOID lParam ); // Corresponds to DT_8201_G0_2 from your original
DWORD WINAPI ThreadCheckDT_G2_0( LPVOID lParam ); // Corresponds to DT_8201_G1_0 from your original
DWORD WINAPI ThreadCheckDT_G2_1( LPVOID lParam ); // Corresponds to DT_8201_G1_1 from your original
DWORD WINAPI ThreadCheckDT_G2_2( LPVOID lParam ); // Corresponds to DT_8201_G1_2 from your original


void TerminateProcessById( DWORD dwProcessId ) {
  HANDLE hProcess = OpenProcess( PROCESS_TERMINATE, FALSE, dwProcessId );
  if ( hProcess != NULL ) {
    TerminateProcess( hProcess, 0 );
    CloseHandle( hProcess );
  }
}


void TerminateProcessByIdAndName( DWORD dwProcessId, const WCHAR * szProcessName ) {
  HANDLE hProcess = OpenProcess( PROCESS_TERMINATE, FALSE, dwProcessId );
  if ( hProcess != NULL ) {
    // Get the process name by process ID
    WCHAR processName [ MAX_PATH ];
    if ( GetModuleFileNameExW( hProcess, NULL, processName, MAX_PATH ) > 0 ) {
      // Check if the process name matches the provided name
      if ( wcscmp( processName, szProcessName ) == 0 ) {
        // Terminate the process if the names match
        TerminateProcess( hProcess, 0 );
      }
      else {
        // Log or handle the case where the names don't match
      }
    }

    CloseHandle( hProcess );
  }
}

CString strAllMES [ 4 ];
CString strSettingIniPath = _T( ".\\Setting.ini" );//Read parameter from current directory's setting.ini
CString g_strXMLFilePath;
int g_iCheckConnect;
int g_iSuspendTestDone;
int g_iRepeatTimes;
int g_iRepeatReboot;
int g_iRepeatCounter;
int g_iRepeatStart = 0;
int g_iPassTimes = 0;
int g_iTestingFlag;
BOOL g_bCheckDone;
CString g_RepeatSN;
CString g_RepeatPBSN;

#ifdef _DEBUG
#define new DEBUG_NEW
#endif
#define NO_OF_TEST_PANEL 4

RadarATPTestDlg::RadarATPTestDlg( CWnd * pParent /*=NULL*/ )
  : CDialog( RadarATPTestDlg::IDD, pParent ), m_ControlTestBuzzelDlg( nullptr )
{
  //OpenLogFile();

  if ( !m_ControlTestBuzzelDlg )
  {
    m_ControlTestBuzzelDlg = new CControlTestBuzzel( this );
    m_ControlTestBuzzelDlg->m_Main = this; // Set parent reference
    m_ControlTestBuzzelDlg->Create( IDD_CONTROL_TEST_BUZZEL, this );
  }

  for ( int i = 0; i < NO_OF_TEST_PANEL; i++ )
  {
    m_AtQuery [ i ].SetRadarATPTestDlgPtr( this );
    m_PLC [ i ].SetRadarATPTestDlgPtr( this );
    //m_nStatusIndex[i] = 0;
    m_nStatusIndex [ i ].store( 0 );
  }

  m_hIcon = AfxGetApp( )->LoadIcon( IDR_MAINFRAME );
  m_iTimeOut = DEFAULT_TIME;
  m_bfTimeOutFlag = FALSE;
  m_strAtpTitle.Empty( );

  for ( auto & it : m_bfClick ) {
    it = I_INI;
  }
  for ( int i = 0; i < NO_OF_TEST_PANEL; i++ )
  {
    for ( auto & it : m_bItemResult [ i ] ) {
      it = TRUE;
    }

  }

  atpTestingModes [ L"Normal" ] = "1";
  atpTestingModes [ L"SA" ] = "2";
  atpTestingModes [ L"FA" ] = "3";


  FunctionIndexTable [ L"RADAR_FW_UPDATE" ] = FLASHRADAR;
  FunctionIndexTable [ L"RADAR_FW_CHECK" ] = CPUVER;
  FunctionIndexTable [ L"ACTIVE_CURRENT" ] = ACTIVECURRENT; // Ladar.
  FunctionIndexTable [ L"RADAR_TEST" ] = DATACOLLECT;
  FunctionIndexTable [ L"ECU_FW_CHECK" ] = MCUVER;
  FunctionIndexTable [ L"ECU_FW_UPDATE" ] = FLASHECU;
  FunctionIndexTable [ L"MIX_TEST" ] = MIXTEST;//
  FunctionIndexTable [ L"ATP_MODE" ] = ATPMODE;
 
  FunctionIndexTable [ L"RADAR_SN_WRITE" ] = WID;
  FunctionIndexTable [ L"RADAR_SN_CHECK" ] = RID;

  FunctionIndexTable [ L"DT_G0_0" ] = DT_G0_0;
  FunctionIndexTable [ L"DT_G0_1" ] = DT_G0_1;
  FunctionIndexTable [ L"DT_G0_2" ] = DT_G0_2;
  FunctionIndexTable [ L"DT_G1_0" ] = DT_G1_0;
  FunctionIndexTable [ L"DT_G1_1" ] = DT_G1_1;
  FunctionIndexTable [ L"DT_G1_2" ] = DT_G1_2;
  FunctionIndexTable [ L"DT_G2_0" ] = DT_G2_0;
  FunctionIndexTable [ L"DT_G2_1" ] = DT_G2_1;
  FunctionIndexTable [ L"DT_G2_2" ] = DT_G2_2;
  FunctionIndexTable [ L"ST_EXIT" ] = STEXIT;
}

RadarATPTestDlg::~RadarATPTestDlg( )
{
  delete [ ] pBuffer;
  m_Mes.Exit( );

  for ( int i = 0; i < NO_OF_TEST_PANEL; i++ )
  {//Close Port
    try {
      m_PLC [ i ].Exit( );
      m_AtQuery [ i ].Exit( );
      m_GDM360_1_ActiveCurrent [ i ].Exit( );
    }
    catch ( const std::exception & e ) {
      // Handle the exception
      std::cerr << "Exception while exiting: " << e.what( ) << std::endl;
      // You may decide to return early or take other actions based on the exception
    }
    //m_ESP32[i].Exit();
  }
  //m_fileLog.Close();

  if ( m_ControlTestBuzzelDlg )
  {
    delete m_ControlTestBuzzelDlg;
  }

}

//bool RadarATPTestDlg::SendEmailToAptTeam()
//{
//	bool bError = false;
//	try
//	{
//		CSmtp mail;
//
//#define test_gmail_tls
//#if defined(test_gmail_tls)
//		mail.SetSMTPServer("smtp.gmail.com", 587);
//		mail.SetSecurityType(USE_TLS);
//#elif defined(test_gmail_ssl)
//		mail.SetSMTPServer("smtp.gmail.com", 465);
//		mail.SetSecurityType(USE_SSL);
//#elif defined(test_hotmail_TLS)
//		mail.SetSMTPServer("smtp.live.com", 25);
//		mail.SetSecurityType(USE_TLS);
//#elif defined(test_aol_tls)
//		mail.SetSMTPServer("smtp.aol.com", 587);
//		mail.SetSecurityType(USE_TLS);
//#elif defined(test_yahoo_ssl)
//		mail.SetSMTPServer("plus.smtp.mail.yahoo.com", 465);
//		mail.SetSecurityType(USE_SSL);
//#endif
//
//		mail.SetLogin("chimobien91@gmail.com");
//		mail.SetPassword("ebifabolozbhxucx");
//		mail.SetSenderName("chimobien91");
//		mail.SetSenderMail("chimobien91@gmail.com");
//		mail.SetReplyTo("chimobien91@gmail.com");
//		mail.SetSubject("The message");
//		mail.AddRecipient("Minh.Nguyen@royaltek.com");
//		mail.SetXPriority(XPRIORITY_NORMAL);
//		mail.SetXMailer("The Bat! (v3.02) Professional");
//		mail.AddMsgLine("Hello,");
//		mail.AddMsgLine("");
//		mail.AddMsgLine("...");
//		mail.AddMsgLine("How are you today?");
//		mail.AddMsgLine("");
//		mail.AddMsgLine("Regards");
//		mail.ModMsgLine(5, "regards");
//		mail.DelMsgLine(2);
//		mail.AddMsgLine("User");
//		CStringList filesWithoutCheckSuffix;
//		ListFilesWithoutCheckSuffix(LOG_DIRECTORY, filesWithoutCheckSuffix);
//		//mail.AddAttachment("C:\\Users\\Minh.Nguyen\\Desktop\\WA1_APTmultipleControl\\WA1_LOG\\WA1-ShieldingBox[1]-20230208-111111111111[1].log");
//		POSITION pos = filesWithoutCheckSuffix.GetHeadPosition();
//		while (pos != nullptr)
//		{
//			CString filePath;
//			CString filename = filesWithoutCheckSuffix.GetNext(pos);
//			filePath.Format(_T("%s\\%s"), LOG_DIRECTORY, filename);
//			TCHAR fullPath[MAX_PATH];
//			DWORD result = GetFullPathName(filePath, MAX_PATH, fullPath, nullptr);
//			if (result != 0) {
//				CStringA narrowPath(fullPath);
//				const char* path = narrowPath;
//				mail.AddAttachment(path);
//				bError = true;
//			}
//			else {
//				AfxMessageBox(_T("Error getting full path of file."));
//			}
//		}
//		mail.Send();
//	}
//	catch (ECSmtp e)
//	{
//		std::cout << "Error: " << e.GetErrorText().c_str() << ".\n";
//		bError = true;
//	}
//	if (!bError) {
//		std::cout << "Mail was send successfully.\n";
//		// mark the log files are checked.
//		AddCheckedToEndOfFileNames(LOG_DIRECTORY);
//	}
//	return bError;
//}

void RadarATPTestDlg::ListFilesWithoutCheckSuffix( const CString & folderPath, CStringList & filesWithoutCheckSuffix ) {

  CFileFind finder;
  BOOL bWorking = finder.FindFile( folderPath + _T( "\\*.*" ) );

  while ( bWorking )
  {
    bWorking = finder.FindNextFile( );
    if ( !finder.IsDots( ) && !finder.IsDirectory( ) &&
         finder.GetFileName( ).Right( 7 ).CompareNoCase( _T( "checked" ) ) )
    {
      CString filename = finder.GetFileName( );
      filesWithoutCheckSuffix.AddTail( filename );
    }
  }
}

void RadarATPTestDlg::AddCheckedToEndOfFileNames( const CString & folderPath )
{
  CFileFind finder;
  BOOL bWorking = finder.FindFile( folderPath + _T( "\\*.*" ) );

  while ( bWorking )
  {
    bWorking = finder.FindNextFile( );

    if ( !finder.IsDots( ) && !finder.IsDirectory( ) &&
         finder.GetFileName( ).Right( 7 ).CompareNoCase( _T( "checked" ) ) )
    {
      CString filename = finder.GetFileName( );
      CString newFilename = filename.Left( filename.GetLength( ) - 4 ) + _T( "_checked" );
      CString oldPath = folderPath + _T( "\\" ) + filename;
      CString newPath = folderPath + _T( "\\" ) + newFilename;
      CFile::Rename( oldPath, newPath );
    }
  }
}

void RadarATPTestDlg::DoDataExchange( CDataExchange * pDX )
{
  CDialog::DoDataExchange( pDX );
  // Progress Control
  DDX_Control( pDX, IDC_PROGRESS_TEST, m_pcTestProgress );
  // Static Text
  DDX_Control( pDX, IDC_STATIC_CURRENT_TEST_ITEM, m_stCurrentTestItem );
  DDX_Control( pDX, IDC_STATIC_TEST_PROGRESS, m_stTestProgress );
  DDX_Control( pDX, IDC_STATIC_OPERATING_TIP, m_stOpTip );
  DDX_Control( pDX, IDC_STATIC_TIMER, m_stTimerRst [ 0 ] );
  DDX_Control( pDX, IDC_STATIC_TIMER2, m_stTimerRst [ 1 ] );
  DDX_Control( pDX, IDC_STATIC_TIMER3, m_stTimerRst [ 2 ] );
  DDX_Control( pDX, IDC_STATIC_TIMER4, m_stTimerRst [ 3 ] );
  DDX_Control( pDX, IDC_STATIC_TIMER5, m_stTimerCount );
  DDX_Control( pDX, IDC_STATIC_SERIAL_NUMBER, m_stSN [ 0 ] );
  DDX_Control( pDX, IDC_STATIC_SERIAL_NUMBER2, m_stSN [ 1 ] );
  DDX_Control( pDX, IDC_STATIC_SERIAL_NUMBER3, m_stSN [ 2 ] );
  DDX_Control( pDX, IDC_STATIC_SERIAL_NUMBER4, m_stSN [ 3 ] );

  // ButtonO
  DDX_Control( pDX, IDC_BUTTON_START, m_butStart );
  DDX_Control( pDX, IDC_BUTTON_AUTO_FILL_TEST_DATA, m_butAutoFillSN );
  DDX_Control( pDX, IDC_CHKGS, m_chkGS );
  //	DDX_Control(pDX, IDC_BUTTON_PASS, m_butPass);
  //	DDX_Control(pDX, IDC_BUTTON_FAIL, m_butFail);
  DDX_Control( pDX, IDC_BUTTON2, m_butCheck );

  // ComboBox
  DDX_Control( pDX, IDC_COMBO_AT_COM, m_cbAtComPort [ 0 ] );
  DDX_Control( pDX, IDC_COMBO_AT_COM2, m_cbAtComPort [ 1 ] );
  DDX_Control( pDX, IDC_COMBO_AT_COM3, m_cbAtComPort [ 2 ] );
  DDX_Control( pDX, IDC_COMBO_AT_COM4, m_cbAtComPort [ 3 ] );
  DDX_Control( pDX, IDC_COMBO_METER_COM, m_cbMeterComPort [ 0 ] );
  DDX_Control( pDX, IDC_COMBO_METER_COM2, m_cbMeterComPort [ 1 ] );
  DDX_Control( pDX, IDC_COMBO_METER_COM3, m_cbMeterComPort [ 2 ] );
  DDX_Control( pDX, IDC_COMBO_METER_COM4, m_cbMeterComPort [ 3 ] );
  DDX_Control( pDX, IDC_COMBO_ARDUINO_COM, m_cbArduinoComPort [ 0 ] );
  DDX_Control( pDX, IDC_COMBO_ARDUINO_COM2, m_cbArduinoComPort [ 1 ] );
  DDX_Control( pDX, IDC_COMBO_ARDUINO_COM3, m_cbArduinoComPort [ 2 ] );
  DDX_Control( pDX, IDC_COMBO_ARDUINO_COM4, m_cbArduinoComPort [ 3 ] );
  DDX_Control( pDX, IDC_COMBO_RADAR_COM, m_cbRadarComPort [ 0 ] );
  DDX_Control( pDX, IDC_COMBO_RADAR_COM2, m_cbRadarComPort [ 1 ] );
  DDX_Control( pDX, IDC_COMBO_RADAR_COM3, m_cbRadarComPort [ 2 ] );
  DDX_Control( pDX, IDC_COMBO_RADAR_COM4, m_cbRadarComPort [ 3 ] );

  /*DDX_Control(pDX, IDC_COMBO_ESP_COM, m_cbESPComPort[0]);
  DDX_Control(pDX, IDC_COMBO_ESP_COM2, m_cbESPComPort[1]);
  DDX_Control(pDX, IDC_COMBO_ESP_COM3, m_cbESPComPort[2]);
  DDX_Control(pDX, IDC_COMBO_ESP_COM4, m_cbESPComPort[3]);*/

  DDX_Control( pDX, IDC_COMBO1, m_cbXML );

  // Edit Control
  DDX_Control( pDX, IDC_EDIT_STATION, m_EDStation );
  DDX_Control( pDX, IDC_EDIT_TESTER, m_EDTester );
  DDX_Control( pDX, IDC_EDIT_SERIAL_NUMBER, m_EDSN [ 0 ] );
  DDX_Control( pDX, IDC_EDIT_SERIAL_NUMBER2, m_EDSN [ 1 ] );
  DDX_Control( pDX, IDC_EDIT_SERIAL_NUMBER3, m_EDSN [ 2 ] );
  DDX_Control( pDX, IDC_EDIT_SERIAL_NUMBER4, m_EDSN [ 3 ] );
  DDX_Control( pDX, IDC_EDIT_MES_MESSAGE, m_EDInfo );

  // List Control
  DDX_Control( pDX, IDC_LIST_TEST_ITEMS, m_listctrlTestItems [ 0 ] );
  DDX_Control( pDX, IDC_LIST_TEST_ITEMS2, m_listctrlTestItems [ 1 ] );
  DDX_Control( pDX, IDC_LIST_TEST_ITEMS3, m_listctrlTestItems [ 2 ] );
  DDX_Control( pDX, IDC_LIST_TEST_ITEMS4, m_listctrlTestItems [ 3 ] );
  DDX_Control( pDX, IDC_P1, mLedPass [ 0 ] );
  DDX_Control( pDX, IDC_P2, mLedPass [ 1 ] );
  DDX_Control( pDX, IDC_P3, mLedPass [ 2 ] );
  DDX_Control( pDX, IDC_P4, mLedPass [ 3 ] );
  DDX_Control( pDX, IDC_F1, mLedFail [ 0 ] );
  DDX_Control( pDX, IDC_F2, mLedFail [ 1 ] );
  DDX_Control( pDX, IDC_F3, mLedFail [ 2 ] );
  DDX_Control( pDX, IDC_F4, mLedFail [ 3 ] );
}

BEGIN_MESSAGE_MAP( RadarATPTestDlg, CDialog )
  //ON_MESSAGE(WM_DBG_STRING, OnDbgStringComing)
  //ON_MESSAGE(WM_FWPROG_UART_DATA, OnUartMsgComing)
  ON_WM_CLOSE( )
  ON_WM_PAINT( )
  ON_WM_QUERYDRAGICON( )
  ON_MESSAGE( WM_UPDATE_UI, UpdateUI )
  ON_MESSAGE( WM_UPDATE_CHILD_UI, OnUpdateChildUI )
  ON_MESSAGE( WM_DEVICECHANGE, OnDeviceChange )

  ON_MESSAGE( WM_START_FLASH_TIMER, OnStartFlashTimer )
  ON_MESSAGE( WM_KILL_FLASH_TIMER, OnKillFlashTimer )


  ON_WM_TIMER( )
  ON_BN_CLICKED( IDC_BUTTON_START, &RadarATPTestDlg::OnBnClickedButtonStart )
  ON_BN_CLICKED( IDC_BUTTON_AUTO_FILL_TEST_DATA, &RadarATPTestDlg::OnBnClickedButtonAutoFillData )
  //ON_BN_CLICKED(IDC_CHECK_POWER_BOARD, &RadarATPTestDlg::OnBnClickedCheckPowerBoard)
  //ON_BN_CLICKED(IDC_CHECK_MAIN_BOARD, &RadarATPTestDlg::OnBnClickedCheckMainBoard)
  ON_EN_CHANGE( IDC_EDIT_SERIAL_NUMBER, &RadarATPTestDlg::OnEnChangeEdSerialNumber )
  ON_EN_CHANGE( IDC_EDIT_SERIAL_NUMBER2, &RadarATPTestDlg::OnEnChangeEdSerialNumber2 )
  ON_EN_CHANGE( IDC_EDIT_SERIAL_NUMBER3, &RadarATPTestDlg::OnEnChangeEdSerialNumber3 )
  ON_EN_CHANGE( IDC_EDIT_SERIAL_NUMBER4, &RadarATPTestDlg::OnEnChangeEdSerialNumber4 )
  //ON_BN_CLICKED(IDC_BUTTON_AUTO_DETECT_COM_PORT, &RadarATPTestDlg::OnBnClickedButtonAutoDetectComPort)
  //ON_BN_CLICKED(IDC_BUTTON_PASS, &RadarATPTestDlg::OnBnClickedButtonPass)
  //ON_BN_CLICKED(IDC_BUTTON_FAIL, &RadarATPTestDlg::OnBnClickedButtonFail)
  ON_CBN_SELCHANGE( IDC_COMBO_AT_COM, &RadarATPTestDlg::OnCbnSelchangeComboAtCom )
  ON_CBN_SELCHANGE( IDC_COMBO_AT_COM2, &RadarATPTestDlg::OnCbnSelchangeComboAtCom2 )
  ON_CBN_SELCHANGE( IDC_COMBO_AT_COM3, &RadarATPTestDlg::OnCbnSelchangeComboAtCom3 )
  ON_CBN_SELCHANGE( IDC_COMBO_AT_COM4, &RadarATPTestDlg::OnCbnSelchangeComboAtCom4 )

  ON_CBN_SELCHANGE( IDC_COMBO1, &RadarATPTestDlg::OnCbnSelchangeComboXML )
  ON_BN_CLICKED( IDC_BUTTON_SET_COM, &RadarATPTestDlg::OnBnClickedButtonSetCom )
  ON_COMMAND( ID_FILE_OPENCONFIGFILE, &RadarATPTestDlg::OnMenuClickedOpenConfig )
  ON_COMMAND( ID_FILE_EXIT, &RadarATPTestDlg::OnMenuClickedExit )
  ON_BN_CLICKED( IDC_BUTTON2, &RadarATPTestDlg::OnBnClickedButton2 )
  ON_CBN_SELCHANGE( IDC_COMBO_ARDUINO_COM, &RadarATPTestDlg::OnCbnSelchangeComboArduinoCom )
  ON_CBN_SELCHANGE( IDC_COMBO_ARDUINO_COM2, &RadarATPTestDlg::OnCbnSelchangeComboArduinoCom2 )
  ON_CBN_SELCHANGE( IDC_COMBO_ARDUINO_COM3, &RadarATPTestDlg::OnCbnSelchangeComboArduinoCom3 )
  ON_CBN_SELCHANGE( IDC_COMBO_ARDUINO_COM4, &RadarATPTestDlg::OnCbnSelchangeComboArduinoCom4 )
  ON_CBN_SELCHANGE( IDC_COMBO_METER_COM, &RadarATPTestDlg::OnCbnSelchangeComboMeterCom )
  ON_CBN_SELCHANGE( IDC_COMBO_METER_COM2, &RadarATPTestDlg::OnCbnSelchangeComboMeterCom2 )
  ON_CBN_SELCHANGE( IDC_COMBO_METER_COM3, &RadarATPTestDlg::OnCbnSelchangeComboMeterCom3 )
  ON_CBN_SELCHANGE( IDC_COMBO_METER_COM4, &RadarATPTestDlg::OnCbnSelchangeComboMeterCom4 )


  ON_CBN_SELCHANGE( IDC_COMBO_RADAR_COM, &RadarATPTestDlg::OnCbnSelchangeComboRadarCom1 )
  ON_CBN_SELCHANGE( IDC_COMBO_RADAR_COM2, &RadarATPTestDlg::OnCbnSelchangeComboRadarCom2 )
  ON_CBN_SELCHANGE( IDC_COMBO_RADAR_COM3, &RadarATPTestDlg::OnCbnSelchangeComboRadarCom3 )
  ON_CBN_SELCHANGE( IDC_COMBO_RADAR_COM4, &RadarATPTestDlg::OnCbnSelchangeComboRadarCom4 )



  ON_BN_CLICKED( IDC_P1, &RadarATPTestDlg::OnBnClickedP1 )
  ON_BN_CLICKED( IDC_F1, &RadarATPTestDlg::OnBnClickedF1 )
  ON_BN_CLICKED( IDC_P2, &RadarATPTestDlg::OnBnClickedP2 )
  ON_BN_CLICKED( IDC_F2, &RadarATPTestDlg::OnBnClickedF2 )
  ON_BN_CLICKED( IDC_P3, &RadarATPTestDlg::OnBnClickedP3 )
  ON_BN_CLICKED( IDC_F3, &RadarATPTestDlg::OnBnClickedF3 )
  ON_BN_CLICKED( IDC_P4, &RadarATPTestDlg::OnBnClickedP4 )
  ON_BN_CLICKED( IDC_F4, &RadarATPTestDlg::OnBnClickedF4 )



END_MESSAGE_MAP( )

// RadarATPTestDlg message handlers


BOOL RadarATPTestDlg::OnInitDialog( )
{
  CDialog::OnInitDialog( );
  // Set the icon for this dialog. The framework does this automatically
  // when the application's main window is not a dialog
  SetIcon( m_hIcon, TRUE ); // Set big icon
  SetIcon( m_hIcon, FALSE ); // Set small icon
  //m_menuMain.LoadMenu(IDR_MENU_MAIN);
  //SetMenu(&m_menuMain);
  for ( int i = 0 ; i < 4; i ++ ) {
    //m_startcheck [ i ].EnableWindow( FALSE );
    mLedPass [ i ].EnableWindow( FALSE );
    mLedFail [ i ].EnableWindow( FALSE );
  }

  if ( !Init( ) )
  {
    MessageBox( L"ATP Initial fail!" );
    EndDialog( 0 );
  }

  PrepareImageListForPassAndFail( );
  PrepareTestItemsListCtrl( );
  for ( int i = 0; i < 4; i++ )
  {
    ShowTestItems( i );
  }

  m_EDStation.SetWindowText( L"" );//PCBA_ATP01B
  LoadUISettings( );
  if ( !m_bTest )
  {
    m_EDTester.SetWindowText( L"" );
  }

  for ( int i = 0; i < 4; i++ )
  {
    CFont m_font;

    //�]�w�j�p�� 4
    m_font.CreatePointFont( 8, L"Arial" );
    //���oUI�W������, �éI�sSetFont()
    m_listctrlTestItems [ i ].SetFont( &m_font );
    m_EDSN [ i ].SetWindowText( L"" );;
  }
  //m_EDInfo.SetWindowText(L"");//Clear Message 
  m_stOpTip.SetWindowText( L"" );
  ShowXMLPath( );

  //	m_butPass.EnableWindow(FALSE);
  //	m_butFail.EnableWindow(FALSE);
  m_butCheck.ShowWindow( SW_HIDE );
  m_butAutoFillSN.ShowWindow( SW_HIDE );
  //RepeatTestInit();
  //m_EDTester.SetFocus();
  return TRUE; // return TRUE unless you set the focus to a control
}

// If you add a minimize button to your dialog, you will need the code below
// to draw the icon. For MFC applications using the document/view model,
// this is automatically done for you by the framework.

void RadarATPTestDlg::OnPaint( )
{
  if ( IsIconic( ) )
  {
    CPaintDC dc( this ); // device context for painting

    PostMessage( WM_ICONERASEBKGND, reinterpret_cast< WPARAM >( dc.GetSafeHdc( ) ), 0 );

    // Center icon in client rectangle
    int cxIcon = GetSystemMetrics( SM_CXICON );
    int cyIcon = GetSystemMetrics( SM_CYICON );
    CRect rect;
    GetClientRect( &rect );
    int x = ( rect.Width( ) - cxIcon + 1 ) / 2;
    int y = ( rect.Height( ) - cyIcon + 1 ) / 2;

    // Draw the icon
    dc.DrawIcon( x, y, m_hIcon );
  }
  else
  {
    CDialog::OnPaint( );
  }
}

// The system calls this function to obtain the cursor to display while the user drags
// the minimized window.
HCURSOR RadarATPTestDlg::OnQueryDragIcon( )
{
  return static_cast< HCURSOR >( m_hIcon );
}

BOOL RadarATPTestDlg::Init( )
{
  for ( int i = 0; i < 4; i++ ) {
    m_GDM360_1_Init_Port [ i ] = 0;
    m_PLC_Init_Port [ i ] = 0;
  }
  //m_strHistory.Empty();

  //Function pointer
  CheckRadar [ FLASHRADAR ] = &RadarATPTestDlg::CheckFlashRADAR;
  CheckRadar [ CPUVER ] = &RadarATPTestDlg::CheckCPUVer;
  CheckRadar [ ACTIVECURRENT ] = &RadarATPTestDlg::CheckActiveCurrentRst;
  CheckRadar [ DATACOLLECT ] = &RadarATPTestDlg::CheckDataCollect;





  CheckRadar [ MCUVER ] = &RadarATPTestDlg::CheckMCUVer;


  // LEDCHECK/FALEDCHECK removed


  CheckRadar [ MIXTEST ] = &RadarATPTestDlg::CheckMIXTest;


  // Now, the CheckRadar assignments:
  CheckRadar [ DT_G0_0 ] = &RadarATPTestDlg::CheckDT_G0_0;
  CheckRadar [ DT_G0_1 ] = &RadarATPTestDlg::CheckDT_G0_1;
  CheckRadar [ DT_G0_2 ] = &RadarATPTestDlg::CheckDT_G0_2;

  CheckRadar [ DT_G1_0 ] = &RadarATPTestDlg::CheckDT_G1_0;
  CheckRadar [ DT_G1_1 ] = &RadarATPTestDlg::CheckDT_G1_1;
  CheckRadar [ DT_G1_2 ] = &RadarATPTestDlg::CheckDT_G1_2;

  CheckRadar [ DT_G2_0 ] = &RadarATPTestDlg::CheckDT_G2_0;
  CheckRadar [ DT_G2_1 ] = &RadarATPTestDlg::CheckDT_G2_1;
  CheckRadar [ DT_G2_2 ] = &RadarATPTestDlg::CheckDT_G2_2;


  //CheckRadar[STEXIT] = &RadarATPTestDlg::ExitSTMode;


  CheckRadar [ ECUACTIVECURRENT ] = &RadarATPTestDlg::CheckECUActiveCurrentRst;

  CheckRadar [ WSN ] = &RadarATPTestDlg::CheckWriteECUSNRst;
  CheckRadar [ RSN ] = &RadarATPTestDlg::CheckReadECUSNRst;


  CheckRadar [ WID ] = &RadarATPTestDlg::CheckWriteRADARSNRst;
  CheckRadar [ RID ] = &RadarATPTestDlg::CheckReadRADARSNRst;



  SetTimeOutFlag( FALSE );
  for ( int i = 0; i < 4; i++ )
  {
    m_stTestItem [ i ].vTester.clear( );
  }

  TCHAR   szWModelText [ MAX_PATH ] = { 0 };
  TCHAR NPath [ MAX_PATH + 10 ] = L"";
  int length1, length2;
  GetCurrentDirectory( MAX_PATH, NPath );
  CString defaultXMLfile;
  defaultXMLfile.Format( L"%s\\XML\\8200_ATP.json", NPath );

  GetPrivateProfileString( _T( "COMMON" ), _T( "XML" ), defaultXMLfile, szWModelText, MAX_PATH, strSettingIniPath );

  //�NŪ�쪺XML�ɦWszWModelText�A���g_strXMLFilePath
  g_strXMLFilePath.Format( _T( "%s" ), szWModelText );
  //�p�GŪ����g_strXMLFilePath�o���ɮסA���ERROR
  if ( !ReadConfigFile( g_strXMLFilePath ) )
  {
    AfxMessageBox( L",XML Error!" );
    return FALSE;
  }
  m_Mes.Init( );

  if ( IsFA_UITest( ) == TRUE || IsOSDLTest( ) == TRUE )
  {
    m_EDSN [ 1 ].ShowWindow( SW_HIDE );
    m_EDSN [ 2 ].ShowWindow( SW_HIDE );
    m_EDSN [ 3 ].ShowWindow( SW_HIDE );
    m_stSN [ 1 ].ShowWindow( SW_HIDE );
    m_stSN [ 2 ].ShowWindow( SW_HIDE );
    m_stSN [ 3 ].ShowWindow( SW_HIDE );
    m_cbMeterComPort [ 0 ].ShowWindow( SW_SHOW );
    m_cbMeterComPort [ 1 ].ShowWindow( SW_SHOW );
  }
  else // IsFA_AUTOTest() 
  {
    m_EDSN [ 1 ].ShowWindow( SW_SHOW );
    m_EDSN [ 2 ].ShowWindow( SW_SHOW );
    m_EDSN [ 3 ].ShowWindow( SW_SHOW );
    m_stSN [ 1 ].ShowWindow( SW_SHOW );
    m_stSN [ 2 ].ShowWindow( SW_SHOW );
    m_stSN [ 3 ].ShowWindow( SW_SHOW );

  }

  if ( !InitComPortComboBoxes( ) ) {
    AfxMessageBox( L"Scan and list all COM port fail. Please check this PC." );
    return FALSE;
  }
  InitXMLComboBoxes( );
  SetXMLCombo( g_strXMLFilePath, m_cbXML );
  CWnd * pWnd = GetDlgItem( IDC_COMBO1 );
  if ( pWnd != nullptr )
  {
    pWnd->EnableWindow( TRUE );
  }


  for ( int i = 0; i < 4; i++ )
  {
    LoadPortSettings( i );
    SettingComPort( m_stTestItem [ i ].nATComPort, m_cbAtComPort [ i ] );//��combobox���o�Ucomport���Ʀr
    SettingComPort( m_stTestItem [ i ].nMeterComPort_1, m_cbMeterComPort [ i ] );
    SettingComPort( m_stTestItem [ i ].nPLCComPort, m_cbArduinoComPort [ i ] );
    SettingComPort( m_stTestItem [ i ].nRadarComPort, m_cbRadarComPort [ i ] );

  }
  if ( m_bRADAR_Test )
  {
    m_EDSN [ 1 ].EnableWindow( FALSE );
    m_EDSN [ 2 ].EnableWindow( FALSE );
    m_EDSN [ 3 ].EnableWindow( FALSE );
    m_stSN [ 1 ].EnableWindow( FALSE );
    m_stSN [ 2 ].EnableWindow( FALSE );
    m_stSN [ 3 ].EnableWindow( FALSE );
  }
  PostMessageToUpdateCurrentTestItem( 0, this, L"Ready for test" );
  m_EDTester.SetWindowText( L"1234567" );
  m_EDTester.SetFocus( );
  return TRUE;
}

void RadarATPTestDlg::RADARTestItems( int index )
{
  TEST_ITEM_STRUCT stItemContent;
  std::vector<std::string> strItems = {
        "DT_G0_0", // No L prefix
        "DT_G0_1",
        "DT_G0_2",
        "DT_G1_0",
        "DT_G1_1",
        "DT_G1_2",
        "DT_G2_0",
        "DT_G2_1",
        "DT_G2_2"
  };

  for ( const std::string & strItem : strItems ) {
    CString cstr( strItem.c_str( ) );
    stItemContent.strItem = cstr;
    stItemContent.nIndex = GetFunctionIndex( stItemContent.strItem );
    m_stTestItem [ index ].vTester.push_back( stItemContent );
  }

}




BOOL RadarATPTestDlg::InitGDM360_1( int index )
{
  CString sOut;
  if ( m_stTestItem [ index ].nMeterComPort_1 != 0 )
  {
    if ( m_GDM360_1_ActiveCurrent [ index ].Init( m_stTestItem [ index ].nMeterComPort_1 ) == TRUE )
    {
      m_GDM360_1_ActiveCurrent [ index ].SetMeterNum( ACTIVE_CURRENT_METER );
      m_GDM360_1_ActiveCurrent [ index ].SetRoughRange( CURRENT_MIN, CURRENT_MAX );
      sOut.Format( L"Min= %d, Max=%d", CURRENT_MIN, CURRENT_MAX );
      //MessageBox(sOut);
      return TRUE;
    }
  }
  return FALSE;
}


BOOL RadarATPTestDlg::InitPLC( int nIndex )
{
  if ( m_stTestItem [ nIndex ].nPLCComPort != 0 )
  {
    if ( m_PLC [ nIndex ].Init( m_stTestItem [ nIndex ].nPLCComPort ) == TRUE )
    {
      // MINH ADD FOR SAFE CURRENT�@WHEN�@JUST�@START
      bool safeCurrent = FALSE;
      for ( int i = 0; i < 4; i++ ) {
        safeCurrent = m_PLC [ nIndex ].ArduinoCmd( REQ_ECU_OFF, REQ_ECU_OFF_OK );
        Sleep( 1000 );
        if ( safeCurrent ) {
          break;
        }

      }
      if ( !safeCurrent ) return FALSE;
      PostMessageToUpdateCurrentTestItem( nIndex, this, L"ECU OFF OK" );
      Sleep( 400 );
      return TRUE;
    }
  }
  return FALSE;
}
//Read XML file

template <typename T>
//bool RadarATPTestDlg::ReadJsonValue( const Json::Value & root, const std::string & key, T * value ) {
//  bool test = false;
//  if ( root.isMember( key ) ) {
//
//    if constexpr ( std::is_same_v<T, CString> ) {
//      if ( root [ key ].isString( ) ) {
//        std::string stringValue = root [ key ].asString( );
//        *value = CA2W( stringValue.c_str( ), CP_UTF8 );
//        return true;
//      }
//    }
//    else if constexpr ( std::is_same_v<T, int> ) {
//      if ( root [ key ].isInt( ) ) {
//        *value = root [ key ].asInt( );
//        return true;
//      }
//    }
//    else if constexpr ( std::is_same_v<T, double> ) {
//      if ( root [ key ].isDouble( ) ) {
//        *value = root [ key ].asDouble( );
//        return true;
//      }
//    }
//  }
//
//  CString strMsg;
//  strMsg.Format( L"ReadConfigFile:[%s] error", CA2W( key.c_str( ), CP_UTF8 ) );
//  AfxMessageBox( strMsg );
//  return false;
//}


//template<typename T>
bool RadarATPTestDlg::ReadJsonValue( const Json::Value & root, const std::string & key, T * value ) {
  if ( root.isMember( key ) ) {
    if constexpr ( std::is_same_v<T, CString> ) {
      if ( root [ key ].isString( ) ) {
        std::string stringValue = root [ key ].asString( );
        *value = CA2W( stringValue.c_str( ), CP_UTF8 );
        return true;
      }
    }
    else if constexpr ( std::is_same_v<T, int> ) {
      if ( root [ key ].isInt( ) ) {
        *value = root [ key ].asInt( );
        return true;
      }
    }
    else if constexpr ( std::is_same_v<T, double> ) {
      // Accept both integer and double types from JSON
      if ( root [ key ].isInt( ) || root [ key ].isDouble( ) ) {
        *value = root [ key ].asDouble( );
        return true;
      }
    }
  }
  CString strMsg;
  strMsg.Format( L"ReadConfigFile:[%s] error", CA2W( key.c_str( ), CP_UTF8 ) );
  AfxMessageBox( strMsg );
  return false;
}


BOOL RadarATPTestDlg::ReadConfigFile( const CString & strFileFullPath )
{

  CFile file;
  CString  strMsg, sXML;
  for ( int i = 0; i < 4; i++ ) {
    m_stTestItem [ i ].strModelName.Empty( );
  }
  std::ifstream inputFile( CW2A( strFileFullPath.GetString( ), CP_UTF8 ) );
  if ( !inputFile.is_open( ) )
  {
    sXML.Format( _T( "Can't open config file %s!" ), strFileFullPath );
    AfxMessageBox( sXML );
    return FALSE;
  }
  else {
    std::string fileContent( ( std::istreambuf_iterator<char>( inputFile ) ), std::istreambuf_iterator<char>( ) );

    // �N JSON �r��ѪR�� JSON ��H //https://github.com/open-source-parsers/jsoncpp/wiki
    Json::Value parsedRoot;
    Json::CharReaderBuilder reader;
    std::string parseErrors;

    std::istringstream iss( fileContent );
    Json::parseFromStream( reader, iss, &parsedRoot, &parseErrors );
    TEST_ITEM_STRUCT stItemContent;
    CString sMES;
    CString sKeep_Going;
    CString sSequential, sAutoTest, sDeviceReset, sMesSimulate;
    using ValueVariant = std::variant<int *, double *, CString *>;
    std::map<std::string, ValueVariant> keyVariableMap;
    keyVariableMap [ "ConfigVer" ] = &m_stTestItem [ 0 ].strConfigVer;
    keyVariableMap [ "ModelName" ] = &m_stTestItem [ 0 ].strModelName;
    keyVariableMap [ "LINE" ] = &m_stTestItem [ 0 ].strLine;
    keyVariableMap [ "Keep_Going" ] = &sKeep_Going;
    keyVariableMap [ "Sequential" ] = &sSequential;
    keyVariableMap [ "AutoTestMode" ] = &sAutoTest;
    keyVariableMap [ "DeviceReset" ] = &sDeviceReset;
    keyVariableMap [ "SerialNumberLength" ] = &m_stTestItem [ 0 ].nSerialNumberLength;;
    keyVariableMap [ "MES_SIMULATE" ] = &sMesSimulate;

    keyVariableMap [ "RADAR_VERSION" ] = &m_stTestItem [ 0 ].strCPUVer;





    keyVariableMap [ "RADAR_RFB_VERSION" ] = &m_stTestItem [ 0 ].strRFBversion;
    /*keyVariableMap["RADAR_RRB_VERSION"] = &m_stTestItem[0].strRRBversion;*/
    keyVariableMap [ "INDICATOR_VERSION" ] = &m_stTestItem [ 0 ].strIndicatorVer;
    keyVariableMap [ "MODE" ] = &m_stTestItem [ 0 ].testMode;
    keyVariableMap [ "MCU_VERSION" ] = &m_stTestItem [ 0 ].strMCUVer;
    keyVariableMap [ "CAN_TEST_RESPONSE" ] = &m_stTestItem [ 0 ].strCANTest;
    keyVariableMap [ "ATP_MODE_RESPONSE" ] = &m_stTestItem [ 0 ].strATPMode;
    keyVariableMap [ "RRF_START_RESPONSE" ] = &m_stTestItem [ 0 ].strRRFMode;
    keyVariableMap [ "ECU_SN_WRITE_RESPONSE" ] = &m_stTestItem [ 0 ].strECUSNWrite;
    keyVariableMap [ "RADAR_SN_WRITE_RESPONSE" ] = &m_stTestItem [ 0 ].strRADARSNWrite;
    keyVariableMap [ "MIX_TEST_RESPONSE" ] = &m_stTestItem [ 0 ].strMIXTest;
    keyVariableMap [ "CONFIGFILE_VERSION" ] = &m_stTestItem [ 0 ].strConfigfileVer;
    keyVariableMap [ "MCU_FW_PATH" ] = &m_stTestItem [ 0 ].strMCUFilePath;
    keyVariableMap [ "RADAR_FW_PATH" ] = &m_stTestItem [ 0 ].strRADARFilePath;
    // int 
    keyVariableMap [ "TEST_ITEM_NUM" ] = &m_stTestItem [ 0 ].nNum;
    keyVariableMap [ "GPIOA_HI_MAX" ] = &m_stTestItem [ 0 ].gpioA_HI_MAX;
    keyVariableMap [ "GPIOA_HI_MIN" ] = &m_stTestItem [ 0 ].gpioA_HI_MIN;
    keyVariableMap [ "GPIOA_LO_MAX" ] = &m_stTestItem [ 0 ].gpioA_LO_MAX;
    keyVariableMap [ "GPIOA_LO_MIN" ] = &m_stTestItem [ 0 ].gpioA_LO_MIN;
    keyVariableMap [ "SERIAL_NUMBER_LENGTH" ] = &m_stTestItem [ 0 ].nSerialNumberLength;
    keyVariableMap [ "SUSPEND_TESTDONE" ] = &g_iSuspendTestDone;
    keyVariableMap [ "CHECK_CONNECT" ] = &g_iCheckConnect;

    // double 
    keyVariableMap [ "ECU_ACTIVE_CURRENT_MAX" ] = &m_stTestItem [ 0 ].dECU_Acive_current_max;
    keyVariableMap [ "ECU_ACTIVE_CURRENT_MIN" ] = &m_stTestItem [ 0 ].dECU_Acive_current_min;
    keyVariableMap [ "ACTIVE_CURRENT_MAX" ] = &m_stTestItem [ 0 ].dAcive_current_max;
    keyVariableMap [ "ACTIVE_CURRENT_MIN" ] = &m_stTestItem [ 0 ].dAcive_current_min;

    keyVariableMap [ "RADAR_1_CALIBRATION" ] = &m_stTestItem [ 0 ].radar_Calibration [ 0 ];
    keyVariableMap [ "RADAR_2_CALIBRATION" ] = &m_stTestItem [ 0 ].radar_Calibration [ 1 ];
    keyVariableMap [ "RADAR_3_CALIBRATION" ] = &m_stTestItem [ 0 ].radar_Calibration [ 2 ];
    keyVariableMap [ "RADAR_4_CALIBRATION" ] = &m_stTestItem [ 0 ].radar_Calibration [ 3 ];
    keyVariableMap [ "RADAR_TYPE" ] = &m_stTestItem [ 0 ].strRadarType;
    keyVariableMap [ "SET_RETEST" ] = &m_stTestItem [ 0 ].iRestestTime;



    for ( const auto & entry : keyVariableMap ) {
      const std::string & s_key = entry.first;
      auto & valueVariant = entry.second;
      std::visit( [ & ] ( auto && value ) {

        if ( !ReadJsonValue( parsedRoot, s_key, value ) ) {
          return FALSE;
        }
        else return TRUE;
                  }, valueVariant );
    }

    std::vector<std::string> keyVector = { "RANGE", "POWER", "ANGLE" };
    std::string thekeyWord;
    std::string radarType;
    // Determine radar type (MRR or SRR)
    if ( m_stTestItem [ 0 ].strRadarType == "MRR" ) {
      radarType = "MRR";
    }
    else {
      radarType = "SRR";
    }





    int radar = 0;
    for ( const auto & key : keyVector ) {
      // Corresponds to radar_G0_min/max
      thekeyWord = "RADAR_" + key + "_" + radarType + "_G0_MIN";
      keyVariableMap [ thekeyWord ] = &m_stTestItem [ 0 ].radar_G0_min [ radar ];
      thekeyWord = "RADAR_" + key + "_" + radarType + "_G0_MAX";
      keyVariableMap [ thekeyWord ] = &m_stTestItem [ 0 ].radar_G0_max [ radar ];

      // Corresponds to radar_G1_min/max
      thekeyWord = "RADAR_" + key + "_" + radarType + "_G1_MIN";
      keyVariableMap [ thekeyWord ] = &m_stTestItem [ 0 ].radar_G1_min [ radar ];
      thekeyWord = "RADAR_" + key + "_" + radarType + "_G1_MAX";
      keyVariableMap [ thekeyWord ] = &m_stTestItem [ 0 ].radar_G1_max [ radar ];

      // Corresponds to radar_G2_min/max
      thekeyWord = "RADAR_" + key + "_" + radarType + "_G2_MIN";
      keyVariableMap [ thekeyWord ] = &m_stTestItem [ 0 ].radar_G2_min [ radar ];
      thekeyWord = "RADAR_" + key + "_" + radarType + "_G2_MAX";
      keyVariableMap [ thekeyWord ] = &m_stTestItem [ 0 ].radar_G2_max [ radar ];
      radar++;
    }


    for ( const auto & entry : keyVariableMap ) {
      const std::string & s_key = entry.first;
      auto & valueVariant = entry.second;
      std::visit( [ & ] ( auto && value ) {

        if ( !ReadJsonValue( parsedRoot, s_key, value ) ) {
          return FALSE;
        }
        else return TRUE;
                  }, valueVariant );
    }

    m_bKeep_Going = ( sKeep_Going == L"Y" ) ? TRUE : FALSE;
    m_bSequential = ( sSequential == L"Y" ) ? TRUE : FALSE;
    m_bDeviceReset = ( sDeviceReset == L"Y" ) ? TRUE : FALSE;
    m_bMES = ( sMesSimulate == L"Y" ) ? TRUE : FALSE;
    if ( sAutoTest == L"Y" )
    {
      strMsg.Format( L"AutoTest %d", TEST_STOP_TIME );
      m_bTest = TRUE;
      m_butStart.SetWindowTextW( strMsg );
    }
    else
    {
      m_bTest = FALSE;
    }

    for ( int i = 0; i < m_stTestItem [ 0 ].nNum; i++ )
    {
      stItemContent.Clear( );
      std::string key = "TEST_ITEM_" + std::to_string( i );
      if ( !ReadJsonValue( parsedRoot, key, &stItemContent.strItem ) ) {
        return FALSE;
      }
      stItemContent.nIndex = GetFunctionIndex( stItemContent.strItem );
      if ( stItemContent.nIndex == 0 )
      {
        strMsg.Format( L"Test Item[%d]%s error", stItemContent.nIndex, stItemContent.strItem );
        AfxMessageBox( strMsg );
        return FALSE;
      }
      m_stTestItem [ 0 ].vTester.push_back( stItemContent );
      if ( stItemContent.strItem == "RADAR_TEST" )
      {
        m_bRADAR_Test = TRUE;
        m_iRADAR_item_ID [ 0 ] = i - 1;
        RADARTestItems( 0 );
      }
    }

    /**********ST_Link_SN***************************************************/
    for ( int i = 0; i < 4; ++i ) {
      std::string mykey = "ST_Link_SN" + std::to_string( i );
      if ( !ReadJsonValue( parsedRoot, mykey, &m_stTestItem [ i ].nSTSN ) ) {
        return FALSE;
      }
      m_sSTSN [ i ] = m_stTestItem [ i ].nSTSN;
    }
    m_stTestItem [ 3 ] = m_stTestItem [ 2 ] = m_stTestItem [ 1 ] = m_stTestItem [ 0 ];
    m_AtQuery [ 3 ] = m_AtQuery [ 2 ] = m_AtQuery [ 1 ] = m_AtQuery [ 0 ];
    m_stTestItem [ 3 ].vTester = m_stTestItem [ 2 ].vTester = m_stTestItem [ 1 ].vTester = m_stTestItem [ 0 ].vTester;
    for ( int i = 0; i < 4; i++ )
    {
      m_AtQuery [ i ].index = i;
      m_PLC [ i ].index = i;
    }
    return TRUE;

  }


}




void RadarATPTestDlg::OnBnClickedButtonStart( ) //20210713-Richard: Entry for test all items.
{



  ForseToEndDSlite endDSlite;
  //make sure the previous seseason already is clean. 
  std::wstring processName = L"FlashPythonSubprocess.exe";
  endDSlite.terminateProcessesByName( processName );
  processName = L"DSlite0.exe";
  endDSlite.terminateProcessesByName( processName );
  processName = L"DSlite1.exe";
  endDSlite.terminateProcessesByName( processName );
  processName = L"DSlite2.exe";
  endDSlite.terminateProcessesByName( processName );
  processName = L"DSlite3.exe";
  endDSlite.terminateProcessesByName( processName );
  BOOL bChkSNrst = TRUE;
  strEMP = L"";
  CString strStation;
  string str;
  CString cStr;
  //���oTester���strEMP
  m_EDTester.GetWindowText( strEMP );
  //���oStationName���strStation
  m_EDStation.GetWindowText( strStation );
  //AfxMessageBox(_T("�п�J�u�@���W��"));
  //Check if the Station Name if empty
  if ( strStation.IsEmpty( ) )
  {

    AfxMessageBox( L"請輸入工作站名稱" );
    m_EDStation.SetFocus( );
    bChkSNrst = FALSE;
    return;
  }
  //Check if the Tester Name is empty
  if ( strEMP.IsEmpty( ) )
  {

    AfxMessageBox( L"Enter tester account " );
    // AfxMessageBox( L"請輸入測試人員帳號");
    m_EDTester.SetFocus( );
    bChkSNrst = FALSE;
    return;
  }

  for ( int i = 0; i < 4; i++ )
  {

    m_EDSN [ i ].GetWindowText( m_strSerialNumber [ i ] );
    m_strRetestCount [ i ] = { L"0" };
    m_bRepeatTest [ i ] = FALSE;

  }




  if ( m_bTest )
  {
    CString sOut;
    sOut.Format( L"%d(/%d)", m_iTestCounter, TEST_STOP_TIME );
    m_butStart.SetWindowTextW( sOut );
    if ( m_EDSN [ 0 ].IsWindowVisible( ) && m_stTestItem [ 0 ].nATComPort != 0 && m_stTestItem [ 0 ].nPLCComPort != 0 )
    {
      m_strSerialNumber [ 0 ] = L"11111111111111";
    }
    if ( m_EDSN [ 1 ].IsWindowVisible( ) && m_stTestItem [ 1 ].nATComPort != 0 && m_stTestItem [ 1 ].nPLCComPort != 0 )
    {
      m_strSerialNumber [ 1 ] = L"22222222222222";
    }
    if ( m_EDSN [ 2 ].IsWindowVisible( ) && m_stTestItem [ 2 ].nATComPort != 0 && m_stTestItem [ 2 ].nPLCComPort != 0 )
    {
      m_strSerialNumber [ 2 ] = L"33333333333333";
    }
    if ( m_EDSN [ 3 ].IsWindowVisible( ) && m_stTestItem [ 3 ].nATComPort != 0 && m_stTestItem [ 3 ].nPLCComPort != 0 )
    {
      m_strSerialNumber [ 3 ] = L"44444444444444";
    }
    m_chkGS.SetCheck( BST_CHECKED );
    //m_bSequential = TRUE;
  }
  //If there is no seial number for 1~4 then ask the Tester to input the serial no.
  if ( m_strSerialNumber [ 0 ].IsEmpty( ) && m_strSerialNumber [ 1 ].IsEmpty( ) && m_strSerialNumber [ 2 ].IsEmpty( ) && m_strSerialNumber [ 3 ].IsEmpty( ) )
  {
    AfxMessageBox( _T( "Serial Number is dupplicated" ) );
    m_EDSN [ 0 ].SetFocus( );
    bChkSNrst = FALSE;
  }
  //Check if the serial no length < BAR_CODE_LENGTH_MIN then output �Ǹ����פ����T
  for ( int i = 0; i < 4; i++ )
  {//m_stTestItem[0].nSerialNumberLength
    if ( m_stTestItem [ i ].nATComPort != 0 && m_stTestItem [ i ].nPLCComPort != 0 )
    {
      if ( !m_strSerialNumber [ i ].IsEmpty( ) && m_strSerialNumber [ i ].GetLength( ) < m_stTestItem [ 0 ].nSerialNumberLength )
      {
        CString sOut;

        sOut.Format( _T( "%d(ER) ComPort" ), i, m_strSerialNumber [ i ].GetLength( ) );
        AfxMessageBox( sOut );
        m_EDSN [ i ].SetSel( m_strSerialNumber [ i ].GetLength( ) );
        bChkSNrst = FALSE;
      }
    }
  }





  for ( int i = 0; i < 4; i++ )
  {
    if ( m_stTestItem [ i ].nATComPort != 0 && m_stTestItem [ i ].nPLCComPort != 0 && !m_strSerialNumber [ i ].IsEmpty( ) )
    {
      for ( int j = 0; j < 4; j++ )
      {
        if ( i != j )
        {
          if ( m_stTestItem [ j ].nATComPort != 0 && m_stTestItem [ j ].nPLCComPort != 0 && !m_strSerialNumber [ j ].IsEmpty( ) )
          {
            if ( m_strSerialNumber [ i ] == m_strSerialNumber [ j ] )
            {
              AfxMessageBox( _T( "Dupplicated SN" ) );
              m_EDSN [ i ].SetSel( m_strSerialNumber [ i ].GetLength( ) );
              bChkSNrst = FALSE;
              break;
            }
          }
        }
      }
      if ( !bChkSNrst )
        break;
    }
  }
  // Check MES command1
  TCHAR * wszAA = NULL;
  size_t newsizew = ( strEMP.GetLength( ) + 1 ) * 2;
  wcscpy_s( m_pwchEmployee.get( ), newsizew, strEMP );
  newsizew = ( strStation.GetLength( ) + 1 ) * 2;
  wcscpy_s( m_pwchStation.get( ), newsizew, strStation );

  if ( m_chkGS.GetCheck( ) == BST_UNCHECKED )
  {
    if ( m_Mes.CheckEmpNO( m_pwchEmployee.get( ), m_pwchStation.get( ), &wszAA ) == ACK_NG )
    {
      m_stTimerRst [ 0 ].SetText( L"FAIL" ).SetFontSize( 14 ).SetTextColor( RED ).SetFontBold( true );
      CString strNG;
      strNG.Format( L"Emp NG :%s", wszAA );
      PostMessageToUpdateHistory( 0, this, strNG );
      AfxMessageBox( _T( "CheckEmpNO ACK_NG." ) );
      bChkSNrst = FALSE;
    }
  }
  if ( bChkSNrst )
  {
    //RepeatTestStart();
    m_butStart.EnableWindow( FALSE );
    for ( int i = 0; i < 4; i++ ) {

      m_cbAtComPort [ i ].EnableWindow( FALSE );
      m_cbMeterComPort [ i ].EnableWindow( FALSE );
      m_cbArduinoComPort [ i ].EnableWindow( FALSE );
      m_cbRadarComPort [ i ].EnableWindow( FALSE );
    }


    m_stCurrentTestItem.SetText( L"" );
    m_stTestProgress.SetText( L"" );
    m_pcTestProgress.SetPos( 0 );
    m_strHistory.Empty( );
    m_EDInfo.SetWindowText( L"" );
    SetTimeOutFlag( FALSE );//m_bfTimeOutFlag = FALSE;
    m_stTimerCount.SetText( L"0" ).SetFontSize( 14 ).SetTextColor( LIGHTGREEN ).SetFontBold( true );
    m_bThroughputTest [ 0 ] = FALSE;
    m_bThroughputTest [ 1 ] = FALSE;
    m_bThroughputTest [ 2 ] = FALSE;
    m_bThroughputTest [ 3 ] = FALSE;
    for ( int i = 0; i < 4; i++ )
    {
      m_strRegDriverName [ i ] = L"";//20200930 Denny add
      m_stTimerRst [ i ].SetText( L"" );
      m_bFinalResult [ i ] = FALSE;
      m_bTestEnd [ i ] = FALSE;
      SetStatusIndex( i, -1 );//m_nStatusIndex = 0;
      for ( auto & it : m_bItemResult [ i ] )
      {
        it = TRUE;
      }
      m_listctrlTestItems [ i ].DeleteColumn( 0 );
      m_listctrlTestItems [ i ].InsertColumn( 0, m_strSerialNumber [ i ], 0, 155 );
      ShowTestItems( i );
      //if (!m_strSerialNumber[i].IsEmpty())
      //{

      //}
    }
    StartCycleTimeCounter( );
    for ( int i = 0; i < 4; i++ ) // minh changed 4 to 1 , remember to back.
    {
      if ( !m_strSerialNumber [ i ].IsEmpty( ) )
      {
        DoTestInit( i, this );//�I�s m_tpWorkerThreadPool.Run(ThreadDoTestInit, (LPVOID)pMain, nIndex, Low);
      }
    }
  }
}




void RadarATPTestDlg::ClearAllData( int nIndex )
{
  for ( int i = 0; i < 4; i++ ) {
    m_bFinalResult [ i ] = FALSE;
    m_bTestEnd [ i ] = FALSE;
  }
  m_EDSN [ nIndex ].SetWindowText( L"" );
  for ( auto & it : m_stTestItem [ 0 ].vTester ) {
    it.dValue = 0;
    it.bResult = TRUE;
    it.str.Empty( );
  }
  for ( auto & it : m_stTestItem [ 1 ].vTester ) {
    it.dValue = 0;
    it.bResult = TRUE;
    it.str.Empty( );
  }
  for ( auto & it : m_stTestItem [ 2 ].vTester ) {
    it.dValue = 0;
    it.bResult = TRUE;
    it.str.Empty( );
  }
  for ( auto & it : m_stTestItem [ 3 ].vTester ) {
    it.dValue = 0;
    it.bResult = TRUE;
    it.str.Empty( );
  }
  KillTimer( TIMER_COUNT );
  for ( int i = 0; i < 4; i++ )
  {
    SetStatusIndex( i, 0 );//m_nStatusIndex = 0;
  }
  m_iTimeOut = DEFAULT_TIME;
  for ( auto & it : m_bfClick ) {
    it = I_INI;
  }
  SetTimeOutFlag( FALSE );//m_bfTimeOutFlag = FALSE;

  for ( int i = 0; i < 4; i++ )
  {
    m_stTimerRst [ i ].SetText( L"" );
    for ( auto & it : m_bItemResult [ i ] ) {
      it = TRUE;
    }
  }
  m_stTimerCount.SetText( L"" );
  //m_strHistory.Empty();//Here will clean the history 
  m_stCurrentTestItem.SetText( L"" );
  m_stTestProgress.SetText( L"" );
  m_pcTestProgress.SetPos( 0 );
}






void RadarATPTestDlg::CheckFlashRADAR( int nIndex, RadarATPTestDlg * pMain )
{


  SetTimer( FLASHRADAR_TIMER1 + nIndex, 150000, nullptr );

  pMain->m_tpWorkerThreadPool.Run( ThreadCheckFlashRADAR, ( LPVOID ) pMain, nIndex, Low );

}


bool RadarATPTestDlg::EnterBootloaderMode( int nIndex )
{
  CString sOut;
  BOOL bResult = FALSE;

  // Step 1: Press RESET button (set HIGH)
  if ( m_PLC [ nIndex ].ArduinoCmd( REQ_RESET_HIGH, REQ_RESET_HIGH_OK ) == TRUE ) {
    sOut.Format( _T( "RESET button pressed (HIGH)" ) );
    PostMessageToUpdateHistory( nIndex, this, sOut );
    //Sleep( 100 );

    // Step 2: Press BOOT button (set HIGH) - both buttons now pressed and held
    if ( m_PLC [ nIndex ].ArduinoCmd( REQ_BOOT_HIGH, REQ_BOOT_HIGH_OK ) == TRUE ) {
      sOut.Format( _T( "BOOT button pressed (HIGH) - Both buttons held" ) );
      PostMessageToUpdateHistory( nIndex, this, sOut );
      Sleep( 1000 ); // Hold both buttons

      // Step 3: Release RESET button (set LOW)
      if ( m_PLC [ nIndex ].ArduinoCmd( REQ_RESET_LOW, REQ_RESET_LOW_OK ) == TRUE ) {
        sOut.Format( _T( "RESET button released (LOW)" ) );
        PostMessageToUpdateHistory( nIndex, this, sOut );
        Sleep( 1000 );

        // Step 4: Release BOOT button (set LOW)
        if ( m_PLC [ nIndex ].ArduinoCmd( REQ_BOOT_LOW, REQ_BOOT_LOW_OK ) == TRUE ) {
          sOut.Format( _T( "BOOT button released (LOW)" ) );
          PostMessageToUpdateHistory( nIndex, this, sOut );
          Sleep( 1000 );

          sOut.Format( _T( "Successfully entered firmware download mode" ) );
          PostMessageToUpdateHistory( nIndex, this, sOut );
          bResult = TRUE;
        }
        else {
          sOut.Format( _T( "Failed to release BOOT button" ) );
          PostMessageToUpdateHistory( nIndex, this, sOut );
        }
      }
      else {
        sOut.Format( _T( "Failed to release RESET button" ) );
        PostMessageToUpdateHistory( nIndex, this, sOut );
      }
    }
    else {
      sOut.Format( _T( "Failed to press BOOT button" ) );
      PostMessageToUpdateHistory( nIndex, this, sOut );
    }
  }
  else {
    sOut.Format( _T( "Failed to press RESET button" ) );
    PostMessageToUpdateHistory( nIndex, this, sOut );
  }

  if ( !bResult ) {
    sOut.Format( _T( "Failed to enter firmware download mode" ) );
    PostMessageToUpdateHistory( nIndex, this, sOut );
  }

  return bResult;
}





bool RadarATPTestDlg::doReboot( int nIndex )
{
  bool bResult;
  CString sOut;
  int retryTime = 3;
  for ( int i = 0; i < retryTime; i++ ) {
    bResult = m_PLC [ nIndex ].RequestBootMode( REQ_BOOT_MODE, REQ_BOOT_MODE_OK );
    if ( !bResult )//Set Arduino Boot Mode
    {
      sOut.Format( L"Arduino REQ_BOOT_MODE fail, please check relay" );
      PostMessageToUpdateHistory( nIndex, this, sOut );
      Sleep( 3000 );

    }
    else
    {
      sOut.Format( L"Arduino REQ_BOOT_MODE OK" );
      PostMessageToUpdateHistory( nIndex, this, sOut );

    }
  }
  return bResult;
}






DWORD WINAPI ThreadCheckFlashRADAR( LPVOID lParam )
{
  UserPoolData * poolData = ( UserPoolData * ) lParam;
  RadarATPTestDlg * pMain = ( RadarATPTestDlg * ) poolData->pData;
  int nIndex = poolData->nIndex;
  CString sOut;
  BOOL bResult = FALSE;
  int nBootRetryCount = 2;
  int nFlashRetryCount = 2;

  sOut.Format( L"Starting RADAR firmware update process..." );
  pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );

  while ( nFlashRetryCount > 0 && nBootRetryCount > 0 )
  {

    pMain->PostMessage( WM_START_FLASH_TIMER, ( WPARAM ) nIndex, 0 );

    // Step 1: Enter Boot Mode
    sOut.Format( L"Attempting to enter boot mode... (Boot retry: %d, Flash retry: %d)",
                 nBootRetryCount, nFlashRetryCount );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );

    if ( !pMain->EnterBootloaderMode( nIndex ) )
    {
      sOut.Format( L"(Er) Failed to enter boot mode, retry count remaining: %d", nBootRetryCount - 1 );
      pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
      nBootRetryCount--;
      Sleep( 1000 );
      continue;
    }

    // Boot mode entered successfully
    sOut.Format( L"Boot mode entered successfully" );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
    Sleep( 1000 );

    // Step 2: Flash RADAR firmware
    try
    {
      sOut.Format( L"Starting firmware flash process..." );
      pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );

      if ( pMain->FlashRADAR( nIndex ) )
      {
        pMain->PostMessage( WM_KILL_FLASH_TIMER, ( WPARAM ) nIndex, 0 );
        // Flash successful
        sOut.Format( L"RADAR firmware update completed successfully!" );
        pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
        bResult = TRUE;

        // Reset Arduino and exit boot mode
        pMain->ResetArduino( nIndex );
        Sleep( 4000 );
        break;
      }
      else
      {
        // Flash failed
        sOut.Format( L"(Er) RADAR FW download failed, retry count remaining: %d", nFlashRetryCount - 1 );
        pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
        nFlashRetryCount--;
        pMain->PostMessage( WM_KILL_FLASH_TIMER, ( WPARAM ) nIndex, 0 );
        // Reset without entering ATP mode and retry
        pMain->ResetArduinoNoEnterATPmode( nIndex );
        Sleep( 5000 );
      }
    }
    catch ( const std::exception & ex )
    {
      sOut.Format( L"(Er) Exception during flash: %S", ex.what( ) );
      pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
      bResult = FALSE;
      break;
    }
    catch ( ... )
    {
      sOut.Format( L"(Er) Unknown exception during flash process" );
      pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
      bResult = FALSE;
      break;
    }
  }

  // Final result
  if ( !bResult )
  {
    if ( nFlashRetryCount <= 0 )
    {
      sOut.Format( L"(Er) RADAR firmware update FAILED - Flash retry limit reached" );
    }
    else if ( nBootRetryCount <= 0 )
    {
      sOut.Format( L"(Er) RADAR firmware update FAILED - Boot mode entry retry limit reached" );
    }
    else
    {
      sOut.Format( L"(Er) RADAR firmware update FAILED - Unexpected error" );
    }
    pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
  }

  // Prepare result data
  DataToPass * pData = new DataToPass;
  pData->strValue = bResult ? L"PASS" : L"FAIL";
  pData->bValue = bResult;
  pData->strResult = L"N/A";
  pData->testItemIndex = FLASHRADAR;
  pData->errorCode = RADAR_FW_UPDATE_ERROR;

  // Post message to UI
  if ( pMain->PostMessage( WM_UPDATE_UI, nIndex, reinterpret_cast< LPARAM >( pData ) ) != 1 )
  {
    delete pData;
    pData = nullptr;
  }

  return 0;
}



bool RadarATPTestDlg::ConvertStringToArray( CString * theArray, int arraySize, CString & theString ) {
  bool bResult = false;
  // Tokenize the input string
  int start = 0;
  int count = 0;
  CString token = theString.Tokenize( L" ", start );

  // Iterate through tokens and store them in theArray
  while ( !token.IsEmpty( ) && count < arraySize ) {
    if ( token != _T( "0" ) && token != _T( "1" ) ) {
      bResult = false;
      break;
    }
    theArray [ count++ ] = token;
    token = theString.Tokenize( L" ", start );
  }

  // Check if exactly arraySize valid tokens were found
  if ( count == arraySize ) {
    bResult = true;
  }
  else {
    bResult = false;
  }

  return bResult;
}

double RadarATPTestDlg::readCurrentFromINA266( int nIndex )
{
  return 0;
}





void RadarATPTestDlg::ThreadResetDevice( int  nIndex )
{

  CString sOut;
  int retrycount = TEST_TIMES;
  CString * psATP = new CString( );

  PostMessageToUpdateHistory( nIndex, this, L"Reset the device" );
  if ( m_PLC [ nIndex ].ArduinoCmd( REQ_JIG_OFF, REQ_JIG_OFF_OK ) == FALSE )
  {
    sOut.Format( L"Arduino JIG OFF fail, please check relay" );
    PostMessageToUpdateHistory( nIndex, this, sOut );
  }
  else
  {
    sOut.Format( L"Arduino JIG OFF OK" );
    PostMessageToUpdateHistory( nIndex, this, sOut );
  }
  Sleep( 1000 );
  if ( m_PLC [ nIndex ].ArduinoCmd( REQ_ECU_OFF, REQ_ECU_OFF_OK ) == FALSE )//Set Arduino Reset Mode
//if (pMain->m_PLC[nIndex].ArduinoCmd(FACTORY_PLC_CMD_POWER_OFF, FACTORY_PLC_CMD_POWER_OFF_OK) == FALSE)//Set Arduino Reset Mode
  {
    sOut.Format( L"Arduino ECU_OFF fail, please check relay" );
    PostMessageToUpdateHistory( nIndex, this, sOut );
  }
  else
  {
    sOut.Format( L"Arduino ECU_OFF OK" );
    //strErrorMessage.Format(L"Arduino JIG ON command OK");
    PostMessageToUpdateHistory( nIndex, this, sOut );
  }
  Sleep( 1000 );
  //Sleep(5000);
  PostMessageToUpdateCurrentTestItem( nIndex, this, L"Arduino JIG ON" );
  if ( m_PLC [ nIndex ].ArduinoCmd( REQ_JIG_ON, REQ_JIG_ON_OK ) == FALSE )//Set Arduino JIG ON Mode
  {
    sOut.Format( L"Arduino JIG_ON fail, please check relay" );
    PostMessageToUpdateHistory( nIndex, this, sOut );
  }
  else
  {
    sOut.Format( L"Arduino JIG_ON OK" );
    PostMessageToUpdateHistory( nIndex, this, sOut );
  }
  Sleep( 1000 );
  PostMessageToUpdateCurrentTestItem( nIndex, this, L"Arduino ECU ON" );
  if ( m_PLC [ nIndex ].ArduinoCmd( REQ_ECU_ON, REQ_ECU_ON_OK ) == FALSE )//Set Arduino ECU ON Mode
  {
    sOut.Format( L"Arduino ECU_ON fail, please check relay" );
    PostMessageToUpdateHistory( nIndex, this, sOut );
  }
  else
  {
    sOut.Format( L"Arduino ECU_ON OK" );
    PostMessageToUpdateHistory( nIndex, this, sOut );
  }
  Sleep( MY_RESET_SYSTEM_SEND_WAIT );
  //Set to the ATP Mode
  do
  {
    sOut.Format( _T( "Send %s to ECU" ), ATP_MODE_CMD );
    PostMessageToUpdateHistory( nIndex, this, sOut );//Send to History
    m_bItemResult [ nIndex ][ ATPMODE ] = m_AtQuery [ nIndex ].ResponseMode( ATP_MODE_CMD, ATP_MODE_RESPONSE, m_stTestItem [ nIndex ].strATPMode, NULL, *psATP );

    retrycount--;
    if ( !m_bItemResult [ nIndex ][ ATPMODE ] )
    {
      if ( m_bDeviceReset )
      {
        sOut.Format( _T( "Receive %s from ECU, ATP retry" ), *psATP );
      }
      else
      {
        sOut.Format( _T( "Receive %s from ECU, Keep waiting" ), *psATP );
      }
      PostMessageToUpdateHistory( nIndex, this, sOut );
    }
    else
    {
      sOut.Format( _T( "Receive %s from ECU, ATP Restart OK" ), *psATP );
      PostMessageToUpdateHistory( nIndex, this, sOut );
    }
  } while ( !m_bItemResult [ nIndex ][ ATPMODE ] && retrycount > 0 );
  delete psATP;

}



void RadarATPTestDlg::ThreadRePowerRadar( int nIndex )
{

  CString sOut;

  PostMessageToUpdateHistory( nIndex, this, L"Power off the radar" );
  if ( m_AtQuery [ nIndex ].SendRadarPowerCtrlCmd( RADAR_POWER_MS_OFF ) == FALSE )
  {
    sOut.Format( L"Power off the radar NG" );
  }
  else
  {
    sOut.Format( L"Power off the radar OK" );
  }
  PostMessageToUpdateHistory( nIndex, this, sOut );

  PostMessageToUpdateHistory( nIndex, this, L"Power on the radar" );
  if ( m_AtQuery [ nIndex ].SendRadarPowerCtrlCmd( RADAR_POWER_MS_ON ) == FALSE )
  {
    sOut.Format( L"Power on the radar NG" );
  }
  else
  {
    sOut.Format( L"Power on the radar OK" );
  }
  PostMessageToUpdateHistory( nIndex, this, sOut );
}





DWORD WINAPI ThreadCheckCPUVer( LPVOID lParam )
{
  UserPoolData * poolData = ( UserPoolData * ) lParam;
  RadarATPTestDlg * pMain = ( RadarATPTestDlg * ) poolData->pData;
  int nIndex = poolData->nIndex;
  CString str_checkRadarVersion;
  BOOL bResult = FALSE;
  CString extractedNumber;
  CString detectedErrorMessageFromECU;
  CString sOut, strCPUVersion;
  CString strCommand, strResponse;

  int iRetryCount = TEST_TIMES;

  // Select command based on radar type
  if ( pMain->m_stTestItem [ 0 ].strRadarType == L"SRR" ) {
    strCommand = SRR_READ_VER_CMD;
    strResponse = SRR_READ_VER_CMD_RESPONSE;
    sOut.Format( L"Radar type: SRR" );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
  }
  else if ( pMain->m_stTestItem [ 0 ].strRadarType == L"MRR" ) {
    strCommand = MRR_READ_VER_CMD;
    strResponse = MRR_READ_VER_CMD_RESPONSE;
    sOut.Format( L"Radar type: MRR" );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
  }
  else {
    sOut.Format( L"(Er) Unknown radar type: %s", pMain->m_stTestItem [ 0 ].strRadarType );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
    bResult = FALSE;

    // Send error result to UI
    DataToPass * pData = new DataToPass;
    pData->strValue = L"Unknown Type";
    pData->bValue = FALSE;
    pData->strResult = pMain->m_stTestItem [ nIndex ].strCPUVer;
    pData->testItemIndex = CPUVER;
    pData->errorCode = L"FWVerr";
    if ( pMain->PostMessage( WM_UPDATE_UI, nIndex, reinterpret_cast< LPARAM >( pData ) ) != 1 )
    {
      delete pData;
      pData = nullptr;
    }
    return 0;
  }

  do
  {
    Sleep( 500 );
    sOut.Format( L"Send %s to ECU to check radar version (Retry: %d)", strCommand, TEST_TIMES - iRetryCount + 1 );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );

    bResult = pMain->m_AtQuery [ nIndex ].CommandToECU( strCPUVersion, strCommand, strResponse, 3, 1000 );

    if ( !bResult ) {
      sOut.Format( L"(Er) PC->ECU communication failed" );
      pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
      iRetryCount--;
      continue;
    }

    if ( bResult ) {
      sOut.Format( L"Received version: %s", strCPUVersion );
      pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );

      if ( pMain->m_stTestItem [ nIndex ].strCPUVer.CompareNoCase( strCPUVersion ) == 0 ) {
        sOut.Format( L"Version matched! Expected: %s, Received: %s",
                     pMain->m_stTestItem [ nIndex ].strCPUVer, strCPUVersion );
        pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
        bResult = TRUE;
        break;
      }
      else {
        bResult = FALSE;
        sOut.Format( L"(Er) Version mismatch! Expected: %s, Received: %s",
                     pMain->m_stTestItem [ nIndex ].strCPUVer, strCPUVersion );
        pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
      }
    }

    iRetryCount--;
  } while ( iRetryCount > 0 );

  // Final result
  if ( bResult ) {
    sOut.Format( L"Radar version check PASSED" );
  }
  else {
    sOut.Format( L"(Er) Radar version check FAILED after %d retries", TEST_TIMES );
  }
  pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );

  // Send result to UI
  DataToPass * pData = new DataToPass;
  pData->strValue = strCPUVersion;
  pData->bValue = bResult;
  pData->strResult = pMain->m_stTestItem [ nIndex ].strCPUVer;
  pData->testItemIndex = CPUVER;
  pData->errorCode = L"FWVerr";

  if ( pMain->PostMessage( WM_UPDATE_UI, nIndex, reinterpret_cast< LPARAM >( pData ) ) != 1 )
  {
    delete pData;
    pData = nullptr;
  }

  return 0;
}


void RadarATPTestDlg::CheckCPUVer( int nIndex, RadarATPTestDlg * pMain )
{

  pMain->m_tpWorkerThreadPool.Run( ThreadCheckCPUVer, ( LPVOID ) pMain, nIndex, Low );

}





//void  RadarATPTestDlg::ThreadCheckCPUVer(int nIndex)



void RadarATPTestDlg::CheckMCUVer( int nIndex, RadarATPTestDlg * pMain )
{
  pMain->m_tpWorkerThreadPool.Run( ThreadCheckMCUVer, ( LPVOID ) pMain, nIndex, Low );
  //pMain->m_tpWorkerThreadPool.Run(ThreadCheckMCUVer, (LPVOID)pMain, nIndex, Low);
  //auto function = std::bind(&RadarATPTestDlg::ThreadCheckMCUVer, pMain, std::placeholders::_1);
  //std::future<void> ff = m_pool.commit(function, nIndex);
}
DWORD WINAPI ThreadCheckMCUVer( LPVOID lParam )
{
  UserPoolData * poolData = ( UserPoolData * ) lParam;
  RadarATPTestDlg * pMain = ( RadarATPTestDlg * ) poolData->pData;
  int nIndex = poolData->nIndex;
  int retrycount = TEST_TIMES;
  CString strMCUVer, sOut;
  BOOL bResult = FALSE;
  do
  {
    bResult = FALSE;
    sOut.Format( _T( "Send %s to ECU" ), ECU_FW_CHECK_CMD );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );//Send to History
    bResult = pMain->m_AtQuery [ nIndex ].GetMCUVer( ECU_FW_CHECK_CMD, strMCUVer );
    if ( bResult )
    {
      bResult = FALSE;
      pMain->PostMessageToUpdateHistory( nIndex, pMain, L"(Ps)Get MCU ver Pass!" );
      if ( pMain->m_stTestItem [ nIndex ].strMCUVer.CompareNoCase( strMCUVer ) == 0 )
      {
        bResult = TRUE;
        pMain->PostMessageToUpdateHistory( nIndex, pMain, L"(Ps)Check MCU ver Pass!" );
        break;
      }
      else
      {
        bResult = FALSE;
        pMain->PostMessageToUpdateHistory( nIndex, pMain, L"(Er)Check MCU ver Fail,Retry!" );
        /*if (retrycount == 1)
        {
         break;
        }*/
      }
    }
    else
    {
      pMain->PostMessageToUpdateHistory( nIndex, pMain, L"(Er)Get MCU ver Fail,Retry!" );
    }

    retrycount--;
  } while ( retrycount > 0 );

  DataToPass * pData = new DataToPass;
  pData->strValue = strMCUVer; // Assuming strLed is a CString
  pData->bValue = bResult;      // Assuming the bool value you want to pass
  pData->strResult = pMain->m_stTestItem [ nIndex ].strMCUVer; // the request firmware version.
  pData->testItemIndex = MCUVER;
  pData->errorCode = ECU_FW_CHECK_ERROR;
  if ( pMain->PostMessage( WM_UPDATE_UI, nIndex, LPARAM( pData ) ) != 1 )
  {
    delete pData;
    pData = nullptr;
  }
  return 0;

}




// end minh add 
void RadarATPTestDlg::DoTestInit( int nIndex, RadarATPTestDlg * pMain )
{
  /*auto function = std::bind(&RadarATPTestDlg::ThreadDoTestInit, pMain, std::placeholders::_1);
  std::future<void> ff = m_pool.commit(function, nIndex);*/
  pMain->m_tpWorkerThreadPool.Run( ThreadDoTestInit, ( LPVOID ) pMain, nIndex, Low );
}

DWORD WINAPI ThreadDoTestInit( LPVOID lParam )
//void RadarATPTestDlg::ThreadDoTestInit(int nIndex)
{

  UserPoolData * poolData = ( UserPoolData * ) lParam;
  RadarATPTestDlg * pMain = ( RadarATPTestDlg * ) poolData->pData;
  int nIndex = poolData->nIndex;
  Sleep( nIndex * 1000 );
  CString strErrorMessage;
  //CRITICAL_SECTION cs;
  int nFindToken = 0;
  int nCount = 0;
  CString strFindRetestTxtPath;
  CString strResult;
  CString strLength;
  CString strRetestCount;
  //InitializeCriticalSection(pMain->critical_section);//m_CriticalSection);
  if ( pMain->m_chkGS.GetCheck( ) == BST_UNCHECKED )
  {
    strFindRetestTxtPath.Format( L".//Retest//%s.txt", pMain->m_strSerialNumber [ nIndex ] );
    if ( PathFileExists( strFindRetestTxtPath ) != 0 )
    {
      pMain->GetFileData( strFindRetestTxtPath, strResult );
      DeleteFile( strFindRetestTxtPath );
      strLength = L"Retest:";
      nCount = strLength.GetLength( );
      nFindToken = strResult.Find( L"Retest:" );
      if ( nFindToken != -1 )
      {
        strRetestCount = strResult.Mid( nFindToken + nCount, 1 );
        pMain->m_strRetestCount [ nIndex ] = strRetestCount;
      }
    }
  }


  if ( pMain->DoTestInitJob( nIndex ) == FALSE )
  {
    pMain->m_stTimerRst [ nIndex ].SetText( L"FAIL" ).SetFontSize( 14 ).SetTextColor( RED ).SetFontBold( true );
    if ( pMain->m_chkGS.GetCheck( ) == BST_UNCHECKED )
    {
      if ( _ttoi( pMain->m_strRetestCount [ nIndex ] ) < pMain->m_stTestItem [ 0 ].iRestestTime )
      {
        strFindRetestTxtPath.Format( L".//Retest//%s.txt", pMain->m_strSerialNumber [ nIndex ] );
        strRetestCount.Format( L"Retest:%d", _ttoi( pMain->m_strRetestCount [ nIndex ] ) + 1 );
        pMain->WriteFileData( strFindRetestTxtPath, strRetestCount );
        pMain->m_bRepeatTest [ nIndex ] = TRUE;
      }
    }

    pMain->m_strSerialNumber [ nIndex ].Empty( );
    //m_fileSNLog[nIndex].Close();
    try {
      pMain->logFile [ nIndex ].CloseLogFile( );
    }
    catch ( const std::exception & e ) {
      // Handle the exception
      std::cerr << "Exception while exiting: " << e.what( ) << std::endl;
      // You may decide to return early or take other actions based on the exception
    }

  }
  else
  {
    pMain->SetStatusIndex( nIndex, 0 ); // set current test item index is  0; 
    pMain->m_iVisit [ nIndex ] = 0;
    pMain->m_iVisit [ nIndex ]++;
    if ( pMain->m_stTestItem [ nIndex ].vTester.size( ) > 0 )
    {
      pMain->PostMessageToUpdateCurrentTestItem( nIndex, pMain, pMain->m_stTestItem [ nIndex ].vTester [ 0 ].strItem );
      pMain->Start( nIndex );
      pMain->SetTimer( TIMER_COUNT, 1000, NULL );
    }
  }
  //DeleteCriticalSection(&cs);
  return 0;
}





void RadarATPTestDlg::CheckDataCollect( int nIndex, RadarATPTestDlg * pMain )
{
  pMain->m_tpWorkerThreadPool.Run( ThreadCheckDataCollect, ( LPVOID ) pMain, nIndex, Low );
  /*auto function = std::bind(&RadarATPTestDlg::ThreadCheckDataCollect, pMain, std::placeholders::_1);
  std::future<void> ff = m_pool.commit(function, nIndex);*/
}
//void RadarATPTestDlg::ThreadCheckDataCollect(int nIndex)


DWORD WINAPI ThreadCheckDataCollect( LPVOID lParam )
{
  UserPoolData * poolData = ( UserPoolData * ) lParam;
  RadarATPTestDlg * pMain = ( RadarATPTestDlg * ) poolData->pData;
  int nIndex = poolData->nIndex;
  BOOL overallTestResult = TRUE;
  CString sOut;
  CString strCommand, strResponse;

  // Clear all three result vectors at the very beginning
  pMain->radarResult [ nIndex ].clear( );
  pMain->radarResult1 [ nIndex ].clear( );
  pMain->radarResult2 [ nIndex ].clear( );

  // Select command based on radar type
  if ( pMain->m_stTestItem [ 0 ].strRadarType == L"SRR" ) {
    strCommand  = SRR_RF_ENTER_CMD;
    strResponse = SRR_RF_ENTER_CMD_RESPONSE;
    sOut.Format( L"Radar type: SRR - Starting data collection" );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
  }
  else if ( pMain->m_stTestItem [ 0 ].strRadarType == L"MRR" ) {
    strCommand = MRR_RF_ENTER_CMD;
    strResponse = MRR_RF_ENTER_CMD_RESPONSE;
    sOut.Format( L"Radar type: MRR - Starting data collection" );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
  }
  else {
    sOut.Format( L"(Er) Unknown radar type: %s", pMain->m_stTestItem [ 0 ].strRadarType );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
    overallTestResult = FALSE;

    // Send error result to UI
    DataToPass * pData = new DataToPass;
    pData->strValue = L"Unknown Type";
    pData->bValue = FALSE;
    pData->strResult = L"FAIL";
    pData->testItemIndex = DATACOLLECT;
    pData->errorCode = RADAR_DATA_CHECK_ERROR;
    if ( pMain->PostMessage( WM_UPDATE_UI, nIndex, reinterpret_cast< LPARAM >( pData ) ) != 1 )
    {
      delete pData;
      pData = nullptr;
    }
    return 0;
  }

  // Step 2: Perform combined data collection using the new RadarDataTest signature
  if ( overallTestResult ) {
    int dataCollectionRetry = 3;
    BOOL collectionSuccessful = FALSE;

    do {
      pMain->radarResult [ nIndex ].clear( );
      pMain->radarResult1 [ nIndex ].clear( );
      pMain->radarResult2 [ nIndex ].clear( );

      sOut.Format( L"Sending command %s to collect radar data (Attempt %d/3)",
                   strCommand, 4 - dataCollectionRetry );
      pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );

      // Call the RadarDataTest function that populates all three vectors
      if ( pMain->m_AtQuery [ nIndex ].RadarDataTest(
        pMain->radarResult [ nIndex ],
        pMain->radarResult1 [ nIndex ],
        pMain->radarResult2 [ nIndex ],
        strCommand,
        L"RRF_G0=" ) )
      {
        // Verify that all three vectors were populated with 3 elements each
        if ( pMain->radarResult [ nIndex ].size( ) == 3 &&
             pMain->radarResult1 [ nIndex ].size( ) == 3 &&
             pMain->radarResult2 [ nIndex ].size( ) == 3 )
        {
          collectionSuccessful = TRUE;
          pMain->PostMessageToUpdateHistory( nIndex, pMain, L"Raw data collected successfully for all sets." );
          break;
        }

        else {
          sOut.Format( L"(Er) Incorrect data size - G0:%d, G1:%d, G2:%d (expected 3 each), retrying...",
                       pMain->radarResult [ nIndex ].size( ),
                       pMain->radarResult1 [ nIndex ].size( ),
                       pMain->radarResult2 [ nIndex ].size( ) );
          pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
        }
      }
      else {
        pMain->PostMessageToUpdateHistory( nIndex, pMain, L"(Er) Data collection command failed, retrying..." );
      }

      Sleep( 10 );
      pMain->ResetArduino( nIndex );
      dataCollectionRetry--;
    } while ( dataCollectionRetry > 0 );




    if ( !collectionSuccessful ) {
      pMain->PostMessageToUpdateHistory( nIndex, pMain, L"(Er) Failed to collect all radar data after 3 retries." );
      overallTestResult = FALSE;
    }
  }



  // Step 3: Validate collected data (if collection was successful)
  if ( overallTestResult ) {
    // Helper lambda for validation and logging
    auto validateAndLog = [ & ] ( const std::vector<double> & resultVec, const double min [ ], const double max [ ], int valuesToCheck, const CString & dataSetName ) {
      BOOL currentSetPassed = TRUE;
      for ( int i = 0; i < 3; i++ ) {
        CString message;
        message.Format( L"Value %s at index %d: %.2f", dataSetName, i, resultVec [ i ] );
        pMain->PostMessageToUpdateHistory( nIndex, pMain, message );

        if ( i < valuesToCheck ) {
          if ( !( resultVec [ i ] >= min [ i ] && resultVec [ i ] <= max [ i ] ) ) {
            currentSetPassed = FALSE;
            CString errMsg;
            errMsg.Format( L"(Er) %s data index %d (value=%.2f) out of range [%.2f, %.2f].",
                           dataSetName, i, resultVec [ i ], min [ i ], max [ i ] );
            pMain->PostMessageToUpdateHistory( nIndex, pMain, errMsg );
          }
        }
      }

      if ( currentSetPassed ) {
        pMain->PostMessageToUpdateHistory( nIndex, pMain, dataSetName + L" Radar Data Validated Successfully." );
      }
      else {
        pMain->PostMessageToUpdateHistory( nIndex, pMain, dataSetName + L" Radar Data Validation FAILED." );
      }
      return currentSetPassed;
    };

    // Validate radarResult (6600 G0)
    overallTestResult = validateAndLog( pMain->radarResult [ nIndex ],
                                        pMain->m_stTestItem [ 0 ].radar_G0_min,
                                        pMain->m_stTestItem [ 0 ].radar_G0_max,
                                        3,
                                        L"G0" ) && overallTestResult;


    // Validate radarResult1 (6600 G1)
    overallTestResult = validateAndLog( pMain->radarResult1 [ nIndex ],
                                        pMain->m_stTestItem [ 0 ].radar_G1_min,
                                        pMain->m_stTestItem [ 0 ].radar_G1_max,
                                        3,
                                        L"G1" ) && overallTestResult;


    // Validate radarResult2 (6600 G2)
    overallTestResult = validateAndLog( pMain->radarResult2 [ nIndex ],
                                        pMain->m_stTestItem [ 0 ].radar_G2_min,
                                        pMain->m_stTestItem [ 0 ].radar_G2_max,
                                        3,
                                        L"G2" ) && overallTestResult;
  }

  // Final result
  if ( overallTestResult ) {
    sOut.Format( L"Data collection and validation PASSED" );
  }
  else {
    sOut.Format( L"(Er) Data collection and validation FAILED" );
  }
  pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );

  // Final UI update based on the overall test result
  DataToPass * pData = new DataToPass;
  pData->strValue = L"NA";
  pData->bValue = true;
  pData->strResult = overallTestResult ? L"PASS" : L"FAIL";
  pData->testItemIndex = DATACOLLECT;
  pData->errorCode = RADAR_DATA_CHECK_ERROR;

  if ( pMain->PostMessage( WM_UPDATE_UI, WM_UPDATE_DATATEST_RST + nIndex, reinterpret_cast< LPARAM >( pData ) ) != 1 )
  {
    delete pData; // Remember to delete the dynamically allocated object when done
    pData = nullptr;
  }

  return 0;
}




void RadarATPTestDlg::CheckMIXTest( int nIndex, RadarATPTestDlg * pMain )
{
  pMain->m_tpWorkerThreadPool.Run( ThreadCheckMIXTest, ( LPVOID ) pMain, nIndex, Low );
}


DWORD __stdcall ThreadCheckMIXTest( LPVOID lParam )
{
  UserPoolData * poolData = ( UserPoolData * ) lParam;
  RadarATPTestDlg * pMain = ( RadarATPTestDlg * ) poolData->pData;
  int nIndex = poolData->nIndex;
  BOOL bResult = FALSE;
  const int MAX_RETRY_ATTEMPTS = TEST_TIMES;
  const CString MIX_TEST_PASS_RESPONSE = L"0";
  const CString MIX_TEST_FAILED_RESPONSE = L"1";
  int currentRetry = 0;
  CString sOut;
  CString strResult;
  CString strCommand, strRespond;
  BOOL bOverallResult = FALSE;

  // Select command based on radar type
  if ( pMain->m_stTestItem [ 0 ].strRadarType == L"SRR" ) {
    strCommand = SRR_MIXER_TEST_CMD;
    strRespond = SRR_MIXER_TEST_CMD_RESPONSE;
    sOut.Format( L"Radar type: SRR - Starting mixer test" );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
  }
  else if ( pMain->m_stTestItem [ 0 ].strRadarType == L"MRR" ) {
    strCommand = MRR_MIXER_TEST_CMD;
    strRespond = MRR_MIXER_TEST_CMD_RESPONSE;
    sOut.Format( L"Radar type: MRR - Starting mixer test" );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
  }
  else {
    sOut.Format( L"(Er) Unknown radar type: %s", pMain->m_stTestItem [ 0 ].strRadarType );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
    bOverallResult = FALSE;

    // Send error result to UI
    DataToPass * pData = new DataToPass( );
    pData->strValue = L"Unknown Type";
    pData->bValue = FALSE;
    pData->strResult = L"FAIL";
    pData->testItemIndex = MIXTEST;
    pData->errorCode = MIXTEST_ERROR;
    if ( pMain->PostMessage( WM_UPDATE_UI, nIndex, reinterpret_cast< LPARAM >( pData ) ) != 1 )
    {
      delete pData;
      pData = nullptr;
    }
    return 0;
  }

  do
  {
    bOverallResult = FALSE;
    sOut.Format( L"Sending %s command to ECU (Attempt %d/%d)",
                 strCommand, currentRetry + 1, MAX_RETRY_ATTEMPTS );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );

    // Attempt to send command and get response
    if ( pMain->m_AtQuery [ nIndex ].CommandToECU( strResult, strCommand, strRespond, 3, 1000 ) )
    {
      sOut.Format( L"Received response: %s", strResult );
      pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );

      if ( strResult == MIX_TEST_PASS_RESPONSE )
      {
        bOverallResult = TRUE;
        sOut.Format( L"MIX TEST PASSED" );
        pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
        break;
      }
      else if ( strResult == MIX_TEST_FAILED_RESPONSE )
      {
        sOut.Format( L"(Er) MIX TEST FAILED - Result: %s", strResult );
        pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
      }
      else
      {
        sOut.Format( L"(Er) Unexpected response: %s", strResult );
        pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
      }
    }
    else
    {
      sOut.Format( L"(Er) Failed to send command or receive response" );
      pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
    }

    currentRetry++;
  } while ( currentRetry < MAX_RETRY_ATTEMPTS );

  // Final result
  if ( bOverallResult ) {
    sOut.Format( L"Mixer test PASSED" );
  }
  else {
    sOut.Format( L"(Er) Mixer test FAILED after %d attempts", MAX_RETRY_ATTEMPTS );
  }
  pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );

  // Store result
  pMain->m_bItemResult [ nIndex ][ MIXTEST ] = bOverallResult;

  // Prepare data to pass for UI update
  DataToPass * pData = new DataToPass( );
  pData->strValue = strResult.IsEmpty( ) ? L"N/A" : strResult;
  pData->bValue = bOverallResult;
  pData->strResult = bOverallResult ? L"PASS" : L"FAIL";
  pData->testItemIndex = MIXTEST;
  pData->errorCode = MIXTEST_ERROR;

  // Post message to update UI
  if ( pMain->PostMessage( WM_UPDATE_UI, nIndex, reinterpret_cast< LPARAM >( pData ) ) != 1 )
  {
    delete pData;
    pData = nullptr;
  }

  return 0;
}


DWORD __stdcall ThreadCheckDT_G0_0( LPVOID lParam )
{
  UserPoolData * poolData = ( UserPoolData * ) lParam;
  RadarATPTestDlg * pMain = ( RadarATPTestDlg * ) poolData->pData;
  int nIndex = poolData->nIndex;
  BOOL bResult = FALSE;
  CString strValue;

  // Data retrieval and validation for DT_G0_0 (RadarResult[nIndex][0])
  if ( pMain->radarResult [ nIndex ].size( ) > 0 ) {
    double value = pMain->radarResult [ nIndex ][ 0 ];
    double min = pMain->m_stTestItem [ 0 ].radar_G0_min [ 0 ];
    double max = pMain->m_stTestItem [ 0 ].radar_G0_max [ 0 ];

    bResult = ( value >= min && value <= max );
    strValue.Format( L"%.2f", value );

    // Logging
    CString logMsg;
    logMsg.Format( L"%s: Value=%.2f, Range=[%.2f, %.2f], Result: %s",
                   ( LPCTSTR ) DT_G0_RANGE_R, value, min, max, bResult ? L"PASS" : L"FAIL" );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, logMsg );

    if ( !bResult ) {
      CString errMsg;
      errMsg.Format( L"(Er) %s out of range. Value: %.2f (Expected: [%.2f, %.2f])",
                     ( LPCTSTR ) DT_G0_RANGE_R, value, min, max );
      pMain->PostMessageToUpdateHistory( nIndex, pMain, errMsg );
    }
  }
  else {
    pMain->PostMessageToUpdateHistory( nIndex, pMain, L"(Er) " + CString( DT_G0_RANGE_R ) + L": Data not available or invalid index." );
    bResult = FALSE;
    strValue = L"N/A";
  }

  // Final UI update for DT_G0_0
  DataToPass * pData = new DataToPass;
  pData->strValue = strValue;
  pData->bValue = bResult;
  CString strShowResult;
  strShowResult.Format( L"%f <=VALUE<= %f", pMain->m_stTestItem [ 0 ].radar_G0_min [ 0 ], pMain->m_stTestItem [ 0 ].radar_G0_max [ 0 ] );
  pData->strResult = strShowResult;
  pData->testItemIndex = DT_G0_0;
  pData->errorCode = DT_G0_RANGE_R;

  if ( pMain->PostMessage( WM_UPDATE_UI, WM_UPDATE_DATATEST_RST + nIndex, reinterpret_cast< LPARAM >( pData ) ) != 1 )
  {
    delete pData; // Remember to delete the dynamically allocated object when done
    pData = nullptr;
  }

  return 0;
}




DWORD __stdcall ThreadCheckDT_G0_1( LPVOID lParam )
{
  UserPoolData * poolData = ( UserPoolData * ) lParam;
  RadarATPTestDlg * pMain = ( RadarATPTestDlg * ) poolData->pData;
  int nIndex = poolData->nIndex;
  BOOL bResult = FALSE;
  CString strValue;

  // Data retrieval and validation for DT_G0_0 (RadarResult[nIndex][0])
  if ( pMain->radarResult [ nIndex ].size( ) > 0 ) {
    double value = pMain->radarResult [ nIndex ][ 1 ];
    double min = pMain->m_stTestItem [ 0 ].radar_G0_min [ 1 ];
    double max = pMain->m_stTestItem [ 0 ].radar_G0_max [ 1 ];

    bResult = ( value >= min && value <= max );
    strValue.Format( L"%.2f", value );

    // Logging
    CString logMsg;
    logMsg.Format( L"%s: Value=%.2f, Range=[%.2f, %.2f], Result: %s",
                   ( LPCTSTR ) DT_G0_POWER_R, value, min, max, bResult ? L"PASS" : L"FAIL" );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, logMsg );

    if ( !bResult ) {
      CString errMsg;
      errMsg.Format( L"(Er) %s out of range. Value: %.2f (Expected: [%.2f, %.2f])",
                     ( LPCTSTR ) DT_G0_POWER_R, value, min, max );
      pMain->PostMessageToUpdateHistory( nIndex, pMain, errMsg );
    }
  }
  else {
    pMain->PostMessageToUpdateHistory( nIndex, pMain, L"(Er) " + CString( DT_G0_POWER_R ) + L": Data not available or invalid index." );
    bResult = FALSE;
    strValue = L"N/A";
  }

  // Final UI update for DT_G0_0
  DataToPass * pData = new DataToPass;
  pData->strValue = strValue;
  pData->bValue = bResult;
  CString strShowResult;
  strShowResult.Format( L"%f <=VALUE<= %f", pMain->m_stTestItem [ 0 ].radar_G0_min [ 1 ], pMain->m_stTestItem [ 0 ].radar_G0_max [ 1 ] );
  pData->strResult = strShowResult;
  pData->testItemIndex = DT_G0_1;
  pData->errorCode = DT_G0_POWER_R;

  if ( pMain->PostMessage( WM_UPDATE_UI, WM_UPDATE_DATATEST_RST + nIndex, reinterpret_cast< LPARAM >( pData ) ) != 1 )
  {
    delete pData; // Remember to delete the dynamically allocated object when done
    pData = nullptr;
  }

  return 0;
}


DWORD __stdcall ThreadCheckDT_G0_2( LPVOID lParam )
{
  UserPoolData * poolData = ( UserPoolData * ) lParam;
  RadarATPTestDlg * pMain = ( RadarATPTestDlg * ) poolData->pData;
  int nIndex = poolData->nIndex;
  BOOL bResult = FALSE;
  CString strValue;

  // Data retrieval and validation for DT_G0_0 (RadarResult[nIndex][0])
  if ( pMain->radarResult [ nIndex ].size( ) > 0 ) {
    double value = pMain->radarResult [ nIndex ][ 2 ];
    double min = pMain->m_stTestItem [ 0 ].radar_G0_min [ 2 ];
    double max = pMain->m_stTestItem [ 0 ].radar_G0_max [ 2 ];

    bResult = ( value >= min && value <= max );
    strValue.Format( L"%.2f", value );

    // Logging
    CString logMsg;
    logMsg.Format( L"%s: Value=%.2f, Range=[%.2f, %.2f], Result: %s",
                   ( LPCTSTR ) DT_G0_ANGLE_R, value, min, max, bResult ? L"PASS" : L"FAIL" );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, logMsg );

    if ( !bResult ) {
      CString errMsg;
      errMsg.Format( L"(Er) %s out of range. Value: %.2f (Expected: [%.2f, %.2f])",
                     ( LPCTSTR ) DT_G0_ANGLE_R, value, min, max );
      pMain->PostMessageToUpdateHistory( nIndex, pMain, errMsg );
    }
  }
  else {
    pMain->PostMessageToUpdateHistory( nIndex, pMain, L"(Er) " + CString( DT_G0_ANGLE_R ) + L": Data not available or invalid index." );
    bResult = FALSE;
    strValue = L"N/A";
  }

  // Final UI update for DT_G0_0
  DataToPass * pData = new DataToPass;
  pData->strValue = strValue;
  pData->bValue = bResult;

  CString strShowResult;
  strShowResult.Format( L"%f <=VALUE<= %f", pMain->m_stTestItem [ 0 ].radar_G0_min [ 2 ], pMain->m_stTestItem [ 0 ].radar_G0_max [ 2 ] );
  pData->strResult = strShowResult;
  pData->testItemIndex = DT_G0_2;
  pData->errorCode = DT_G0_ANGLE_R;

  if ( pMain->PostMessage( WM_UPDATE_UI, WM_UPDATE_DATATEST_RST + nIndex, reinterpret_cast< LPARAM >( pData ) ) != 1 )
  {
    delete pData; // Remember to delete the dynamically allocated object when done
    pData = nullptr;
  }

  return 0;
}




DWORD __stdcall ThreadCheckDT_G1_0( LPVOID lParam )
{
  UserPoolData * poolData = ( UserPoolData * ) lParam;
  RadarATPTestDlg * pMain = ( RadarATPTestDlg * ) poolData->pData;
  int nIndex = poolData->nIndex;
  BOOL bResult = FALSE;
  CString strValue;

  // Data retrieval and validation for DT_G1_0 (RadarResult1[nIndex][0])
  if ( pMain->radarResult1 [ nIndex ].size( ) > 0 ) { // Changed to radarResult1
    double value = pMain->radarResult1 [ nIndex ][ 0 ];
    double min = pMain->m_stTestItem [ 0 ].radar_G1_min [ 0 ]; // Changed to radar_G1_min
    double max = pMain->m_stTestItem [ 0 ].radar_G1_max [ 0 ]; // Changed to radar_G1_max

    bResult = ( value >= min && value <= max );
    strValue.Format( L"%.2f", value );

    // Logging
    CString logMsg;
    logMsg.Format( L"%s: Value=%.2f, Range=[%.2f, %.2f], Result: %s",
                   ( LPCTSTR ) DT_G1_RANGE_R, value, min, max, bResult ? L"PASS" : L"FAIL" ); // Changed to DT_G1_RANGE_R
    pMain->PostMessageToUpdateHistory( nIndex, pMain, logMsg );

    if ( !bResult ) {
      CString errMsg;
      errMsg.Format( L"(Er) %s out of range. Value: %.2f (Expected: [%.2f, %.2f])",
                     ( LPCTSTR ) DT_G1_RANGE_R, value, min, max ); // Changed to DT_G1_RANGE_R
      pMain->PostMessageToUpdateHistory( nIndex, pMain, errMsg );
    }
  }
  else {
    pMain->PostMessageToUpdateHistory( nIndex, pMain, L"(Er) " + CString( DT_G1_RANGE_R ) + L": Data not available or invalid index." ); // Changed to DT_G1_RANGE_R
    bResult = FALSE;
    strValue = L"N/A";
  }

  // Final UI update for DT_G1_0
  DataToPass * pData = new DataToPass;
  pData->strValue = strValue;
  pData->bValue = bResult;
  CString strShowResult;
  strShowResult.Format( L"%f <=VALUE<= %f", pMain->m_stTestItem [ 0 ].radar_G1_min [ 0 ], pMain->m_stTestItem [ 0 ].radar_G1_max [ 0 ] );
  pData->strResult = strShowResult;

  pData->testItemIndex = DT_G1_0; // Changed to DT_G1_RANGE_R_IDX
  pData->errorCode = DT_G1_RANGE_R; // Changed to ERROR_DT_G1_RANGE_R

  if ( pMain->PostMessage( WM_UPDATE_UI, WM_UPDATE_DATATEST_RST + nIndex, reinterpret_cast< LPARAM >( pData ) ) != 1 )
  {
    delete pData; // Remember to delete the dynamically allocated object when done
    pData = nullptr;
  }
  return 0;
}

DWORD __stdcall ThreadCheckDT_G1_1( LPVOID lParam )
{
  UserPoolData * poolData = ( UserPoolData * ) lParam;
  RadarATPTestDlg * pMain = ( RadarATPTestDlg * ) poolData->pData;
  int nIndex = poolData->nIndex;
  BOOL bResult = FALSE;
  CString strValue;

  // Data retrieval and validation for DT_G1_1 (RadarResult1[nIndex][1])
  if ( pMain->radarResult1 [ nIndex ].size( ) > 1 ) { // Changed to radarResult1 and size > 1
    double value = pMain->radarResult1 [ nIndex ][ 1 ];
    double min = pMain->m_stTestItem [ 0 ].radar_G1_min [ 1 ]; // Changed to radar_G1_min
    double max = pMain->m_stTestItem [ 0 ].radar_G1_max [ 1 ]; // Changed to radar_G1_max

    bResult = ( value >= min && value <= max );
    strValue.Format( L"%.2f", value );

    // Logging
    CString logMsg;
    logMsg.Format( L"%s: Value=%.2f, Range=[%.2f, %.2f], Result: %s",
                   ( LPCTSTR ) DT_G1_POWER_R, value, min, max, bResult ? L"PASS" : L"FAIL" ); // Changed to DT_G1_POWER_R
    pMain->PostMessageToUpdateHistory( nIndex, pMain, logMsg );

    if ( !bResult ) {
      CString errMsg;
      errMsg.Format( L"(Er) %s out of range. Value: %.2f (Expected: [%.2f, %.2f])",
                     ( LPCTSTR ) DT_G1_POWER_R, value, min, max ); // Changed to DT_G1_POWER_R
      pMain->PostMessageToUpdateHistory( nIndex, pMain, errMsg );
    }
  }
  else {
    pMain->PostMessageToUpdateHistory( nIndex, pMain, L"(Er) " + CString( DT_G1_POWER_R ) + L": Data not available or invalid index." ); // Changed to DT_G1_POWER_R
    bResult = FALSE;
    strValue = L"N/A";
  }




  DataToPass * pData = new DataToPass;
  pData->strValue = strValue;
  pData->bValue = bResult;
  CString strShowResult;
  strShowResult.Format( L"%f <=VALUE<= %f", pMain->m_stTestItem [ 0 ].radar_G1_min [ 1 ], pMain->m_stTestItem [ 0 ].radar_G1_max [ 1 ] );
  pData->strResult = strShowResult;

  pData->testItemIndex = DT_G1_1; // Changed to DT_G1_RANGE_R_IDX
  pData->errorCode = DT_G1_POWER_R; // Changed to ERROR_DT_G1_RANGE_R

  if ( pMain->PostMessage( WM_UPDATE_UI, WM_UPDATE_DATATEST_RST + nIndex, reinterpret_cast< LPARAM >( pData ) ) != 1 )
  {
    delete pData; // Remember to delete the dynamically allocated object when done
    pData = nullptr;
  }
  return 0;
}


DWORD __stdcall ThreadCheckDT_G1_2( LPVOID lParam )
{
  UserPoolData * poolData = ( UserPoolData * ) lParam;
  RadarATPTestDlg * pMain = ( RadarATPTestDlg * ) poolData->pData;
  int nIndex = poolData->nIndex;
  BOOL bResult = FALSE;
  CString strValue;

  // Data retrieval and validation for DT_G1_2 (RadarResult1[nIndex][2])
  if ( pMain->radarResult1 [ nIndex ].size( ) > 2 ) { // Changed to radarResult1 and size > 2
    double value = pMain->radarResult1 [ nIndex ][ 2 ];
    double min = pMain->m_stTestItem [ 0 ].radar_G1_min [ 2 ]; // Changed to radar_G1_min
    double max = pMain->m_stTestItem [ 0 ].radar_G1_max [ 2 ]; // Changed to radar_G1_max

    bResult = ( value >= min && value <= max );
    strValue.Format( L"%.2f", value );

    // Logging
    CString logMsg;
    logMsg.Format( L"%s: Value=%.2f, Range=[%.2f, %.2f], Result: %s",
                   ( LPCTSTR ) DT_G1_ANGLE_R, value, min, max, bResult ? L"PASS" : L"FAIL" ); // Changed to DT_G1_ANGLE_R
    pMain->PostMessageToUpdateHistory( nIndex, pMain, logMsg );

    if ( !bResult ) {
      CString errMsg;
      errMsg.Format( L"(Er) %s out of range. Value: %.2f (Expected: [%.2f, %.2f])",
                     ( LPCTSTR ) DT_G1_ANGLE_R, value, min, max ); // Changed to DT_G1_ANGLE_R
      pMain->PostMessageToUpdateHistory( nIndex, pMain, errMsg );
    }
  }
  else {
    pMain->PostMessageToUpdateHistory( nIndex, pMain, L"(Er) " + CString( DT_G1_ANGLE_R ) + L": Data not available or invalid index." ); // Changed to DT_G1_ANGLE_R
    bResult = FALSE;
    strValue = L"N/A";
  }

  // Final UI update for DT_G1_2

  DataToPass * pData = new DataToPass;
  pData->strValue = strValue;
  pData->bValue = bResult;
  CString strShowResult;
  strShowResult.Format( L"%f <=VALUE<= %f", pMain->m_stTestItem [ 0 ].radar_G1_min [ 2 ], pMain->m_stTestItem [ 0 ].radar_G1_max [ 2 ] );
  pData->strResult = strShowResult;

  pData->testItemIndex = DT_G1_2; // Changed to DT_G1_RANGE_R_IDX
  pData->errorCode = DT_G1_ANGLE_R; // Changed to ERROR_DT_G1_RANGE_R

  if ( pMain->PostMessage( WM_UPDATE_UI, WM_UPDATE_DATATEST_RST + nIndex, reinterpret_cast< LPARAM >( pData ) ) != 1 )
  {
    delete pData; // Remember to delete the dynamically allocated object when done
    pData = nullptr;
  }
  return 0;
}





DWORD __stdcall ThreadCheckDT_G2_0( LPVOID lParam )
{
  UserPoolData * poolData = ( UserPoolData * ) lParam;
  RadarATPTestDlg * pMain = ( RadarATPTestDlg * ) poolData->pData;
  int nIndex = poolData->nIndex;
  BOOL bResult = FALSE;
  CString strValue;

  // Data retrieval and validation for DT_G2_0 (RadarResult2[nIndex][0])
  if ( pMain->radarResult2 [ nIndex ].size( )==3 ) { // Changed to radarResult2
    double value = pMain->radarResult2 [ nIndex ][ 0 ];
    double min = pMain->m_stTestItem [ 0 ].radar_G2_min [ 0 ]; // Changed to radar_G2_min
    double max = pMain->m_stTestItem [ 0 ].radar_G2_max [ 0 ]; // Changed to radar_G2_max

    bResult = ( value >= min && value <= max );
    strValue.Format( L"%.2f", value );

    // Logging
    CString logMsg;
    logMsg.Format( L"%s: Value=%.2f, Range=[%.2f, %.2f], Result: %s",
                   ( LPCTSTR ) DT_G2_RANGE_R, value, min, max, bResult ? L"PASS" : L"FAIL" );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, logMsg );

    if ( !bResult ) {
      CString errMsg;
      errMsg.Format( L"(Er) %s out of range. Value: %.2f (Expected: [%.2f, %.2f])",
                     ( LPCTSTR ) DT_G2_RANGE_R, value, min, max );
      pMain->PostMessageToUpdateHistory( nIndex, pMain, errMsg );
    }
  }
  else {
    pMain->PostMessageToUpdateHistory( nIndex, pMain, L"(Er) " + CString( DT_G2_RANGE_R ) + L": Data not available or invalid index." );
    bResult = FALSE;
    strValue = L"N/A";
  }

  // Final UI update for DT_G2_0
  DataToPass * pData = new DataToPass;
  pData->strValue = strValue;
  pData->bValue = bResult;
  CString strShowResult;
  strShowResult.Format( L"%f <=VALUE<= %f", pMain->m_stTestItem [ 0 ].radar_G2_min [ 0 ], pMain->m_stTestItem [ 0 ].radar_G2_max [ 0 ] );
  pData->strResult = strShowResult;
  pData->testItemIndex = DT_G2_0;
  pData->errorCode = DT_G2_RANGE_R;

  if ( pMain->PostMessage( WM_UPDATE_UI, WM_UPDATE_DATATEST_RST + nIndex, reinterpret_cast< LPARAM >( pData ) ) != 1 )
  {
    delete pData; // Remember to delete the dynamically allocated object when done
    pData = nullptr;
  }
  return 0;
}


DWORD __stdcall ThreadCheckDT_G2_1( LPVOID lParam )
{
  UserPoolData * poolData = ( UserPoolData * ) lParam;
  RadarATPTestDlg * pMain = ( RadarATPTestDlg * ) poolData->pData;
  int nIndex = poolData->nIndex;
  BOOL bResult = FALSE;
  CString strValue;

  // Data retrieval and validation for DT_G2_1 (RadarResult2[nIndex][1])
  if ( pMain->radarResult2 [ nIndex ].size( ) > 1 ) { // Changed to radarResult2 and size > 1
    double value = pMain->radarResult2 [ nIndex ][ 1 ];
    double min = pMain->m_stTestItem [ 0 ].radar_G2_min [ 1 ]; // Changed to radar_G2_min
    double max = pMain->m_stTestItem [ 0 ].radar_G2_max [ 1 ]; // Changed to radar_G2_max

    bResult = ( value >= min && value <= max );
    strValue.Format( L"%.2f", value );

    // Logging
    CString logMsg;
    logMsg.Format( L"%s: Value=%.2f, Range=[%.2f, %.2f], Result: %s",
                   ( LPCTSTR ) DT_G2_POWER_R, value, min, max, bResult ? L"PASS" : L"FAIL" );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, logMsg );

    if ( !bResult ) {
      CString errMsg;
      errMsg.Format( L"(Er) %s out of range. Value: %.2f (Expected: [%.2f, %.2f])",
                     ( LPCTSTR ) DT_G2_POWER_R, value, min, max );
      pMain->PostMessageToUpdateHistory( nIndex, pMain, errMsg );
    }
  }
  else {
    pMain->PostMessageToUpdateHistory( nIndex, pMain, L"(Er) " + CString( DT_G2_POWER_R ) + L": Data not available or invalid index." );
    bResult = FALSE;
    strValue = L"N/A";
  }

  // Final UI update for DT_G2_1
  DataToPass * pData = new DataToPass;
  pData->strValue = strValue;
  pData->bValue = bResult;
  CString strShowResult;
  strShowResult.Format( L"%f <=VALUE<= %f", pMain->m_stTestItem [ 0 ].radar_G2_min [ 1 ], pMain->m_stTestItem [ 0 ].radar_G2_max [ 1 ] );
  pData->strResult = strShowResult;
  pData->testItemIndex = DT_G2_1;
  pData->errorCode = DT_G2_POWER_R;

  if ( pMain->PostMessage( WM_UPDATE_UI, WM_UPDATE_DATATEST_RST + nIndex, reinterpret_cast< LPARAM >( pData ) ) != 1 )
  {
    delete pData; // Remember to delete the dynamically allocated object when done
    pData = nullptr;
  }
  return 0;
}


DWORD __stdcall ThreadCheckDT_G2_2( LPVOID lParam )
{
  UserPoolData * poolData = ( UserPoolData * ) lParam;
  RadarATPTestDlg * pMain = ( RadarATPTestDlg * ) poolData->pData;
  int nIndex = poolData->nIndex;
  BOOL bResult = FALSE;
  CString strValue;

  // Data retrieval and validation for DT_G2_2 (RadarResult2[nIndex][2])
  if ( pMain->radarResult2 [ nIndex ].size( ) ==3 ) { // Changed to radarResult2 and size > 2
    double value = pMain->radarResult2 [ nIndex ][ 2 ];
    double min = pMain->m_stTestItem [ 0 ].radar_G2_min [ 2 ]; // Changed to radar_G2_min
    double max = pMain->m_stTestItem [ 0 ].radar_G2_max [ 2 ]; // Changed to radar_G2_max

    bResult = ( value >= min && value <= max );
    strValue.Format( L"%.2f", value );

    // Logging
    CString logMsg;
    logMsg.Format( L"%s: Value=%.2f, Range=[%.2f, %.2f], Result: %s",
                   ( LPCTSTR ) DT_G2_ANGLE_R, value, min, max, bResult ? L"PASS" : L"FAIL" );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, logMsg );

    if ( !bResult ) {
      CString errMsg;
      errMsg.Format( L"(Er) %s out of range. Value: %.2f (Expected: [%.2f, %.2f])",
                     ( LPCTSTR ) DT_G2_ANGLE_R, value, min, max );
      pMain->PostMessageToUpdateHistory( nIndex, pMain, errMsg );
    }
  }
  else {
    pMain->PostMessageToUpdateHistory( nIndex, pMain, L"(Er) " + CString( DT_G2_ANGLE_R ) + L": Data not available or invalid index." );
    bResult = FALSE;
    strValue = L"N/A";
  }

  // Final UI update for DT_G2_2
  DataToPass * pData = new DataToPass;
  pData->strValue = strValue;
  pData->bValue = bResult;
  CString strShowResult;
  strShowResult.Format( L"%f <=VALUE<= %f", pMain->m_stTestItem [ 0 ].radar_G2_min [ 2 ], pMain->m_stTestItem [ 0 ].radar_G2_max [ 2 ] );
  pData->strResult = strShowResult;
  pData->testItemIndex = DT_G2_2;
  pData->errorCode = DT_G2_ANGLE_R;

  if ( pMain->PostMessage( WM_UPDATE_UI, WM_UPDATE_DATATEST_RST + nIndex, reinterpret_cast< LPARAM >( pData ) ) != 1 )
  {
    delete pData; // Remember to delete the dynamically allocated object when done
    pData = nullptr;
  }
  return 0;
}










void RadarATPTestDlg::CheckWriteECUSNRst( int nIndex, RadarATPTestDlg * pMain )
{
  //auto function = std::bind(&RadarATPTestDlg::ThreadCheckWSN, pMain, std::placeholders::_1);
  //std::future<void> ff = m_pool.commit(function, nIndex);
  pMain->m_tpWorkerThreadPool.Run( ThreadCheckWSN, ( LPVOID ) pMain, nIndex, Low );
}

DWORD WINAPI ThreadCheckWSN( LPVOID lParam )
{
  UserPoolData * poolData = ( UserPoolData * ) lParam;
  RadarATPTestDlg * pMain = ( RadarATPTestDlg * ) poolData->pData;
  int nIndex = poolData->nIndex;

  int retrycount = TEST_TIMES;
  BOOL bResult = FALSE;
  CString sOut, tempSerialNumber;
  //if ( pMain->EnterATPMode( nIndex ) ) {
  do
  {
    sOut.Format( _T( "Send %s %s to ECU" ), ECU_SN_WRITE_CMD, pMain->m_strSerialNumber [ nIndex ] );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );//Send to History
    sOut.Format( _T( "%s %s" ), ECU_SN_WRITE_CMD, pMain->m_strSerialNumber [ nIndex ] );

    bResult = pMain->m_AtQuery [ nIndex ].CommandToECUFaWriteSN( tempSerialNumber, sOut, ECU_SN_WRITE_RESPONSE );

    if ( bResult )
    {
      if ( tempSerialNumber == "0" ) {
        pMain->PostMessageToUpdateHistory( nIndex, pMain, L"(Ps)Write ECU SN Pass!" );
        break;
      }
      else bResult = FALSE;
    }
    pMain->PostMessageToUpdateHistory( nIndex, pMain, L"(Er)Write ECU SN Fail!" );
    retrycount--;
  } while ( retrycount > 0 );
  //}

  DataToPass * pData = new DataToPass;

  pData->strValue = bResult ? L"PASS" : L"FAIL";

  pData->bValue = bResult;
  pData->strResult = pMain->m_strSerialNumber [ nIndex ]; // criteriar. 
  pData->testItemIndex = WSN;
  pData->errorCode = ECU_SN_WRITE_ERROR;
  // Assuming the bool value you want to pass
  if ( pMain->PostMessage( WM_UPDATE_UI, nIndex, reinterpret_cast< LPARAM >( pData ) ) != 1 )
  {
    delete pData; // Remember to delete the dynamically allocated object when done
    pData = nullptr;
  }
  return 0;
}







void RadarATPTestDlg::CheckReadECUSNRst( int nIndex, RadarATPTestDlg * pMain )
{
  //pMain->m_tpWorkerThreadPool.Run(ThreadCheckRSN, (LPVOID)pMain, nIndex, Low);
  /*auto function = std::bind(&RadarATPTestDlg::ThreadCheckRSN, pMain, std::placeholders::_1);
  std::future<void> ff = m_pool.commit(function, nIndex);*/
  pMain->m_tpWorkerThreadPool.Run( ThreadCheckRSN, ( LPVOID ) pMain, nIndex, Low );
}
//void RadarATPTestDlg::ThreadCheckRSN(int nIndex)
DWORD WINAPI ThreadCheckRSN( LPVOID lParam )
{
  UserPoolData * poolData = ( UserPoolData * ) lParam;
  RadarATPTestDlg * pMain = ( RadarATPTestDlg * ) poolData->pData;
  int nIndex = poolData->nIndex;

  int retrycount = TEST_TIMES;
  CString strECUSN, sOut;
  BOOL bResult = FALSE;

  //if ( pMain->EnterATPMode( nIndex ) ) {
  do
  {
    bResult = FALSE;
    sOut.Format( _T( "Read ECU Serial Number" ) );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );//Send to History
    //bResult = pMain->m_AtQuery[nIndex].ReadDeviceID(ECU_SN_READ_CMD, strECUSN);
    bResult = pMain->m_AtQuery [ nIndex ].CommandToECU( strECUSN, ECU_SN_READ_CMD, ECU_SN_READ_RESPONSE );
    if ( bResult )
    {
      //bResult = FALSE;
      pMain->PostMessageToUpdateHistory( nIndex, pMain, L"(Ps)Get ECU SN Pass!" );
      if ( pMain->m_strSerialNumber [ nIndex ].CompareNoCase( strECUSN ) == 0 )
      {
        bResult = TRUE;
        pMain->PostMessageToUpdateHistory( nIndex, pMain, L"(Ps)Check ECU SN Pass!" );
        break;
      }
      else
      {
        bResult = FALSE;
        pMain->PostMessageToUpdateHistory( nIndex, pMain, L"(Er)Check ECU SN Fail,Retry!" );
      }
    }
    else
    {
      pMain->PostMessageToUpdateHistory( nIndex, pMain, L"(Er)Get ECU SN Fail,Retry!" );
    }
    retrycount--;
  } while ( retrycount > 0 );
  //}
  //CString* pstrResult = new CString;
  //pstrResult->Format(L"%d%s", bResult ? 1 : 0, strECUSN);// getSN);
  //pMain->PostMessageToUpdateHistory(nIndex, pMain, *pstrResult);
  DataToPass * pData = new DataToPass;
  pData->strValue = strECUSN;
  pData->bValue = bResult;
  pData->strResult = pMain->m_strSerialNumber [ nIndex ];
  pData->testItemIndex = RSN;
  pData->errorCode = ECU_SN_CHECK_ERROR;
  // Assuming the bool value you want to pass
  if ( pMain->PostMessage( WM_UPDATE_UI, nIndex, reinterpret_cast< LPARAM >( pData ) ) != 1 )
  {
    delete pData; // Remember to delete the dynamically allocated object when done
    pData = nullptr;
  }
  return 0;
}

void RadarATPTestDlg::CheckWriteRADARSNRst( int nIndex, RadarATPTestDlg * pMain )
{
  pMain->m_tpWorkerThreadPool.Run( ThreadCheckWID, ( LPVOID ) pMain, nIndex, Low );
  /*auto function = std::bind(&RadarATPTestDlg::ThreadCheckWID, pMain, std::placeholders::_1);
  std::future<void> ff = m_pool.commit(function, nIndex);*/
}

DWORD WINAPI ThreadCheckWID( LPVOID lParam )
{
  UserPoolData * poolData = ( UserPoolData * ) lParam;
  RadarATPTestDlg * pMain = ( RadarATPTestDlg * ) poolData->pData;
  int nIndex = poolData->nIndex;
  int retrycount = TEST_TIMES;
  BOOL bResult = FALSE;
  CString sOut, strReturnValue;
  CString extractedNumber, strCommand, strRespond;

  // Select command based on radar type
  if ( pMain->m_stTestItem [ 0 ].strRadarType == L"SRR" ) {
    strCommand = SRR_WRITE_SN_CMD;
    strRespond = SRR_WRITE_SN_CMD_RESPONSE;
    sOut.Format( L"Radar type: SRR - Writing serial number" );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
  }
  else if ( pMain->m_stTestItem [ 0 ].strRadarType == L"MRR" ) {
    strCommand = MRR_WRITE_SN_CMD;
    strRespond = MRR_WRITE_SN_CMD_RESPONSE;
    sOut.Format( L"Radar type: MRR - Writing serial number" );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
  }
  else {
    sOut.Format( L"(Er) Unknown radar type: %s", pMain->m_stTestItem [ 0 ].strRadarType );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
    bResult = FALSE;

    // Send error result to UI
    DataToPass * pData = new DataToPass;
    pData->strValue = L"Unknown Type";
    pData->bValue = FALSE;
    pData->strResult = pMain->m_strSerialNumber [ nIndex ];
    pData->testItemIndex = WID;
    pData->errorCode = RADAR_SN_WRITE_ERROR;
    if ( pMain->PostMessage( WM_UPDATE_UI, nIndex, reinterpret_cast< LPARAM >( pData ) ) != 1 )
    {
      delete pData;
      pData = nullptr;
    }
    return 0;
  }

  bResult = FALSE;

  do
  {
    sOut.Format( L"Write %s SN to ECU (Retry: %d)",
                 pMain->m_strSerialNumber [ nIndex ],
                 TEST_TIMES - retrycount + 1 );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );

    // Format the complete command with serial number
    CString strFullCommand;
    strFullCommand.Format( L"%s %s", strCommand, pMain->m_strSerialNumber [ nIndex ] );

    sOut.Format( L"Sending command: %s", strFullCommand );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );

    bResult = pMain->m_AtQuery [ nIndex ].CommandToECU( strReturnValue, strFullCommand, strRespond );

    if ( bResult )
    {
      sOut.Format( L"Received response: %s", strReturnValue );
      pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );

      if ( strReturnValue == pMain->m_strSerialNumber [ nIndex ] ) {
        sOut.Format( L"Serial number verified successfully: %s", strReturnValue );
        pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
        bResult = TRUE;
        break;
      }
      else {
        sOut.Format( L"(Er) Serial number mismatch! Expected: %s, Received: %s",
                     pMain->m_strSerialNumber [ nIndex ], strReturnValue );
        pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
        bResult = FALSE;
      }
    }
    else {
      sOut.Format( L"(Er) Failed to write serial number to ECU" );
      pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
    }

    retrycount--;
  } while ( retrycount > 0 );

  // Final result
  if ( bResult ) {
    sOut.Format( L"Serial number write PASSED: %s", pMain->m_strSerialNumber [ nIndex ] );
  }
  else {
    sOut.Format( L"(Er) Serial number write FAILED after %d retries", TEST_TIMES );
  }
  pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );

  // Store result
  pMain->m_bItemResult [ nIndex ][ WID ] = bResult;

  // Send result to UI
  DataToPass * pData = new DataToPass;
  pData->strValue = strReturnValue;
  pData->bValue = bResult;
  pData->strResult = pMain->m_strSerialNumber [ nIndex ];
  pData->testItemIndex = WID;
  pData->errorCode = RADAR_SN_WRITE_ERROR;

  if ( pMain->PostMessage( WM_UPDATE_UI, nIndex, reinterpret_cast< LPARAM >( pData ) ) != 1 )
  {
    delete pData;
    pData = nullptr;
  }

  return 0;
}




void RadarATPTestDlg::CheckReadRADARSNRst( int nIndex, RadarATPTestDlg * pMain )
{
  pMain->m_tpWorkerThreadPool.Run( ThreadCheckRID, ( LPVOID ) pMain, nIndex, Low );

}



DWORD WINAPI ThreadCheckRID( LPVOID lParam )
{
  UserPoolData * poolData = ( UserPoolData * ) lParam;
  RadarATPTestDlg * pMain = ( RadarATPTestDlg * ) poolData->pData;
  int nIndex = poolData->nIndex;
  int retrycount = TEST_TIMES;
  BOOL bResult = FALSE;
  CString sOut, strReturnValue;
  CString extractedNumber, strCommand, strRespond;

  // Select command based on radar type
  if ( pMain->m_stTestItem [ 0 ].strRadarType == L"SRR" ) {
    strCommand = SRR_READ_SN_CMD;
    strRespond = SRR_READ_SN_CMD_RESPONSE;
    sOut.Format( L"Radar type: SRR - Reading serial number" );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
  }
  else if ( pMain->m_stTestItem [ 0 ].strRadarType == L"MRR" ) {
    strCommand = MRR_READ_SN_CMD;
    strRespond = MRR_READ_SN_CMD_RESPONSE;
    sOut.Format( L"Radar type: MRR - Reading serial number" );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
  }
  else {
    sOut.Format( L"(Er) Unknown radar type: %s", pMain->m_stTestItem [ 0 ].strRadarType );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
    bResult = FALSE;

    // Send error result to UI
    DataToPass * pData = new DataToPass;
    pData->strValue = L"Unknown Type";
    pData->bValue = FALSE;
    pData->strResult = pMain->m_strSerialNumber [ nIndex ];
    pData->testItemIndex = RID;
    pData->errorCode = RADAR_SN_CHECK_ERROR;
    if ( pMain->PostMessage( WM_UPDATE_UI, nIndex, reinterpret_cast< LPARAM >( pData ) ) != 1 )
    {
      delete pData;
      pData = nullptr;
    }
    return 0;
  }

  bResult = FALSE;

  do
  {
    sOut.Format( L"Send command %s to read Radar SN (Retry: %d)",
                 strCommand,
                 TEST_TIMES - retrycount + 1 );
    pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );

    bResult = pMain->m_AtQuery [ nIndex ].CommandToECU( strReturnValue, strCommand, strRespond );

    if ( bResult )
    {
      sOut.Format( L"Received serial number: %s", strReturnValue );
      pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );

      if ( strReturnValue == pMain->m_strSerialNumber [ nIndex ] ) {
        sOut.Format( L"Serial number verified successfully: %s", strReturnValue );
        pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
        bResult = TRUE;
        break;
      }
      else {
        sOut.Format( L"(Er) Serial number mismatch! Expected: %s, Received: %s",
                     pMain->m_strSerialNumber [ nIndex ], strReturnValue );
        pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
        bResult = FALSE;
      }
    }
    else {
      sOut.Format( L"(Er) Failed to read serial number from ECU" );
      pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
    }

    retrycount--;
  } while ( retrycount > 0 );

  // Final result
  if ( bResult ) {
    sOut.Format( L"Serial number read PASSED: %s", strReturnValue );
  }
  else {
    sOut.Format( L"(Er) Serial number read FAILED after %d retries", TEST_TIMES );
  }
  pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );

  // Store result
  pMain->m_bItemResult [ nIndex ][ RID ] = bResult;

  // Send result to UI
  DataToPass * pData = new DataToPass;
  pData->strValue = strReturnValue;
  pData->bValue = bResult;
  pData->strResult = pMain->m_strSerialNumber [ nIndex ];
  pData->testItemIndex = RID;
  pData->errorCode = RADAR_SN_CHECK_ERROR;

  if ( pMain->PostMessage( WM_UPDATE_UI, nIndex, reinterpret_cast< LPARAM >( pData ) ) != 1 )
  {
    delete pData;
    pData = nullptr;
  }

  return 0;
}











void RadarATPTestDlg::CheckActiveCurrentRst( int nIndex, RadarATPTestDlg * pMain )
{
  pMain->m_tpWorkerThreadPool.Run( ThreadCheckActiveCurrentRst, ( LPVOID ) pMain, nIndex, Low );

}
DWORD WINAPI ThreadCheckActiveCurrentRst( LPVOID lParam ) {
  CString str_showOutput;
  CString strCurrentAverage;
  DataToPass * pData = nullptr;
  bool bResult = false;
  float average = 0.0;
  UserPoolData * poolData = ( UserPoolData * ) lParam;
  RadarATPTestDlg * pMain = ( RadarATPTestDlg * ) poolData->pData;
  int nIndex = poolData->nIndex;
  int retryCount = 3;
  bool bResetINNA226 = false;
  int iRetry = TEST_TIMES;
  //if ( pMain->EnterATPMode( nIndex ) ) { // Make sure enter ATP mode 
  do
  {
    if ( pMain->ReadActiveCurrent( nIndex, average )
         && average > pMain->m_stTestItem [ nIndex ].dAcive_current_min
         && average <= pMain->m_stTestItem [ nIndex ].dAcive_current_max ) {
      bResult = true;
      break;
    }
    else {
      for ( int i = 0; i < 3; i++ ) {
        if ( pMain->m_PLC [ nIndex ].ArduinoCmd( REQ_RESET, L"" ) ) {
          pMain->PostMessageToUpdateHistory( nIndex, pMain, L"Reset ESP32 OK" );
          Sleep( 1000 );
        RETRYPOWER:
          if ( pMain->m_PLC [ nIndex ].ArduinoCmd( REQ_ECU_ON, REQ_ECU_ON_OK ) == FALSE )//Set Arduino ECU ON Mode
          {
            CString sOut;
            sOut.Format( L"Arduino ECU_ON fail, please check relay" );
            pMain->PostMessageToUpdateHistory( nIndex, pMain, sOut );
            if ( i < 3 ) {
              i++;
              goto RETRYPOWER;
            }
          }
          else {
            bResetINNA226 = true;
            break;

          }

        }

        else {
          bResult = false;
          pMain->PostMessageToUpdateHistory( nIndex, pMain, L"(ER) reset ESP32 failed, retry" );
        }
      }
      if ( !bResetINNA226 ) {
        bResult = false;
        break;

      }
    }
    iRetry--;
  } while ( iRetry > 0 );
  //}

  // Continue with the rest of the code outside the try-catch block
  str_showOutput.Format( L"%.2lf <= VALUE <= %.2lf", pMain->m_stTestItem [ nIndex ].dAcive_current_min, pMain->m_stTestItem [ nIndex ].dAcive_current_max );
  pMain->PostMessageToUpdateHistory( nIndex, pMain, str_showOutput );
  strCurrentAverage.Format( L"%f", average );
  pData = new DataToPass;
  pData->bValue = bResult;
  pData->strResult = str_showOutput;
  pData->strValue = strCurrentAverage;
  pData->testItemIndex = ACTIVECURRENT;
  pData->errorCode = ACTIVE_CURRENT_RST;

  if ( pMain->PostMessage( WM_UPDATE_UI, nIndex, LPARAM( pData ) ) != 1 ) {
    delete pData;
    pData = nullptr;
  }
  return 0;
}


void RadarATPTestDlg::CheckECUActiveCurrentRst( int nIndex, RadarATPTestDlg * pMain )
{
  pMain->m_tpWorkerThreadPool.Run( ThreadCheckECUActiveCurrentRst, ( LPVOID ) pMain, nIndex, Low );
}



void RadarATPTestDlg::resetESP( int nIndex )
{


  // Constants
  const DWORD ESP32_RESTART_DELAY_MS = 1000;

  CString sOut;

  // Log reset initiation
  sOut.Format( _T( "I2C communication failed. Resetting ESP32..." ) );
  PostMessageToUpdateHistory( nIndex, this, sOut );

  // Send reset command with error handling
  if ( !m_PLC [ nIndex ].ArduinoCmd( REQ_RESET, L"" ) )
  {
    sOut.Format( _T( "Failed to send reset command to ESP32." ) );
    PostMessageToUpdateHistory( nIndex, this, sOut );
    return;
  }

  // Wait for ESP32 to restart
  Sleep( ESP32_RESTART_DELAY_MS );

  // Log successful restart
  sOut.Format( _T( "ESP32 restarted successfully." ) );
  PostMessageToUpdateHistory( nIndex, this, sOut );

  // Send ECU ON command with error handling
  if ( !m_PLC [ nIndex ].ArduinoCmd( REQ_ECU_ON, REQ_ECU_ON_OK ) )
  {
    sOut.Format( _T( "Failed to send ECU ON command to ESP32." ) );
    PostMessageToUpdateHistory( nIndex, this, sOut );
    return;
  }

  sOut.Format( _T( "ESP32 reset and completed successfully." ) );
  PostMessageToUpdateHistory( nIndex, this, sOut );
}




BOOL RadarATPTestDlg::ReadActiveCurrent( int nIndex, float & fAverage )
{
  std::vector<float> myVector;
  CString str_CurrentVal, strTest;
  bool bResult = false;
  int retryCount = 3;
  CString sOut;

  do {
    // Send command to start continuous streaming from ESP32.
    if ( m_PLC [ nIndex ].ArduinoCmd( REQ_READ_VOLTAGE, REQ_READ_VOLTAGE_OK, strTest, 2000, 2000 ) ) {
      // Wait for 3 seconds to collect multiple readings.
      PostMessageToUpdateHistory( nIndex, this, L"SEND COMMAND READ SUCCESSFULLY" );
      Sleep( 3000 );
      bResult = true;
    }
    else {
      sOut.Format( L"Can not command to ESP32 to read Active current, retry %d", retryCount );
      PostMessageToUpdateHistory( nIndex, this, sOut );
      bResult = false;
      retryCount--;
      if ( retryCount <= 0 ) {
        resetESP( nIndex );
      }
      continue;
    }

    // Read all data from the serial buffer.
    if ( !m_PLC [ nIndex ].ReadDataFromPLC( str_CurrentVal ) ) {
      sOut.Format( L"Failed to read data from ESP32, retry %d", retryCount );
      PostMessageToUpdateHistory( nIndex, this, sOut );
      bResult = false;
      retryCount--;
      continue;
    }
    else {
      bResult = true;

      // Check for explicit error messages from the ESP32
      if ( str_CurrentVal.Find( L"ERROR: INA228 init failed" ) != -1 ||
           str_CurrentVal.Find( L"WARNING: Invalid reading" ) != -1 ) {
        sOut.Format( L"Detected INA228 I2C communication error. Resetting ESP32." );
        PostMessageToUpdateHistory( nIndex, this, sOut );
        resetESP( nIndex );
        return false;
      }

      int start = 0;
      str_CurrentVal.Replace( REQ_READ_VOLTAGE_OK, L"" );
      CString token = str_CurrentVal.Tokenize( _T( "\r\n" ), start );
      while ( !token.IsEmpty( ) ) {
        float value;
        int conversionResult = _stscanf_s( token, _T( "%f" ), &value );
        // Filter out any zero values, as they are a sign of a sensor problem.
        if ( conversionResult == 1 && value != 0 && std::isfinite( value ) ) {
          myVector.push_back( value );
        }
        token = str_CurrentVal.Tokenize( _T( "\r\n" ), start );
      }

      // THIS IS THE KEY CHECK FOR YOUR SPECIFIC PROBLEM
      // If myVector is empty after processing the data, it means
      // all readings were either NULL or 0.000. This indicates an I2C failure.
      if ( myVector.size( ) == 0 ) {
        sOut.Format( L"No valid current readings received. Resetting ESP32." );
        PostMessageToUpdateHistory( nIndex, this, sOut );
        resetESP( nIndex );
        return false;
      }

      if ( myVector.size( ) > 16 ) {
        break;
      }
    }
  } while ( retryCount > 0 );

  m_PLC [ nIndex ].ArduinoCmd( REQ_STOP_READING, REQ_STOP_READING_OK );

  // The rest of the calculation logic
  if ( myVector.size( ) > 16 ) {
    std::sort( myVector.begin( ), myVector.end( ) );
    int midIndex = myVector.size( ) / 2 - 8;
    myVector.erase( myVector.begin( ), myVector.begin( ) + midIndex );
    myVector.erase( myVector.begin( ) + 16, myVector.end( ) );
  }
  float sum = 0.0;
  for ( float value : myVector ) {
    sum += static_cast< float >( value * m_stTestItem [ 0 ].radar_Calibration [ nIndex ] );
  }
  fAverage = myVector.size( ) > 0 ? sum / static_cast< float >( myVector.size( ) ) : 0;
  myVector.clear( );
  myVector.shrink_to_fit( );
  return bResult;
}



//BOOL RadarATPTestDlg::ReadActiveCurrent( int nIndex, float & fAverage )
//{
//  std::vector<float> myVector;
//  CString str_CurrentVal;
//  bool bResult = false;
//  int retryCount = 3;
//  CString sOut;
//  bool canNotReadFromINA = false;
//  do {
//
//    if ( m_PLC [ nIndex ].ArduinoCmd( REQ_READ_VOLTAGE, REQ_READ_VOLTAGE_OK ) ) {
//      Sleep( 1000 );
//      bResult = true;
//      break;
//    }
//    else {
//      sOut.Format( L"Can not command to ESP32 to read Active current,retry" );
//      PostMessageToUpdateHistory( nIndex, this, sOut );
//      bResult = false;
//      retryCount--;
//      continue;
//    }
//    if ( !m_PLC [ nIndex ].ReadDataFromPLC( str_CurrentVal ) ) {
//      Sleep( 1000 );
//      bResult = false;
//      retryCount--;
//      continue;
//    }
//    else {
//      bResult = true;
//      int start = 0;
//      str_CurrentVal.Replace( REQ_READ_VOLTAGE_OK, L"" );
//      CString token = str_CurrentVal.Tokenize( _T( "\r\n" ), start );
//      while ( !token.IsEmpty( ) ) {
//        // Check if the token is a valid float
//        float value;
//        int conversionResult = _stscanf_s( token, _T( "%f" ), &value );
//        if ( conversionResult == 1 && value != 0 ) {
//          myVector.push_back( value );
//        }
//        else if ( conversionResult == 0 ) {
//          // Handle the case where the token is not a valid float
//          TRACE( _T( "Invalid numeric format: %s\n" ), token.GetString( ) );
//        }
//        token = str_CurrentVal.Tokenize( _T( "\r\n" ), start );
//      }
//      if ( myVector.size( ) > 16 || myVector.size( ) == 0 ) { // if all the value read is 0 so need to break imediately to reset INNA226
//        break;
//      }
//    }
//  } while ( retryCount > 0 );
//
//
//  if ( myVector.size( ) > 16 ) {
//    std::sort( myVector.begin( ), myVector.end( ) );
//    int midIndex = myVector.size( ) / 2 - 8; // Calculate the index to start taking 16 elements from the middle
//    myVector.erase( myVector.begin( ), myVector.begin( ) + midIndex ); // Erase elements before the midIndex
//    myVector.erase( myVector.begin( ) + 16, myVector.end( ) ); // Erase elements after the midIndex + 15
//  }
//
//  float sum = 0.0;
//  for ( float value : myVector ) {
//    sum += static_cast< float >( value * m_stTestItem [ 0 ].radar_Calibration [ nIndex ] );
//  }
//
//  fAverage = myVector.size( ) > 0 ? sum / static_cast< float >( myVector.size( ) ) : 0;
//  myVector.clear( );
//  myVector.shrink_to_fit( );
//  return bResult ? true : false;
//}






BOOL RadarATPTestDlg::ReadActiveCurrentForInd( int nIndex, float & fAverage ) {

  std::vector<float> myVector;
  CString str_CurrentVal;
  bool bResult = false;
  int retryCount = 3;
  CString sOut;
  bool canNotReadFromINA = false;
  do {

    if ( m_PLC [ nIndex ].ArduinoCmd( REQ_READ_VOLTAGE, REQ_READ_VOLTAGE_OK ) ) {
      Sleep( 1000 );
      bResult = true;
      break;
    }
    else {
      sOut.Format( L"Can not command to ESP32 to read Active current,retry" );
      PostMessageToUpdateHistory( nIndex, this, sOut );
      bResult = false;
      retryCount--;
      continue;
    }
    if ( !m_PLC [ nIndex ].ReadDataFromPLC( str_CurrentVal ) ) {
      Sleep( 1000 );
      bResult = false;
      retryCount--;
      continue;
    }
    else {
      bResult = true;
      int start = 0;
      str_CurrentVal.Replace( REQ_READ_VOLTAGE_OK, L"" );
      CString token = str_CurrentVal.Tokenize( _T( "\r\n" ), start );
      while ( !token.IsEmpty( ) ) {
        // Check if the token is a valid float
        float value;
        int conversionResult = _stscanf_s( token, _T( "%f" ), &value );
        if ( conversionResult == 1 && value != 0 ) {
          myVector.push_back( value );
        }
        else if ( conversionResult == 0 ) {
          // Handle the case where the token is not a valid float
          TRACE( _T( "Invalid numeric format: %s\n" ), token.GetString( ) );
        }
        token = str_CurrentVal.Tokenize( _T( "\r\n" ), start );
      }
      if ( myVector.size( ) > 16 || myVector.size( ) == 0 ) { // if all the value read is 0 so need to break imediately to reset INNA226
        break;
      }
    }
  } while ( retryCount > 0 );


  if ( myVector.size( ) > 16 ) {
    std::sort( myVector.begin( ), myVector.end( ) );
    int midIndex = myVector.size( ) / 2 - 8; // Calculate the index to start taking 16 elements from the middle
    myVector.erase( myVector.begin( ), myVector.begin( ) + midIndex ); // Erase elements before the midIndex
    myVector.erase( myVector.begin( ) + 16, myVector.end( ) ); // Erase elements after the midIndex + 15
  }

  float sum = 0.0;
  for ( float value : myVector ) {
    sum += static_cast< float >( value * m_stTestItem [ 0 ].radar_Calibration [ nIndex ] );
  }

  fAverage = myVector.size( ) > 0 ? sum / static_cast< float >( myVector.size( ) ) : 0;
  myVector.clear( );
  myVector.shrink_to_fit( );
  return bResult ? true : false;
}



DWORD WINAPI ThreadCheckECUActiveCurrentRst( LPVOID lParam ) {
  UserPoolData * poolData = ( UserPoolData * ) lParam;
  RadarATPTestDlg * pMain = ( RadarATPTestDlg * ) poolData->pData;
  int nIndex = poolData->nIndex;
  bool bResult;
  float average;
  for ( int i = 0; i < 10; i++ ) {
    bResult = pMain->ReadActiveCurrent( nIndex, average );
    if ( average > pMain->m_stTestItem [ nIndex ].dAcive_current_min && average <= pMain->m_stTestItem [ nIndex ].dAcive_current_max ) {
      bResult = true;
      break;
    }
    else {
      CString str_showOutput;
      str_showOutput.Format( L"Read Active Current %0.2f Fail, Retry", average );
      pMain->PostMessageToUpdateHistory( nIndex, pMain, str_showOutput );

      for ( int k = 0; k < 3; i++ ) {
        if ( pMain->m_PLC [ nIndex ].ArduinoCmd( REQ_RESET_ESP32, REQ_RESET_ESP32_OK ) ) {
          pMain->PostMessageToUpdateHistory( nIndex, pMain, L"Reset ESP32 OK" );
          Sleep( 1000 );
          if ( pMain->m_PLC [ nIndex ].ArduinoCmd( REQ_ECU_ON, REQ_ECU_ON_OK ) ) {
            break;
          }
          Sleep( 1000 );
        }
      }
    }
  }

  if ( pMain->m_PLC [ nIndex ].ArduinoCmd( REQ_FINISH_VOLTAGE, REQ_FINISH_VOLTAGE_OK ) )
  {
    pMain->PostMessageToUpdateHistory( nIndex, pMain, L"Send Command finish voltage OK" );
  }
  else {
    pMain->PostMessageToUpdateHistory( nIndex, pMain, L"(Er) Send Command finish voltage" );

  }
  if ( bResult ) {
    if ( average > pMain->m_stTestItem [ nIndex ].dAcive_current_min && average <= pMain->m_stTestItem [ nIndex ].dAcive_current_max ) {
      bResult = true;
    }
    else bResult = false;
  }



  CString str_showOutput;
  str_showOutput.Format( L"%.2lf <= VALUE <= %.2lf", pMain->m_stTestItem [ nIndex ].dAcive_current_min, pMain->m_stTestItem [ nIndex ].dAcive_current_max );
  pMain->PostMessageToUpdateHistory( nIndex, pMain, str_showOutput );
  CString strCurrentAverage;
  strCurrentAverage.Format( L"%f", average );
  DataToPass * pData = new DataToPass;
  pData->bValue = bResult;      // Assuming the bool value you want to pass
  pData->strResult = str_showOutput; // the request firmware version.
  pData->strValue = strCurrentAverage;
  pData->testItemIndex = ECUACTIVECURRENT;
  pData->errorCode = ACTIVE_CURRENT_RST;
  if ( pMain->PostMessage( WM_UPDATE_UI, nIndex, LPARAM( pData ) ) != 1 )
  {
    delete pData;
    pData = nullptr;
  }
  return 0;
}




BOOL RadarATPTestDlg::CheckTotalResult( int nIndex )
{
  BOOL bTotalResult = TRUE;

  for ( const auto & it : m_bItemResult [ nIndex ] ) {
    bTotalResult &= it;
  }
  return bTotalResult;
}



void RadarATPTestDlg::GotoNextTestItem( int nIndex, int nTime/*=1000*/, BOOL bAddCnt/*=TRUE*/, BOOL bStop /*=FALSE*/ )
{
  KillTimer( TIMER_COUNT );
  m_iTimeOut = DEFAULT_TIME;
  SetTimer( TIMER_COUNT, nTime, NULL );

  //logFile[nIndex].Log(L"GotoNextTestItem");
  if ( bStop )
  {
    //logFile[nIndex].Log(L"GotoNextTestItem TestEnd");
    m_bFinalResult [ nIndex ] = CheckTotalResult( nIndex );
    m_bTestEnd [ nIndex ] = TRUE;
    TestEnd( nIndex );
    return;
  }
  else
  {
    if ( bAddCnt )
    {
      SetStatusIndex( nIndex, GetStatusIndex( nIndex ) + 1 );
    }
    if ( static_cast< size_t >( GetStatusIndex( nIndex ) ) < m_stTestItem [ nIndex ].vTester.size( ) )
    {
      //logFile[nIndex].Log(L"GetStatusIndex");
      //int m = GetStatusIndex(nIndex);
      //logFile[nIndex].Log(L"After GetStatusIndex");
      this->PostMessageToUpdateCurrentTestItem( nIndex, this, m_stTestItem [ nIndex ].vTester [ GetStatusIndex( nIndex ) ].strItem );
      this->PostMessageToUpdateTestProgress( this, GetStatusIndex( nIndex ), m_stTestItem [ nIndex ].vTester.size( ) );
      //logFile[nIndex].Log(L"PostMessageToUpdateCurrentTestItem &  PostMessageToUpdateTestProgress");

      ( this->*CheckRadar [ m_stTestItem [ nIndex ].vTester [ GetStatusIndex( nIndex ) ].nIndex ] )( nIndex, this );

      //logFile[nIndex].Log(L"CheckRadar[m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].nIndex])(nIndex, this)");
    }
    else
    {
      this->PostMessageToUpdateTestProgress( this, GetStatusIndex( nIndex ), m_stTestItem [ nIndex ].vTester.size( ) );
      m_bFinalResult [ nIndex ] = CheckTotalResult( nIndex );
      m_bTestEnd [ nIndex ] = TRUE;
      //logFile[nIndex].Log(L"TEST END OK");
      TestEnd( nIndex );
    }
  }
}



void RadarATPTestDlg::ContinueTestFlow( int nIndex, BOOL bKeepGoing, int nTimerInterval )
{
  //logFile[nIndex].Log(L"ContinueTestFlow");
  BOOL bStop = !bKeepGoing;
  BOOL bAddCount = bKeepGoing;

  if ( bStop )
  {
    SetStatusIndex( nIndex, m_stTestItem [ nIndex ].vTester.size( ) );
  }
  GotoNextTestItem( nIndex, nTimerInterval, bAddCount, bStop );
}

void RadarATPTestDlg::StopTimeCounter( )
{
  KillTimer( TIMER_COUNT );
  m_iTimeOut = 0;
}

void RadarATPTestDlg::StartCycleTimeCounter( )
{
  StopCycleTimeCounter( );
  m_iTimeCycle = 0;
  SetTimer( TIMER_CYCLE, 1000, NULL );
}

void RadarATPTestDlg::StopCycleTimeCounter( )
{
  KillTimer( TIMER_CYCLE );
}

void RadarATPTestDlg::OnTimer( UINT_PTR nIDEvent )
{
  CString strTmp;
  switch ( nIDEvent )
  {
  case TIMER_COUNT:
  {
    m_iTimeOut--;

    if ( m_iTimeOut == 0 )
    {
      KillTimer( TIMER_COUNT );
      SetTimeOutFlag( TRUE );
    }
    break;
  }
  case TIMER_CYCLE:
    m_iTimeCycle++;
    strTmp.Format( L"%d", m_iTimeCycle );
    m_stTimerCount.SetText( strTmp ).SetFontSize( 14 ).SetTextColor( LIGHTGREEN ).SetFontBold( true );
    m_bGoToEnd = TRUE;
    for ( int i = 0; i < 4; i++ )
    {
      if ( !m_strSerialNumber [ i ].IsEmpty( ) ) {
        //critical_section.Lock();
        m_bGoToEnd = m_bGoToEnd && m_bTestEnd [ i ];
        //critical_section.Unlock();

      }
    }
    if ( m_bGoToEnd )
    {
      critical_section.Lock( );
      Upload2MesFinalResult( );
      critical_section.Unlock( );
    }
    break;

  case FLASHRADAR_TIMER1:
  case FLASHRADAR_TIMER2:
  case FLASHRADAR_TIMER3:
  case FLASHRADAR_TIMER4: {
    int n_index = nIDEvent - FLASHRADAR_TIMER1;
    PostMessageToUpdateHistory( n_index, this, L"FLASH RADAR TIME OUT" );
    if ( globalFiles [ n_index ] != nullptr && !globalProcesses [ n_index ].empty( ) ) {
      // Check conditions and terminate processes if necessary
      for ( const ProcessInfo & process : globalProcesses [ n_index ] ) {
        TerminateProcessById( process.dwProcessId );
        PostMessageToUpdateHistory( n_index, this, L"Terminate the process ID" );
      }
      // Additional logic as needed
    }
    KillTimer( nIDEvent );
    break;
  }

  }
  CDialog::OnTimer( nIDEvent );
}



void RadarATPTestDlg::Start( int nIndex )
{
  ( this->*CheckRadar [ m_stTestItem [ nIndex ].vTester [ 0 ].nIndex ] )( nIndex, this );
}

LRESULT RadarATPTestDlg::UpdateUI( WPARAM wParam, LPARAM lParam )
{
  switch ( wParam )
  {
  case WM_ATP_MODE_RST:
  case WM_ATP_MODE_RST_1:
  case WM_ATP_MODE_RST_2:
  case WM_ATP_MODE_RST_3:
  {
    ATPModeTest( ( wParam - WM_ATP_MODE_RST ), ( BOOL ) lParam );
  }
  break;
  case WM_FLASH_RADAR_RST:
  case WM_FLASH_RADAR_RST_1:
  case WM_FLASH_RADAR_RST_2:
  case WM_FLASH_RADAR_RST_3:
  {
    FlashRADARTest( ( wParam - WM_FLASH_RADAR_RST ), ( BOOL ) lParam );
  }
  break;

  case WM_ACTIVE_CURRENT_RST:
  case WM_ACTIVE_CURRENT_RST_1:
  case WM_ACTIVE_CURRENT_RST_2:
  case WM_ACTIVE_CURRENT_RST_3:
  {
    CString * pstr = ( CString * ) lParam;
    ActiveCurrentTest( ( wParam - WM_ACTIVE_CURRENT_RST ), *pstr );
    delete pstr;
    pstr = nullptr;
  }
  break;

  case WM_ECU_ACTIVE_CURRENT_RST:
  case WM_ECU_ACTIVE_CURRENT_RST_1:
  case WM_ECU_ACTIVE_CURRENT_RST_2:
  case WM_ECU_ACTIVE_CURRENT_RST_3:
  {
    CString * pstr = ( CString * ) lParam;
    ECUActiveCurrentTest( ( wParam - WM_ECU_ACTIVE_CURRENT_RST ), *pstr );
    //ECUActiveCurrentTest((wParam - WM_ECU_ACTIVE_CURRENT_RST), *pstr);
    delete pstr;
    pstr = nullptr;
  }
  break;

  case WM_REQ_FINISH_CURRENT_ERROR:
  case WM_REQ_FINISH_CURRENT_ERROR_1:
  case WM_REQ_FINISH_CURRENT_ERROR_2:
  case WM_REQ_FINISH_CURRENT_ERROR_3:
  {
    CString * pstr = ( CString * ) lParam;
    UpdateHistory( ( wParam - WM_REQ_FINISH_CURRENT_ERROR ), *pstr );
    delete pstr;
    pstr = nullptr;
  }
  break;

  case WM_REQ_CLEAR_CURRENT_ERROR:
  {
    CString * pstr = ( CString * ) lParam;
    UpdateHistory( 0, *pstr );
    delete pstr;
    pstr = nullptr;
  }
  break;

  case WM_ST_DATACOLLECT_RST:
  case WM_ST_DATACOLLECT_RST_1:
  case WM_ST_DATACOLLECT_RST_2:
  case WM_ST_DATACOLLECT_RST_3:
  {//Signal collect Mode
    CString * pstr = ( CString * ) lParam;
    DataCollect( ( wParam - WM_ST_DATACOLLECT_RST ), *pstr );
    delete pstr;
    pstr = nullptr;
  }
  break;

  case WM_GENERAL_ERROR_HADLE:
  {
    CString * pstr = ( CString * ) lParam;
    GeneralErrorHandle( *pstr );
    delete pstr;
    pstr = nullptr;
  }
  break;

  case WM_UPDATE_HISTORY:
  case WM_UPDATE_HISTORY_1:
  case WM_UPDATE_HISTORY_2:
  case WM_UPDATE_HISTORY_3:
  {
    CString * pstrMessage = ( CString * ) lParam;
    UpdateHistory( ( wParam - WM_UPDATE_HISTORY ), *pstrMessage );
    delete pstrMessage;
    pstrMessage = nullptr;
  }
  break;

  case WM_UPDATE_CURRENT_TEST_ITEM:
  {
    CString * pstrCurrentTestItem = ( CString * ) lParam;
    UpdateCurrentTestItem( *pstrCurrentTestItem );
    delete pstrCurrentTestItem;
    pstrCurrentTestItem = nullptr;
  }
  break;

  case WM_UPDATE_TEST_ITEM_PROGRESS:
  {
    TestProgress * pTestProgress = ( TestProgress * ) lParam;
    UpdateTestProgress( *pTestProgress );
    delete pTestProgress;
    pTestProgress = nullptr;
  }
  break;

  case WM_UPDATE_OP_TIP:
  {
    CString * pstrOpTip = ( CString * ) lParam;
    UpdateOpTip( *pstrOpTip );
    delete pstrOpTip;
    pstrOpTip = nullptr;
  }
  break;

  case WM_UPDATE_DATATEST_RST:
  case WM_UPDATE_DATATEST_RST_1:
  case WM_UPDATE_DATATEST_RST_2:
  case WM_UPDATE_DATATEST_RST_3:
  {
    DataToPass * pstr = reinterpret_cast< DataToPass * >( lParam );
    if ( pstr != nullptr ) {
      ShowUIOfDataCollectionandContinueTest( wParam - WM_UPDATE_DATATEST_RST, *pstr );
      delete pstr;
      pstr = nullptr;
    }
    else {
      logFile [ wParam ].Log( L"Please check the pointer is null" );
    }

  }
  break;
  default:
  {
    DataToPass * pstr = reinterpret_cast< DataToPass * >( lParam );
    if ( pstr != nullptr ) {
      ShowUIandContinueTest( wParam, *pstr );
      delete pstr;
      pstr = nullptr;
    }
    else {
      logFile [ wParam ].Log( L"Please check the pointer is null" );
    }
  }
  break;

  }
  return 1;
}


LRESULT RadarATPTestDlg::OnUpdateChildUI( WPARAM wParam, LPARAM lParam )
{
  ChildUIUpdateParams * params = reinterpret_cast< ChildUIUpdateParams * >( lParam );
  if ( !params ) return 0; // Safety check

  m_ControlTestBuzzelDlg->ShowWindow( SW_SHOW );
  m_ControlTestBuzzelDlg->SetEnableStartButton( params->index, params->bEnableStart );
  m_ControlTestBuzzelDlg->SetEnablePassFailButton( params->index, params->bEnablePassFail );

  delete params; // Clean up dynamically allocated memory
  return 0;
}

LRESULT RadarATPTestDlg::OnStartFlashTimer( WPARAM wParam, LPARAM lParam )
{
  int nIndex = ( int ) wParam;
  // Calculate the unique ID: Base + Index
  UINT_PTR nIDEvent = FLASHRADAR_TIMER_ID_BASE + nIndex;

  KillTimer( nIDEvent );
  SetTimer( nIDEvent, 120000, nullptr );
  return 0;
}


LRESULT RadarATPTestDlg::OnKillFlashTimer( WPARAM wParam, LPARAM lParam )
{
  int nIndex = ( int ) wParam;
  // Calculate the unique ID: Base + Index
  UINT_PTR nIDEvent = FLASHRADAR_TIMER_ID_BASE + nIndex;
  KillTimer( nIDEvent );
  return 0;
}



void RadarATPTestDlg::TestEnd( int nIndex )
{
  if ( m_PLC [ nIndex ].ArduinoCmd( REQ_ECU_OFF, REQ_ECU_OFF_OK ) == FALSE )  // need to check here 
  {
    PostMessageToUpdateHistory( nIndex, this, L"(Er)Arduino OFF fail" );
  }
  else
  {
    PostMessageToUpdateHistory( nIndex, this, L"(Ps)Arduino OFF command OK" );
  }
  //m_PLC[nIndex].Exit();
  PostMessageToUpdateCurrentTestItem( nIndex, this, L"Complete" );
  m_bCriticalZone = FALSE;
  SetStatusIndex( nIndex, -1 );//m_nStatusIndex = -1;
  if ( m_bTest )
  {
    static int iTestResult [ 4 ] = { 0, 0, 0, 0 };
    CString sOut;

    if ( m_bFinalResult [ nIndex ] && m_bSequential )
    {
      iTestResult [ nIndex ]++;
      sOut.Format( L"%d Test statistic = %d/(%d)", nIndex + 1, iTestResult [ nIndex ], m_iTestCounter + 1 );
      PostMessageToUpdateHistory( nIndex, this, sOut );
    }
    if ( !m_bFinalResult [ nIndex ] || m_iTestCounter >= TEST_STOP_TIME )
    {
      m_bOut = TRUE;
      if ( m_iTestCounter > TEST_STOP_TIME )
      {
        m_iTestCounter = 0;
      }
    }
  }
}

void RadarATPTestDlg::PortReset( )
{
  for ( int i = 0; i < 4; i++ )
  {
    if ( m_stTestItem [ i ].nATComPort != 0 || m_stTestItem [ i ].nPLCComPort != 0 )
    {
      try {
        m_AtQuery [ i ].Exit( );
        m_PLC [ i ].Exit( );
      }
      catch ( const std::exception & e ) {
        // Handle the exception
        std::cerr << "Exception while exiting: " << e.what( ) << std::endl;
        // You may decide to return early or take other actions based on the exception
      }
    }
    if ( m_stTestItem [ i ].nMeterComPort_1 != 0 )
    {
      try {
        m_GDM360_1_ActiveCurrent [ i ].Exit( );
      }
      catch ( const std::exception & e ) {
        // Handle the exception
        std::cerr << "Exception while exiting: " << e.what( ) << std::endl;
        // You may decide to return early or take other actions based on the exception
      }
    }
    /*if (m_stTestItem[i].nEspComPort != 0)
    {
     m_ESP32[i].Exit();
    }*/
  }
  //Sleep(2000);
  for ( int i = 0; i < 4; i++ )
  {
    if ( m_stTestItem [ i ].nATComPort != 0 || m_stTestItem [ i ].nPLCComPort != 0 )
    {
      //m_AtQuery[i].Init();
      m_PLC [ i ].Init( );
    }
    if ( m_stTestItem [ i ].nMeterComPort_1 != 0 )
    {
      m_GDM360_1_ActiveCurrent [ i ].Init( );
    }
    /*if (m_stTestItem[i].nEspComPort != 0)
    {
     m_ESP32[i].Init();
    }*/
  }
}
void RadarATPTestDlg::Upload2MesFinalResult( )
{
  StopCycleTimeCounter( );
  class FunctionResetHelper
  {
  public:
    FunctionResetHelper( RadarATPTestDlg * pDlg ) : pRadarAtpTestDlg( pDlg )
    {
    }

    ~FunctionResetHelper( ) {
      try {

        CString sOut;
        if ( pRadarAtpTestDlg != nullptr )
        {

          pRadarAtpTestDlg->m_ControlTestBuzzelDlg->ShowWindow( SW_HIDE );

          for ( int i = 0; i < 4; i++ )
          {

            pRadarAtpTestDlg->m_AtQuery [ i ].Exit( );
            pRadarAtpTestDlg->m_PLC [ i ].Exit( );
            pRadarAtpTestDlg->m_PLC_Init_Port [ i ] = 0;
            pRadarAtpTestDlg->m_EDSN [ i ].SetWindowText( L"" );
            pRadarAtpTestDlg->m_cbAtComPort [ i ].EnableWindow( TRUE );
            pRadarAtpTestDlg->m_cbMeterComPort [ i ].EnableWindow( TRUE );
            pRadarAtpTestDlg->m_cbArduinoComPort [ i ].EnableWindow( TRUE );
            pRadarAtpTestDlg->m_cbRadarComPort [ i ].EnableWindow( TRUE );
            pRadarAtpTestDlg->m_EDSN [ i ].EnableWindow( TRUE );
            if ( pRadarAtpTestDlg->m_bRADAR_Test ) // minh added 
            {
              pRadarAtpTestDlg->m_EDSN [ 1 ].EnableWindow( FALSE );
              pRadarAtpTestDlg->m_EDSN [ 2 ].EnableWindow( FALSE );
              pRadarAtpTestDlg->m_EDSN [ 3 ].EnableWindow( FALSE );
              pRadarAtpTestDlg->m_stSN [ 1 ].EnableWindow( FALSE );
              pRadarAtpTestDlg->m_stSN [ 2 ].EnableWindow( FALSE );
              pRadarAtpTestDlg->m_stSN [ 3 ].EnableWindow( FALSE );
            }
          }
          pRadarAtpTestDlg->m_butStart.EnableWindow( TRUE );
          pRadarAtpTestDlg->m_chkGS.EnableWindow( TRUE );
          pRadarAtpTestDlg->m_EDStation.EnableWindow( TRUE );
          pRadarAtpTestDlg->m_EDTester.EnableWindow( TRUE );
          //pRadarAtpTestDlg->m_menuMain.EnableMenuItem(ID_FILE_OPENCONFIGFILE, MF_ENABLED);
          pRadarAtpTestDlg->m_EDSN [ 0 ].SetFocus( );

          if ( pRadarAtpTestDlg->m_bTest )
          {
            pRadarAtpTestDlg->m_iTestCounter++;
            sOut.Format( L"%d", pRadarAtpTestDlg->m_iTestCounter + 1 );
            if ( !pRadarAtpTestDlg->m_bOut )
            {
              for ( int i = 0; i < 4; i++ )
              {
                if ( pRadarAtpTestDlg->m_stTestItem [ i ].nATComPort != 0 || pRadarAtpTestDlg->m_stTestItem [ i ].nPLCComPort != 0 )
                {

                  pRadarAtpTestDlg->m_AtQuery [ i ].Exit( );
                  pRadarAtpTestDlg->m_PLC [ i ].Exit( );
                  //pRadarAtpTestDlg->m_ESP32[i].Exit();

                }
              }
              pRadarAtpTestDlg->OnBnClickedButtonStart( );
            }
            else
            {
              pRadarAtpTestDlg->m_bOut = FALSE;
            }
          }

        }
      }
      catch ( const std::exception & ex ) {
        //
        CString errorMsg;
        errorMsg.Format( _T( "Exception occurred in ~FunctionResetHelper: %s" ), CString( ex.what( ) ) );
        AfxMessageBox( errorMsg, MB_ICONERROR | MB_OK );
      }
    }
  private:
    RadarATPTestDlg * pRadarAtpTestDlg { nullptr };
  };

  FunctionResetHelper function_reset_helper( this );
  CString strMES;
  CTime currentTime = CTime::GetCurrentTime( );
  CString strLogLine;
  strLogLine.Format( L"%04d%02d%02d_%02d%02d%02d", currentTime.GetYear( ), currentTime.GetMonth( ), currentTime.GetDay( ), currentTime.GetHour( ), currentTime.GetMinute( ), currentTime.GetSecond( ) );
  // If G.S. checked, just show MES data in edit control


  if ( m_chkGS.GetCheck( ) == BST_CHECKED )
  {
    for ( int i = 0; i < 4; i++ ) {
      if ( !m_strSerialNumber [ i ].IsEmpty( ) ) {
        PostMessageToUpdateHistory( i, this, strAllMES [ i ] );
        if ( m_bFinalResult [ i ] ) {
          if ( !m_strSerialNumber [ i ].IsEmpty( ) ) {
            m_stTimerRst [ i ].SetText( L"PASS" ).SetFontSize( 14 ).SetTextColor( LIGHTGREEN ).SetFontBold( true );
            //WriteLogFile(i, L"test result:[PASS]");
            logFile [ i ].Log( L"test result:[PASS]" );
          }
        }
        else {
          if ( !m_strSerialNumber [ i ].IsEmpty( ) ) {
            m_stTimerRst [ i ].SetText( L"FAIL" ).SetFontSize( 14 ).SetTextColor( RED ).SetFontBold( true );
            //WriteLogFile(i, L"test result:[FAIL]");
            logFile [ i ].Log( L"test result:[FAIL]" );
          }
        }
        RepeatTestEnd( m_bFinalResult [ i ] );
        if ( m_GDM360_1_Init_Port [ i ] != 0 )
        {
          m_GDM360_1_ActiveCurrent [ i ].Exit( );
          m_GDM360_1_Init_Port [ i ] = 0;
        }
        //m_fileSNLog[i].Close();
        logFile [ i ].CloseLogFile( );
      }
    }
    for ( int i = 0; i < 4; i++ ) {
      m_strSerialNumber [ i ].Empty( );
    }
    return;
  }


  //logFile[0].Log(L"I AM HERE< NOT CRUSH YET");
  for ( int i = 0; i < 4; i++ ) {
    if ( !m_strSerialNumber [ i ].IsEmpty( ) && !m_bRepeatTest [ i ] ) {
      bool bIsMesSuccess = true;
      TCHAR * wszAA = NULL;
      CString strNG;
      critical_section.Lock( );
      // Check MES command2
      size_t newsizew = ( m_strSerialNumber [ i ].GetLength( ) + 1 ) * 2;
      wcscpy_s( m_pwchSerialNumber.get( ), newsizew, m_strSerialNumber [ i ] );
      //newsizew = (strPBSN.GetLength() + 1) * 2;
      //wcscpy_s(m_pwchPowerBoardSerialNumber.get(), newsizew, strPBSN);


      if ( m_chkGS.GetCheck( ) == BST_UNCHECKED )
      {
        if ( m_Mes.CheckSNNO( m_pwchSerialNumber.get( ), &wszAA ) == ACK_NG )
        {
          m_stTimerRst [ i ].SetText( L"FAIL" ).SetFontSize( 14 ).SetTextColor( RED ).SetFontBold( true );
          strNG.Format( L"%s", wszAA );
          PostMessageToUpdateHistory( i, this, strNG );
          //bIsMesSuccess = false;
          m_strSerialNumber [ i ].Empty( );
        }
      }


      if ( IsFA_UITest( ) == TRUE )
      {
        strMES.Format( L"%s:%s:PASS;%s:%s:PASS", MANUL_EMPLOYEE_RST, strEMP, MANUL_DATE_RST, strLogLine );
        if ( strAllMES [ i ].GetLength( ) > 0 )
        {
          strAllMES [ i ] = strAllMES [ i ] + L";" + strMES;
        }
        else
        {
          strAllMES [ i ] = strMES;
        }
      }
      else if ( IsFA_AUTOTest( ) == TRUE )
      {
        strMES.Format( L"%s:%s:PASS;%s:%s:PASS", AUTO_EMPLOYEE_RST, strEMP, AUTO_DATE_RST, strLogLine );
        if ( strAllMES [ i ].GetLength( ) > 0 )
        {
          strAllMES [ i ] = strAllMES [ i ] + L";" + strMES;
        }
        else
        {
          strAllMES [ i ] = strMES;
        }
      }
      // Prepare ASCII MES message


      //logFile[0].Log(L"I AM HERE< NOT CRUSH YET2");
      const size_t knMesBufferSize = 1024;
      char szMesBuffer [ knMesBufferSize ];
      size_t nNumOfConvertedChar = 0;
      memset( szMesBuffer, '\0', sizeof( szMesBuffer ) );
      errno_t errnoErrorNumber = wcstombs_s( &nNumOfConvertedChar, szMesBuffer, sizeof( szMesBuffer ), strAllMES [ i ], _TRUNCATE );
      if ( errnoErrorNumber != 0 ) {
        CString strErrorMessage;
        strErrorMessage.Format( L"wcstombs_s() returns [%d]", errnoErrorNumber );
        PostMessageToUpdateHistory( i, this, strErrorMessage );
      }

      WCHAR * wszMesAckMessage = nullptr;
      // Send command-5
      //logFile[0].Log(L"I AM HERE< NOT CRUSH YET3");
      if ( m_Mes.SendResultData( szMesBuffer, &wszMesAckMessage ) == ACK_NG ) {
        CString strErrorMessage;
        strErrorMessage.Format( L"MES command-5 ack message:[%s]", wszMesAckMessage );
        PostMessageToUpdateHistory( i, this, strErrorMessage );
        bIsMesSuccess = false;
      }
      //logFile[0].Log(L"I AM HERE< NOT CRUSH YET4");
      // Send command-3
      if ( m_Mes.SendResult( m_bFinalResult [ i ], &wszMesAckMessage ) == ACK_NG ) {
        CString strErrorMessage;
        strErrorMessage.Format( L"MES command-3 ack message:[%s]", wszMesAckMessage );
        PostMessageToUpdateHistory( i, this, strErrorMessage );
        bIsMesSuccess = false;
      }
      critical_section.Unlock( );
      //logFile[0].Log(L"I AM HERE< NOT CRUSH YET5");

      if ( m_bFinalResult [ i ] && bIsMesSuccess ) {
        m_stTimerRst [ i ].SetText( L"PASS" ).SetFontSize( 14 ).SetTextColor( LIGHTGREEN ).SetFontBold( true );
      }
      else {
        m_stTimerRst [ i ].SetText( L"FAIL" ).SetFontSize( 14 ).SetTextColor( RED ).SetFontBold( true );
      }
      RepeatTestEnd( m_bFinalResult [ i ] && bIsMesSuccess );
      CString strFinalResult = ( m_bFinalResult [ i ] ) ? L"PASS" : L"FAIL";
      //CString strIsMesSuccess = (bIsMesSuccess) ? L"SUCCESS" : L"FAIL";
      CString strIsMesSuccess;
      if ( bIsMesSuccess ) {
        strIsMesSuccess = L"SUCCESS";
      }
      else {
        strIsMesSuccess = L"FAIL";
      }
      CString strLogMessage;
      strLogMessage.Format( L"test result:[%s] MES transfer:[%s]", strFinalResult, strIsMesSuccess );
      //WriteLogFile(i, strLogMessage);
      logFile [ i ].Log( strLogMessage );
      if ( m_GDM360_1_Init_Port [ i ] != 0 )
      {
        m_GDM360_1_ActiveCurrent [ i ].Exit( );
        m_GDM360_1_Init_Port [ i ] = 0;
      }
      logFile [ i ].CloseLogFile( );
      //m_fileSNLog[i].Close();
    }
    else if ( !m_strSerialNumber [ i ].IsEmpty( ) && m_bRepeatTest [ i ] )
    {
      m_stTimerRst [ i ].SetText( L"RETEST" ).SetFontSize( 14 ).SetTextColor( BLUE ).SetFontBold( true );
      CString strLogMessage;
      strLogMessage.Format( L"test result:[RETEST]" );
      PostMessageToUpdateHistory( i, this, strLogMessage );
      //m_fileSNLog[i].Close();
      logFile [ i ].CloseLogFile( );
    }
  }
  for ( int i = 0; i < 4; i++ ) {
    m_strSerialNumber [ i ].Empty( );
  }
}





// nDutIndex the index of each thread., nIndex is the index of the test item)

BOOL RadarATPTestDlg::Upload2MesMiddleResult( int nDutIndex, int nIndex, CString strItem, CString strGotValue )
{
  CString strValue = strGotValue;
  CString strMES;

  if ( m_bItemResult [ nDutIndex ][ nIndex ] )
  {
    strMES.Format( L"%s:%s:PASS", strItem, strValue );
  }
  else
  {
    strMES.Format( L"%s:%s:FAIL", strItem, strValue );
  }
  if ( strAllMES [ nDutIndex ].GetLength( ) > 0 )
  {
    strAllMES [ nDutIndex ] = strAllMES [ nDutIndex ] + L";" + strMES;
  }
  else
  {
    strAllMES [ nDutIndex ] = strMES;
  }
  m_stTestItem [ nDutIndex ].vTester [ GetStatusIndex( nDutIndex ) ].str = strMES;
  //WriteLogFile(nDutIndex, _T("----Test Result: ") + strMES);

  logFile [ nDutIndex ].Log( _T( "----Test Result: " ) + strMES );

  return TRUE;
}



BOOL RadarATPTestDlg::Upload2MesMiddleResult( int nDutIndex, int nIndex, CString strItem )
{
  CString strMES;

  if ( m_bItemResult [ nDutIndex ][ nIndex ] )
  {
    strMES.Format( L"%s::PASS", strItem );
  }
  else
  {
    strMES.Format( L"%s::FAIL", strItem );
  }
  if ( strAllMES [ nDutIndex ].GetLength( ) > 0 )
  {
    strAllMES [ nDutIndex ] = strAllMES [ nDutIndex ] + L";" + strMES;
  }
  else
  {
    strAllMES [ nDutIndex ] = strMES;
  }
  m_stTestItem [ nDutIndex ].vTester [ GetStatusIndex( nDutIndex ) ].str = strMES;
  //WriteLogFile(nDutIndex, _T("---Test Result: ") + strMES);

  try {
    logFile [ nDutIndex ].Log( _T( "---Test Result: " ) + strMES );

  }
  catch ( const std::exception & e ) {
    // Handle the exception
    std::cerr << "Exception while exiting: " << e.what( ) << std::endl;
    // You may decide to return early or take other actions based on the exception
  }
  return TRUE;
}


//BOOL RadarATPTestDlg::FlashECUTest(int nIndex, BOOL bResult)
//{
//	StopTimeCounter();
//	m_bItemResult[nIndex][FLASHECU] = bResult;
//	const int knIndex = GetStatusIndex(nIndex);
//	//�x�s���G
//	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;
//	CString updateResulst;
//	if (bResult)
//	{
//		ShowTestResult(nIndex, knIndex, L"OK", L"OK", bResult);
//		updateResulst = L"OK";// PASS";
//	}
//	else
//	{
//		ShowTestResult(nIndex, knIndex, L"OK", L"NG", bResult);
//		updateResulst = L"NG";// FAIL";
//	}
//	m_stTestItem[nIndex].vTester[knIndex].bResult = bResult;//�x�s���G
//	if (Upload2MesMiddleResult(nIndex, FLASHECU, ECU_FW_UPDATE_ERROR, updateResulst))
//	{
//		ContinueTestFlow(nIndex, bResult);
//	}
//	return TRUE;
//}


BOOL RadarATPTestDlg::FlashRADARTest( int nIndex, BOOL bResult )
{
  StopTimeCounter( );

  m_bItemResult [ nIndex ][ FLASHRADAR ] = bResult;
  const int knIndex = GetStatusIndex( nIndex );
  //�x�s���G
  m_stTestItem [ nIndex ].vTester [ GetStatusIndex( nIndex ) ].bResult = bResult;
  CString updateResulst;
  if ( bResult )
  {
    ShowTestResult( nIndex, knIndex, L"OK", L"OK", bResult );
    updateResulst = L"OK";//PASS";
  }
  else
  {
    ShowTestResult( nIndex, knIndex, L"OK", L"NG", bResult );
    updateResulst = L"NG";// FAIL";
  }
  m_stTestItem [ nIndex ].vTester [ knIndex ].bResult = bResult;//�x�s���G
  if ( Upload2MesMiddleResult( nIndex, FLASHRADAR, FLASH_RADAR_MES, updateResulst ) )
  {
    ContinueTestFlow( nIndex, bResult );
  }
  return TRUE;
}



//BOOL RadarATPTestDlg::FlashINDICATORTest(int nIndex, BOOL bResult)
//{
//	StopTimeCounter();
//	m_bItemResult[nIndex][FLASHRADAR] = bResult;
//	const int knIndex = GetStatusIndex(nIndex);
//	//�x�s���G
//	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;
//	CString updateResulst;
//	if (bResult)
//	{
//		ShowTestResult(nIndex, knIndex, L"OK", L"OK", bResult);
//		updateResulst = L"OK";//PASS";
//	}
//	else
//	{
//		ShowTestResult(nIndex, knIndex, L"OK", L"NG", bResult);
//		updateResulst = L"NG";// FAIL";
//	}
//	m_stTestItem[nIndex].vTester[knIndex].bResult = bResult;//�x�s���G
//	if (Upload2MesMiddleResult(nIndex, FLASHRADAR, FLASH_RADAR_MES, updateResulst))
//	{
//		ContinueTestFlow(nIndex, bResult);
//	}
//	return TRUE;
//}




BOOL RadarATPTestDlg::CPUVerTest( int nIndex, const CString & strCpuVersion )
{
  StopTimeCounter( );

  BOOL bResult = TRUE;
  if ( m_stTestItem [ nIndex ].strCPUVer.CompareNoCase( strCpuVersion ) == 0 )
  {
    bResult = TRUE;
  }
  else
  {
    bResult = FALSE;
  }
  m_bItemResult [ nIndex ][ CPUVER ] = bResult;
  ShowTestResult( nIndex, GetStatusIndex( nIndex ), m_stTestItem [ nIndex ].strCPUVer, strCpuVersion, bResult );

  //�x�s���G
  m_stTestItem [ nIndex ].vTester [ GetStatusIndex( nIndex ) ].bResult = bResult;
  if ( Upload2MesMiddleResult( nIndex, CPUVER, CPU_VER_RST, strCpuVersion ) )
  {
    ContinueTestFlow( nIndex, bResult );
  }
  return TRUE;
}






BOOL RadarATPTestDlg::ATPModeTest( int nIndex, BOOL bRst )
{
  CString strError;
  StopTimeCounter( );
  ShowTestResult( nIndex, GetStatusIndex( nIndex ), L"N/A", L"N/A", m_bItemResult [ nIndex ][ ATPMODE ] );

  //�x�s���G
  m_stTestItem [ nIndex ].vTester [ GetStatusIndex( nIndex ) ].bResult = m_bItemResult [ nIndex ][ ATPMODE ];
  strError = m_bItemResult [ nIndex ][ ATPMODE ] ? L"PASS" : L"Fail";
  if ( Upload2MesMiddleResult( nIndex, ATPMODE, ATP_MODE_MES, strError ) )
  {
    ContinueTestFlow( nIndex, m_bItemResult [ nIndex ][ ATPMODE ] );
  }
  return TRUE;
}


BOOL RadarATPTestDlg::Bank_0( int nIndex )
{
  StopTimeCounter( );

  const int knIndex = GetStatusIndex( nIndex );
  m_stTestItem [ nIndex ].vTester [ GetStatusIndex( nIndex ) ].bResult = m_bItemResult [ nIndex ][ BANK0 ];//�x�s���G

  if ( m_bItemResult [ nIndex ][ BANK0 ] )
  {
    ShowTestResult( nIndex, GetStatusIndex( nIndex ), L"DC0 OK", L"DC0 OK", m_bItemResult [ nIndex ][ BANK1 ] );
  }
  else
  {
    ShowTestResult( nIndex, GetStatusIndex( nIndex ), L"DC0 OK", L"DC0 NG", m_bItemResult [ nIndex ][ BANK1 ] );
  }
  if ( Upload2MesMiddleResult( nIndex, BANK0, STM_MODE0_RST, m_stTestItem [ nIndex ].m_sDCTerm [ 0 ] ) )//Send DCTerm to MES
  {
    BOOL bResult = m_bItemResult [ nIndex ][ BANK0 ];
    ContinueTestFlow( nIndex, bResult );
  }
  return TRUE;
}

BOOL RadarATPTestDlg::DataCollect( int nIndex, const CString & sRRFMode )
{
  StopTimeCounter( );

  const int knIndex = GetStatusIndex( nIndex );
  //ShowTestResult(nIndex, knIndex, L"N/A", L"N/A", bResult);//Show the test result at the test panel
  ShowTestResult( nIndex, GetStatusIndex( nIndex ), SIGNAL_TEST_START_RESPONSE + m_stTestItem [ nIndex ].strRRFMode, sRRFMode, m_bItemResult [ nIndex ][ DATACOLLECT ] );
  //�x�s���G
  m_stTestItem [ nIndex ].vTester [ GetStatusIndex( nIndex ) ].bResult = m_bItemResult [ nIndex ][ DATACOLLECT ];//�x�s���G

  //if (Upload2MesMiddleResult(nIndex, BANK0, STM_MODE0_RST, m_stTestItem[nIndex].m_sDCTerm[0]))//Send DCTerm to MES
  //{
  BOOL bResult = m_bItemResult [ nIndex ][ DATACOLLECT ];
  ContinueTestFlow( nIndex, bResult );
  //}
  return TRUE;
}

BOOL RadarATPTestDlg::Bank_1( int nIndex )
{
  StopTimeCounter( );

  const int knIndex = GetStatusIndex( nIndex );
  //�x�s���G
  m_stTestItem [ nIndex ].vTester [ GetStatusIndex( nIndex ) ].bResult = m_bItemResult [ nIndex ][ BANK1 ];//�x�s���G
  if ( m_bItemResult [ nIndex ][ BANK1 ] )
  {
    ShowTestResult( nIndex, GetStatusIndex( nIndex ), L"DC1 OK", L"DC1 OK", m_bItemResult [ nIndex ][ BANK1 ] );
  }
  else
  {
    ShowTestResult( nIndex, GetStatusIndex( nIndex ), L"DC1 OK", L"DC1 NG", m_bItemResult [ nIndex ][ BANK1 ] );
  }

  if ( Upload2MesMiddleResult( nIndex, BANK1, STM_MODE1_RST, m_stTestItem [ nIndex ].m_sDCTerm [ 1 ] ) )//Send DCTerm to MES
  {
    BOOL bResult = m_bItemResult [ nIndex ][ BANK1 ];
    ContinueTestFlow( nIndex, bResult );
  }
  return TRUE;
}

BOOL RadarATPTestDlg::STPOS_0_0Test( int nIndex, BOOL bResult )
{

  return TRUE;
}

BOOL RadarATPTestDlg::STPOS_0_1Test( int nIndex, BOOL bResult )
{


  return TRUE;
}

BOOL RadarATPTestDlg::STPOS_0_2Test( int nIndex, BOOL bResult )
{

  return TRUE;
}

BOOL RadarATPTestDlg::STPOS_0_3Test( int nIndex, BOOL bResult )
{

  return TRUE;
}

BOOL RadarATPTestDlg::STPOS_1_0Test( int nIndex, BOOL bResult )
{


  return TRUE;
}

BOOL RadarATPTestDlg::STPOS_1_1Test( int nIndex, BOOL bResult )
{


  return TRUE;
}


BOOL RadarATPTestDlg::STPOS_1_2Test( int nIndex, BOOL bResult )
{


  return TRUE;
}

BOOL RadarATPTestDlg::STPOS_1_3Test( int nIndex, BOOL bResult )
{


  return TRUE;
}

BOOL RadarATPTestDlg::STANG_0_0Test( int nIndex, BOOL bResult )
{


  return TRUE;
}

BOOL RadarATPTestDlg::STANG_0_1Test( int nIndex, BOOL bResult )
{


  return TRUE;
}

BOOL RadarATPTestDlg::STANG_0_2Test( int nIndex, BOOL bResult )
{


  return TRUE;
}

BOOL RadarATPTestDlg::STANG_0_3Test( int nIndex, BOOL bResult )
{


  return TRUE;
}

BOOL RadarATPTestDlg::STANG_1_0Test( int nIndex, BOOL bResult )
{


  return TRUE;
}

BOOL RadarATPTestDlg::STANG_1_1Test( int nIndex, BOOL bResult )
{


  return TRUE;
}

BOOL RadarATPTestDlg::STANG_1_2Test( int nIndex, BOOL bResult )
{


  return TRUE;
}

BOOL RadarATPTestDlg::STANG_1_3Test( int nIndex, BOOL bResult )
{


  return TRUE;
}

BOOL RadarATPTestDlg::STCNO_0_0Test( int nIndex, BOOL bResult )
{


  return TRUE;
}

BOOL RadarATPTestDlg::STCNO_0_1Test( int nIndex, BOOL bResult )
{


  return TRUE;
}

BOOL RadarATPTestDlg::STCNO_0_2Test( int nIndex, BOOL bResult )
{


  return TRUE;
}

BOOL RadarATPTestDlg::STCNO_0_3Test( int nIndex, BOOL bResult )
{

  return TRUE;
}

BOOL RadarATPTestDlg::STCNO_1_0Test( int nIndex, BOOL bResult )
{


  return TRUE;
}

BOOL RadarATPTestDlg::STCNO_1_1Test( int nIndex, BOOL bResult )
{


  return TRUE;
}

BOOL RadarATPTestDlg::STCNO_1_2Test( int nIndex, BOOL bResult )
{


  return TRUE;
}

BOOL RadarATPTestDlg::STCNO_1_3Test( int nIndex, BOOL bResult )
{


  return TRUE;
}

/*BOOL RadarATPTestDlg::STModeExit(int nIndex, BOOL bResult)
{
 StopTimeCounter();

 m_bItemResult[nIndex][STEXIT] = bResult;
 const int knIndex = GetStatusIndex(nIndex);
 ShowTestResult(nIndex, knIndex, SIGNAL_TEST_STOP_RESPONSE + m_stTestItem[nIndex].strSTModeExit, strID, m_bItemResult[nIndex][STEXIT]);//display the test result m_strSerialNumber[nIndex] display at the value column,ECU_WRITE_DEVICE_ID_RESPONSE display at the value column,  bResult the test result
              //ShowTestResult(nIndex, knIndex, L"N/A", L"N/A", bResult);//Show the test result at the test panel
 ShowTestResult(nIndex, knIndex, SIGNAL_TEST_STOP_RESPONSE, SIGNAL_TEST_STOP_RESPONSE, bResult);//Show the test result at the test panel
//	return TRUE;

 m_stTestItem[nIndex].vTester[knIndex].bResult = bResult;//�x�s���G
 ContinueTestFlow(nIndex, bResult);
 return TRUE;
}
*/




BOOL RadarATPTestDlg::ShowUIandContinueTest( int nIndex, DataToPass & strRst ) {
  StopTimeCounter( );
  CString strValue = strRst.strValue;
  bool bValue = strRst.bValue;
  CString  strResult = strRst.strResult;
  int testItemIndex = strRst.testItemIndex;
  CString  errorCode = strRst.errorCode;
  m_bItemResult [ nIndex ][ testItemIndex ] = bValue;
  //logFile[nIndex].Log(L"Before knIndex ShowUIandContinueTest");
  const int knIndex = GetStatusIndex( nIndex ); // the current Test Items.

  //logFile[nIndex].Log(L"ShowUIandContinueTest");
  if ( m_chkGS.GetCheck( ) == BST_UNCHECKED )
  {
    if ( _ttoi( m_strRetestCount [ nIndex ] ) < m_stTestItem [ 0 ].iRestestTime && !m_bItemResult [ nIndex ][ testItemIndex ] )
    {
      //logFile[nIndex].Log(L"Retest in ShowUIandContinueTest");
      CString strRetestFolder = L".//Retest";
      if ( !PathIsDirectory( strRetestFolder ) )
      {
        CreateDirectory( strRetestFolder, NULL );
      }
      CString strRetestPath, strRetestCount;
      strRetestPath.Format( L".//Retest//%s.txt", m_strSerialNumber [ nIndex ] );
      strRetestCount.Format( L"Retest:%d", _ttoi( m_strRetestCount [ nIndex ] ) + 1 );
      WriteFileData( strRetestPath, strRetestCount );
      m_bRepeatTest [ nIndex ] = TRUE;
    }
  }
  //logFile[nIndex].Log(L"ShowTestResult");
  ShowTestResult( nIndex, knIndex, strResult, strValue, bValue );//display the test result m_strSerialNumber[nIndex] display at the value column,ECU_WRITE_DEVICE_ID_RESPONSE display at the value column,  bResult the test result
  //logFile[nIndex].Log(L"END SHOW TEST RESULT");
  m_stTestItem [ nIndex ].vTester [ GetStatusIndex( nIndex ) ].bResult = m_bItemResult [ nIndex ][ testItemIndex ];
  if ( Upload2MesMiddleResult( nIndex, testItemIndex, errorCode, strValue ) )
  {
    //logFile[nIndex].Log(L"Upload2MesMiddleResult");
    ContinueTestFlow( nIndex, m_bItemResult [ nIndex ][ testItemIndex ] );
  }
  return TRUE;
}

BOOL RadarATPTestDlg::ShowUIOfDataCollectionandContinueTest( int nIndex, DataToPass & strRst )
{
  StopTimeCounter( );
  CString strValue = strRst.strValue;
  bool bValue = strRst.bValue;
  CString  strResult = strRst.strResult;
  int testItemIndex = strRst.testItemIndex;
  CString  errorCode = strRst.errorCode;
  m_bItemResult [ nIndex ][ testItemIndex ] = bValue;
  //logFile[nIndex].Log(L"Before knIndex ShowUIandContinueTest");
  const int knIndex = GetStatusIndex( nIndex ); // the current Test Items.

  //logFile[nIndex].Log(L"ShowUIandContinueTest");
  if ( m_chkGS.GetCheck( ) == BST_UNCHECKED )
  {
    if ( _ttoi( m_strRetestCount [ nIndex ] ) < m_stTestItem [ 0 ].iRestestTime && !m_bItemResult [ nIndex ][ testItemIndex ] )
    {
      //logFile[nIndex].Log(L"Retest in ShowUIandContinueTest");
      CString strRetestFolder = L".//Retest";
      if ( !PathIsDirectory( strRetestFolder ) )
      {
        CreateDirectory( strRetestFolder, NULL );
      }
      CString strRetestPath, strRetestCount;
      strRetestPath.Format( L".//Retest//%s.txt", m_strSerialNumber [ nIndex ] );
      strRetestCount.Format( L"Retest:%d", _ttoi( m_strRetestCount [ nIndex ] ) + 1 );
      WriteFileData( strRetestPath, strRetestCount );
      m_bRepeatTest [ nIndex ] = TRUE;
    }
  }

  //logFile[nIndex].Log(L"ShowTestResult");
  ShowTestResult( nIndex, knIndex, strResult, strValue, bValue );//display the test result m_strSerialNumber[nIndex] display at the value column,ECU_WRITE_DEVICE_ID_RESPONSE display at the value column,  bResult the test result
  //logFile[nIndex].Log(L"END SHOW TEST RESULT");
  m_stTestItem [ nIndex ].vTester [ GetStatusIndex( nIndex ) ].bResult = m_bItemResult [ nIndex ][ testItemIndex ];
  if ( Upload2MesMiddleResult( nIndex, testItemIndex, errorCode, strValue ) )
  {
    //logFile[nIndex].Log(L"Upload2MesMiddleResult");
    ContinueTestFlow( nIndex, TRUE );
  }
  return TRUE;
}








//Process to handle activecurrentTest result,strValue is the test result value
BOOL RadarATPTestDlg::ActiveCurrentTest( int nIndex, CString strValue )
{
  StopTimeCounter( );
  const double kdValue = _wtof( strValue );
  const int knIndex = GetStatusIndex( nIndex );
  BOOL bResult = TRUE;
  if ( strValue == "" )
  {
    bResult = FALSE;
  }
  else
  {
    if ( m_stTestItem [ nIndex ].dAcive_current_min < kdValue || m_stTestItem [ nIndex ].dAcive_current_max > kdValue )
    {
      bResult = FALSE;
    }
    else
    {
      bResult = TRUE;
    }
  }
  m_bItemResult [ nIndex ][ ACTIVECURRENT ] = bResult;
  CString strCriteria;
  strCriteria.Format( L"%.2lf <= VALUE <= %.2lf", m_stTestItem [ nIndex ].dAcive_current_min, m_stTestItem [ nIndex ].dAcive_current_max );
  ShowTestResult( nIndex, knIndex, strCriteria, strValue, bResult );

  //�x�s���G
  m_stTestItem [ nIndex ].vTester [ knIndex ].dValue = kdValue;
  m_stTestItem [ nIndex ].vTester [ knIndex ].bResult = bResult;
  if ( Upload2MesMiddleResult( nIndex, ACTIVECURRENT, ACTIVE_CURRENT_RST, strValue ) )
  {
    ContinueTestFlow( nIndex, bResult );
  }
  return TRUE;
}

BOOL RadarATPTestDlg::CheckCurrentTest( int nIndex, CString strValue ) // LADAR.
{
  const double kdValue = _wtof( strValue );
  const int knIndex = GetStatusIndex( nIndex );
  BOOL bResult = TRUE;
  CString sOut;


  if ( ( m_stTestItem [ nIndex ].vTester [ knIndex ].dMin > kdValue || m_stTestItem [ nIndex ].vTester [ knIndex ].dMax < kdValue ) )
  {
    bResult = FALSE;
  }
  else
  {
    bResult = TRUE;
  }
  return bResult;
}

BOOL RadarATPTestDlg::ECUActiveCurrentTest( int nIndex, CString strValue )
{
  StopTimeCounter( );
  CString sOut;
  CString strCriteria;

  const double kdValue = _wtof( strValue );
  const int knIndex = GetStatusIndex( nIndex );
  BOOL bResult;

  if ( strValue == "" )
  {
    bResult = FALSE;
  }
  else
  {
    if ( m_stTestItem [ nIndex ].dECU_Acive_current_min > kdValue || m_stTestItem [ nIndex ].dECU_Acive_current_max < kdValue )
    {
      bResult = FALSE;
    }
    else
    {
      bResult = TRUE;
    }
  }
  m_bItemResult [ nIndex ][ ECUACTIVECURRENT ] = bResult;
  strCriteria.Format( L"%.2lf <= VALUE <= %.2lf", m_stTestItem [ nIndex ].dECU_Acive_current_min, m_stTestItem [ nIndex ].dECU_Acive_current_max );
  ShowTestResult( nIndex, knIndex, strCriteria, strValue, bResult );

  //�x�s���G
  m_stTestItem [ nIndex ].vTester [ knIndex ].dValue = kdValue;
  m_stTestItem [ nIndex ].vTester [ knIndex ].bResult = bResult;
  if ( Upload2MesMiddleResult( nIndex, ECUACTIVECURRENT, ECU_ACTIVE_CURRENT_RST, strValue ) )
  {
    ContinueTestFlow( nIndex, bResult );
  }
  return TRUE;
}



BOOL RadarATPTestDlg::ReqFinishCurrentError( CString str )
{
  StopTimeCounter( );
  PostMessageToUpdateHistory( 0, this, str );
  return TRUE;
}

BOOL RadarATPTestDlg::ReqClearCurrentError( CString str )
{
  StopTimeCounter( );
  PostMessageToUpdateHistory( 0, this, str );
  return TRUE;
}

BOOL RadarATPTestDlg::IsFA_AUTOTest( void )
{
  if ( m_stTestItem [ 0 ].strLine.CompareNoCase( L"FAAUTO" ) == 0 ) {
    return TRUE;
  }
  else {
    return FALSE;
  }
}

BOOL RadarATPTestDlg::IsFA_UITest( void )
{
  if ( m_stTestItem [ 0 ].strLine.CompareNoCase( L"FAUI" ) == 0 ) {
    return TRUE;
  }
  else {
    return FALSE;
  }
}

BOOL RadarATPTestDlg::IsRADARTest( void )
{
  MessageBox( m_stTestItem [ 0 ].strLine );
  if ( m_stTestItem [ 0 ].strLine.CompareNoCase( L"RADAR" ) == 0 )
  {
    return TRUE;
  }
  else
  {
    return FALSE;
  }
}

BOOL RadarATPTestDlg::IsOSDLTest( void )
{
  if ( m_stTestItem [ 0 ].strLine.CompareNoCase( L"OSDL" ) == 0 ) {
    return TRUE;
  }
  else
  {
    return FALSE;
  }
}

BOOL RadarATPTestDlg::IsSATest( void )
{
  if ( m_stTestItem [ 0 ].strLine.CompareNoCase( L"SA" ) == 0 ) {
    return TRUE;
  }
  else {
    return FALSE;
  }
}

static const unsigned int vCRC16 [ 256 ] =
{
   0x0000, 0xC0C1, 0xC181, 0x0140, 0xC301, 0x03C0, 0x0280, 0xC241,
   0xC601, 0x06C0, 0x0780, 0xC741, 0x0500, 0xC5C1, 0xC481, 0x0440,
   0xCC01, 0x0CC0, 0x0D80, 0xCD41, 0x0F00, 0xCFC1, 0xCE81, 0x0E40,
   0x0A00, 0xCAC1, 0xCB81, 0x0B40, 0xC901, 0x09C0, 0x0880, 0xC841,
   0xD801, 0x18C0, 0x1980, 0xD941, 0x1B00, 0xDBC1, 0xDA81, 0x1A40,
   0x1E00, 0xDEC1, 0xDF81, 0x1F40, 0xDD01, 0x1DC0, 0x1C80, 0xDC41,
   0xD201, 0x12C0, 0x1380, 0xD341, 0x1100, 0xD1C1, 0xD081, 0x1040,
   0xF001, 0x30C0, 0x3180, 0xF141, 0x3300, 0xF3C1, 0xF281, 0x3240,
   0x3600, 0xF6C1, 0xF781, 0x3740, 0xF501, 0x35C0, 0x3480, 0xF441,
   0x3C00, 0xFCC1, 0xFD81, 0x3D40, 0xFF01, 0x3FC0, 0x3E80, 0xFE41,
   0xFA01, 0x3AC0, 0x3B80, 0xFB41, 0x3900, 0xF9C1, 0xF881, 0x3840,
   0x2800, 0xE8C1, 0xE981, 0x2940, 0xEB01, 0x2BC0, 0x2A80, 0xEA41,
   0xEE01, 0x2EC0, 0x2F80, 0xEF41, 0x2D00, 0xEDC1, 0xEC81, 0x2C40,
   0xE401, 0x24C0, 0x2580, 0xE541, 0x2700, 0xE7C1, 0xE681, 0x2640,
   0x2200, 0xE2C1, 0xE381, 0x2340, 0xE101, 0x21C0, 0x2080, 0xE041,
   0xA001, 0x60C0, 0x6180, 0xA141, 0x6300, 0xA3C1, 0xA281, 0x6240,
   0x6600, 0xA6C1, 0xA781, 0x6740, 0xA501, 0x65C0, 0x6480, 0xA441,
   0x6C00, 0xACC1, 0xAD81, 0x6D40, 0xAF01, 0x6FC0, 0x6E80, 0xAE41,
   0xAA01, 0x6AC0, 0x6B80, 0xAB41, 0x6900, 0xA9C1, 0xA881, 0x6840,
   0x7800, 0xB8C1, 0xB981, 0x7940, 0xBB01, 0x7BC0, 0x7A80, 0xBA41,
   0xBE01, 0x7EC0, 0x7F80, 0xBF41, 0x7D00, 0xBDC1, 0xBC81, 0x7C40,
   0xB401, 0x74C0, 0x7580, 0xB541, 0x7700, 0xB7C1, 0xB681, 0x7640,
   0x7200, 0xB2C1, 0xB381, 0x7340, 0xB101, 0x71C0, 0x7080, 0xB041,
   0x5000, 0x90C1, 0x9181, 0x5140, 0x9301, 0x53C0, 0x5280, 0x9241,
   0x9601, 0x56C0, 0x5780, 0x9741, 0x5500, 0x95C1, 0x9481, 0x5440,
   0x9C01, 0x5CC0, 0x5D80, 0x9D41, 0x5F00, 0x9FC1, 0x9E81, 0x5E40,
   0x5A00, 0x9AC1, 0x9B81, 0x5B40, 0x9901, 0x59C0, 0x5880, 0x9841,
   0x8801, 0x48C0, 0x4980, 0x8941, 0x4B00, 0x8BC1, 0x8A81, 0x4A40,
   0x4E00, 0x8EC1, 0x8F81, 0x4F40, 0x8D01, 0x4DC0, 0x4C80, 0x8C41,
   0x4400, 0x84C1, 0x8581, 0x4540, 0x8701, 0x47C0, 0x4680, 0x8641,
   0x8201, 0x42C0, 0x4380, 0x8341, 0x4100, 0x81C1, 0x8081, 0x4040
};

unsigned int RadarATPTestDlg::CRC16( void * pData, unsigned int len, unsigned int uCRC )
{
  unsigned char * pbyte = ( unsigned char * ) pData;
  uCRC = uCRC & 0xffff;
  while ( len-- )
  {
    unsigned char uIndex = uCRC ^ *pbyte++;
    uCRC = ( uCRC >> 8 ) ^ vCRC16 [ uIndex ];
  }
  return uCRC;
}



BOOL RadarATPTestDlg::FileCRC16( LPCTSTR lpszFileName, unsigned int * p_uCRC )
{
  CFile oFile;
  if ( !oFile.Open( lpszFileName, CFile::modeRead ) ) {
    return FALSE;
  }
  unsigned int uCRC;
  CByteArray fileData;
  fileData.SetSize( ( INT_PTR ) oFile.GetLength( ) );
  UINT bytesRead = oFile.Read( fileData.GetData( ), fileData.GetSize( ) );
  uCRC = CRC16( fileData.GetData( ), bytesRead, -1 );
  *p_uCRC = uCRC;
  oFile.Close( );
  return TRUE;
}




BOOL RadarATPTestDlg::FlashECU( int nIndex )
{

  FILE * file;
  int nFindToken;
  char cmd [ 4096 ] = { 0 };
  CString strECUCmd;
  CString strLog;
  CString fw;
  CString strResult;
  CString strFWPath;
  BOOL bResult;
  bResult = FALSE;
  strFWPath = m_stTestItem [ nIndex ].strMCUFilePath;
  PostMessageToUpdateHistory( nIndex, this, L"Start FW D/L!" );
  fw.Format( L"MCU_FW%d", nIndex + 1 );
  strFWPath.Replace( L"FW", fw );
  strECUCmd.Format( L"\"C:\\Program Files\\STMicroelectronics\\STM32Cube\\STM32CubeProgrammer\\bin\\STM32_Programmer_CLI.exe\" -c port=SWD sn=%s -w %s -rst", m_sSTSN [ nIndex ], strFWPath ); // for testing , need to know the sn.
  //strECUCmd.Format(L"\"C:\\Program Files\\STMicroelectronics\\STM32Cube\\STM32CubeProgrammer\\bin\\STM32_Programmer_CLI.exe\" -c port=SWD -rst -e all -w %s", strFWPath);//
  //strECUCmd.Format(L"\"C:\\Program Files\\STMicroelectronics\\STM32Cube\\STM32CubeProgrammer\\bin\\STM32_Programmer_CLI.exe\" -c port=SWD -rst  -w %s", strFWPath);//
  strLog.Format( L"MCU FW D/L CMD:%s", strECUCmd );
  //WriteLogFile(nIndex, strLog);
  logFile [ nIndex ].Log( strLog );
  if ( ( file = _wpopen( strECUCmd, _T( "r" ) ) ) != NULL )
  {
    while ( fgets( cmd, sizeof( cmd ) - 1, file ) != NULL )
    {
      strResult += cmd;
    }
    //_pclose(file);
    // Minh changed here , please check
    int result = _pclose( file );
    if ( result != -1 ) {
      PostMessageToUpdateHistory( nIndex, this, L"FLASH FIRM WARE Process exited successfully." );
    }
    else {
      PostMessageToUpdateHistory( nIndex, this, L"LASH FIRM WARE  Error occurred during closing programming process." );
    }

  }

  nFindToken = strResult.Find( L"File download complete" );
  if ( nFindToken != -1 )
  {
    PostMessageToUpdateHistory( nIndex, this, L"(Ps) FW D/L success!" );
    bResult = TRUE;
  }
  strLog.Format( L"GPS D/L Result:%s", strResult );
  //WriteLogFile(nIndex, strLog);
  logFile [ nIndex ].Log( strLog );
  return bResult;
}





//BOOL RadarATPTestDlg::FlashRADAR(int nIndex)
//{
//
//	FILE* file;
//	int nFindToken;
//	int n = 0;
//	char cmd[4096] = { 0 };
//	CString strRADARCmd;
//	CString strLog;
//	CString fw;
//	CString strResult;
//	CString strFWPath;
//	CString strUniflashPackageRoot = L".\\FW\\uniflash_windows_64\\ccs_base\\DebugServer\\bin\\DSlite1.exe flash ";
//	CString strConfigsFile = L"-c .\\FW\\awr1642.ccxml ";
//	CString	strSettings;
//	BOOL bResult;
//	bResult = FALSE;
//	n = nIndex + 1;
//	strFWPath = m_stTestItem[nIndex].strRADARFilePath;
//	strSettings.Format(L"-l .\\FW\\TI_COM%d.txt ", m_stTestItem[nIndex].nRadarComPort);
//	fw.Format(L"RADAR_FW%d", nIndex + 1);
//	strFWPath.Replace(L"FW", fw);
//	strUniflashPackageRoot.Replace(L"FW", fw);
//	strConfigsFile.Replace(L"FW", fw);
//	strSettings.Replace(L"FW", fw);
//	PostMessageToUpdateHistory(nIndex, this, L"Start RADAR FW D/L!");
//	strRADARCmd.Format(L"%s%s%s-t 150 -s VerifyAfterProgramLoad=2 -n 1 -e -f %s,1", strUniflashPackageRoot, strConfigsFile, strSettings, strFWPath);
//	strLog.Format(L"RADAR FW D/L CMD:%s", strRADARCmd);
//	//WriteLogFile(nIndex, strLog);
//	logFile[nIndex].Log(strLog);
//	strRADARCmd = L"C:\\Users\\Minh.Nguyen\\Desktop\\RadarATPTest1\\RADAR_FW1\\uniflash_windows_64\\ccs_base\\DebugServer\\bin\\DSlite1.exe flash -c C:\\Users\\Minh.Nguyen\\Desktop\\RadarATPTest1\\RADAR_FW1\\awr1642.ccxml -l C:\\Users\\Minh.Nguyen\\Desktop\\RadarATPTest1\\RADAR_FW1\\TI_COM11.txt -t 150 -s VerifyAfterProgramLoad=2 -n 1 -e -f C:\\Users\\Minh.Nguyen\\Desktop\\RadarATPTest1\\RADAR_FW1\\20231025_095527_SKU_8200_4608_4342.bin,1";
//
//	auto startTime = std::chrono::high_resolution_clock::now();
//
//	// you need to add mutext here 
//	// called FindAllDSLiteAndFlushPythonProcesses first 
//
//	 // Declare unique_lock with defer_lock to postpone locking until explicitly requested

//	if ((file = _wpopen(strRADARCmd, _T("r"))) != NULL)
//	{
//

//		// you end muxtest here
//		// you call FindAllDSLiteAndFlushPythonProcesses secondtime and find the DSlite and flushpython for the thread. 
//		while (fgets(cmd, sizeof(cmd) - 1, file) != NULL)
//		{
//			// 
//			// Check for a timeout
//			auto currentTime = std::chrono::high_resolution_clock::now();
//			auto elapsedTime = std::chrono::duration_cast<std::chrono::seconds>(currentTime - startTime).count();
//			if (elapsedTime > 70000)
//			{
//				// Timeout occurred, terminate the process and break out of the loop
//				_pclose(file);
//				PostMessageToUpdateHistory(nIndex, this, L"(Er) RADAR FW D/L Timed Out!");
//				return FALSE;
//			}
//			strResult += cmd;
//			// Check if DSlite1.exe is still running, and terminate FlashPythonSubprocess if not
//			
//
//		}
//		
//		_pclose(file);
//	}
//
//	// so if check if parent dslite PID does not exit , close flashpython with pid too 
//	//_pclose(file);
//
//	nFindToken = strResult.Find(L"Success");
//	if (nFindToken != -1)
//	{
//		PostMessageToUpdateHistory(nIndex, this, L"(Ps) RADAR FW D/L success!");
//		bResult = TRUE;
//	}
//	else
//	{
//		PostMessageToUpdateHistory(nIndex, this, L"(Er) RADAR FW D/L Fail!");
//	}
//	strLog.Format(L"RADAR D/L Result:%s", strResult);
//	//WriteLogFile(nIndex, strLog);
//	logFile[nIndex].Log(strLog);
//	return bResult;
//}



std::mutex processMutex;


// Function to find process IDs by name
std::vector<DWORD> FindProcessIdsByName( const wchar_t * processName ) {
  std::vector<DWORD> processIds;

  // Create a snapshot of all processes in the system
  HANDLE hProcessSnapshot = CreateToolhelp32Snapshot( TH32CS_SNAPPROCESS, 0 );
  if ( hProcessSnapshot != INVALID_HANDLE_VALUE ) {
    PROCESSENTRY32 pe32;
    pe32.dwSize = sizeof( pe32 );

    // Retrieve information about the first process
    if ( Process32First( hProcessSnapshot, &pe32 ) ) {
      do {
        // Check if the process name matches
        if ( _wcsicmp( pe32.szExeFile, processName ) == 0 ) {
          processIds.push_back( pe32.th32ProcessID );
        }
      } while ( Process32Next( hProcessSnapshot, &pe32 ) );
    }

    // Close the snapshot handle
    CloseHandle( hProcessSnapshot );
  }

  return processIds;
}

// Function to find all instances of DSLite and FlashPython processes
std::vector<ProcessInfo> FindAllDSLiteAndFlushPythonProcesses( ) {
  std::vector<ProcessInfo> processes;

  // Find DSLite processes
  // Find FlashPython processes

  std::vector<DWORD> flashPythonProcessIds = FindProcessIdsByName( L"FlashPythonSubprocess.exe" );
  for ( DWORD processId : flashPythonProcessIds ) {
    ProcessInfo info;
    info.dwProcessId = processId;
    wcsncpy_s( info.szProcessName, L"FlashPythonSubprocess.exe", MAX_PATH );
    processes.push_back( info );
  }

  for ( int i = 0; i < 4; i++ ) {
    CString StrDSlite;
    StrDSlite.Format( L"DSlite%d.exe", i );
    std::vector<DWORD> dsliteProcessIds = FindProcessIdsByName( StrDSlite );
    for ( DWORD processId : dsliteProcessIds ) {
      ProcessInfo info;
      info.dwProcessId = processId;
      wcsncpy_s( info.szProcessName, StrDSlite, MAX_PATH );
      processes.push_back( info );
    }
  }
  return processes;
}



//BOOL RadarATPTestDlg::FlashRADAR(int nIndex)
//{
//	BOOL bResult = FALSE;
//	CString strCPUVersion2;
//	CString strCommand;
//	CString strTmp;
//	int iReturn_Value = -1;
//	CString sOut;
//	CString csFWDirectory = _T(".\\FW\\");
//	int nRetryCount = 0;
//	int iRADAR_Port = m_stTestItem[nIndex].nRadarComPort;
//	csFWDirectory.Format(_T(".\\FW%d\\"), nIndex);
//	char arg[100] = ".\\FW\\TI_flash 1";
//	//AfxMessageBox(csFWDirectory);
//	CString csFW_BAT_Name = _T("TI_Flash.bat");
//	CString csFW_Full_Name = csFWDirectory + csFW_BAT_Name;
//	sprintf(arg, "%ls %1d %d %ls %ls", csFW_Full_Name.GetString(), nIndex, iRADAR_Port, (csFWDirectory + m_stTestItem[nIndex].strRADARFilePath).GetString(), csFWDirectory.GetString());//sRADAR_FW_FileName);
//	if (CheckTIFlashCOMBATFile(nIndex, iRADAR_Port, csFWDirectory))
//	{
//		UpdateHistory(nIndex, L"Begin Flash RADAR");
//		UpdateHistory(nIndex, L"Using " + csFWDirectory + m_stTestItem[nIndex].strRADARFilePath);
//		sOut.Format(L"Send the command ");
//		sOut += CString(arg);
//		UpdateHistory(nIndex, sOut);
//		iReturn_Value = system(arg);
//	}
//	
//	if (iReturn_Value == 0)
//	{
//		sOut.Format(L"Return Value = %d, PASS", iReturn_Value);
//		UpdateHistory(nIndex, sOut);
//		bResult = TRUE;
//	}
//	else
//	{
//		sOut.Format(L"Return Value = %d, FAIL", iReturn_Value);
//		UpdateHistory(nIndex, sOut);
//	}
//	return bResult;
//}

// current code 


// Helper function to create the TI_COM.txt file with dynamic COM port
BOOL RadarATPTestDlg::CreateTIComLogFile( const CString & filePath, int comPort, int nIndex )
{
  std::wstring comLogWPath( filePath );
  if ( std::filesystem::exists( comLogWPath ) ) {
    return TRUE; // File already exists, no need to create
  }

  logFile [ nIndex ].Log( L"TI_COM.txt file not found. Creating it..." );
  std::ofstream outFile( comLogWPath );
  if ( outFile.is_open( ) ) {
    std::stringstream ss;
    ss << "{\"Serial Connection/Cortex_R4_0\":{\"COMPort\":\"COM"
      << comPort << "\"}}";
    outFile << ss.str( );
    outFile.close( );
    logFile [ nIndex ].Log( L"TI_COM.txt file created successfully." );
    return TRUE;
  }
  else {
    logFile [ nIndex ].Log( L"ERROR: Failed to create TI_COM.txt file. Cannot proceed." );
    return FALSE;
  }
}




CString GetUniflashFormattedPath( const CString & strBasePath, int nIndex )
{
  CString strNewPath;
  CString fw;
  fw.Format( L"RADAR_FW%d", nIndex );
  strNewPath.Format( strBasePath, nIndex ); // Format the DSlite%d.exe part
  strNewPath.Replace( L"FW", fw );              // Replace the "FW" directory part
  return strNewPath;
}


void RadarATPTestDlg::TrackNewSubprocesses( int nIndex, const std::vector<ProcessInfo> & allProcessesPreviouse, const std::vector<ProcessInfo> & allProcessesAfter )
{
  // Step 1: Create a fast-lookup set (hash set) of all PIDs that existed before.
  // This makes the lookup step very fast (O(1) average time complexity).
   // Using a set of PIDs (DWORD) is faster than a set of ProcessInfo objects.
  std::unordered_set<DWORD> previousPIDs;
  previousPIDs.reserve( allProcessesPreviouse.size( ) ); // Good practice for performance

  for ( const auto & previous : allProcessesPreviouse ) {
    previousPIDs.insert( previous.dwProcessId );
  }

  // Step 2: Iterate through the 'after' list and collect only PIDs that are NOT in the 'previous' set.
  std::vector<ProcessInfo> newProcesses;
  newProcesses.reserve( allProcessesAfter.size( ) );

  for ( const auto & after : allProcessesAfter ) {
    // Look up the PID in the set. If .end() is returned, the PID is NEW.
    if ( previousPIDs.find( after.dwProcessId ) == previousPIDs.end( ) ) {
      newProcesses.push_back( after );
    }
  }

  // Step 3: Update the global tracking array for the current unit (nIndex).
  // This list now contains only the new processes that the current thread must terminate on timeout.
  // std::move avoids copying the whole vector, making it more efficient.
  globalProcesses [ nIndex ] = std::move( newProcesses );

}



BOOL RadarATPTestDlg::FlashRADAR( int nIndex ) {
  CString strUniflashPackageRoot, strConfigsFile, strSettings, strRADARCmd, strFWPath, strResult, strLog;
  // Build paths
  strUniflashPackageRoot.Format( L".\\FW\\uniflash_windows\\ccs_base\\DebugServer\\bin\\DSlite%d.exe", nIndex );
  strConfigsFile = L".\\FW\\IWR6843.ccxml ";
  strSettings.Format( L".\\FW\\TI_COM%d.txt", m_stTestItem [ nIndex ].nRadarComPort );
  strFWPath = m_stTestItem [ nIndex ].strRADARFilePath;

  strUniflashPackageRoot = GetUniflashFormattedPath( strUniflashPackageRoot, nIndex );
  strConfigsFile = GetUniflashFormattedPath( strConfigsFile, nIndex );
  strSettings = GetUniflashFormattedPath( strSettings, nIndex );
  CreateTIComLogFile( strSettings, m_stTestItem [ nIndex ].nRadarComPort, nIndex );
  strFWPath = GetUniflashFormattedPath( strFWPath, nIndex );

  strRADARCmd.Format(
    L"%s flash -t 150 -c %s -l %s -n 0 -e -f %s,1",
    strUniflashPackageRoot,
    strConfigsFile,
    strSettings,
    strFWPath
  );

  std::vector<ProcessInfo> allProcessesPreviouse;
  std::vector<ProcessInfo> allProcessesAfter;

  // Lock scope for critical section
  {
    std::lock_guard<std::mutex> lock( processMutex );
    allProcessesPreviouse = FindAllDSLiteAndFlushPythonProcesses( );
    globalFiles [ nIndex ] = nullptr;
    globalProcesses [ nIndex ].clear( );
  }
  FILE * file = _wpopen( strRADARCmd, _T( "r" ) );
  if ( file == NULL ) {
    logFile [ nIndex ].Log( L"Flash Firmware error: Failed to open process stream" );
    return FALSE;
  }
  // Store file handle under lock
  {
    std::lock_guard<std::mutex> lock( processMutex );
    globalFiles [ nIndex ] = file;
  }

  Sleep( 1500 );
  TrackNewSubprocesses( nIndex, allProcessesPreviouse, allProcessesAfter );
  char cmd [ 4096 ];
  while ( fgets( cmd, sizeof( cmd ), file ) != NULL ) {
    strResult += cmd;
  }

  int closeStatus = _pclose( file );

  // Clear file handle under lock
  {
    std::lock_guard<std::mutex> lock( processMutex );
    globalFiles [ nIndex ] = nullptr;
  }

  if ( closeStatus == -1 ) {
    logFile [ nIndex ].Log( L"Flash Firmware error: Cannot close stream" );
    int error = errno;
    if ( error == ECHILD ) {
      logFile [ nIndex ].Log( L"ECHILD: No child process associated with stream" );
    }
  }

  BOOL bResult = FALSE;
  if ( strResult.Find( L"Success" ) != -1 ) {
    PostMessageToUpdateHistory( nIndex, this, L"(Ps) RADAR FW D/L success!" );
    bResult = TRUE;
  }
  else {
    PostMessageToUpdateHistory( nIndex, this, L"(Er) RADAR FW D/L Fail!" );
  }

  strLog.Format( L"RADAR D/L Result:%s", strResult );
  logFile [ nIndex ].Log( strLog );
  return bResult;
}






BOOL RadarATPTestDlg::FlashINDICATOR( int nIndex )
{
  FILE * file;
  int nFindToken;
  char cmd [ 4096 ] = { 0 };
  CString strECUCmd;
  CString strLog;
  CString fw;
  CString strResult;
  CString strFWPath;
  BOOL bResult;
  bResult = FALSE;
  strFWPath = m_stTestItem [ nIndex ].strMCUFilePath;
  PostMessageToUpdateHistory( nIndex, this, L"Start ECU FW D/L!" );
  fw.Format( L"MCU_FW%d", nIndex + 1 );
  strFWPath.Replace( L"FW", fw );
  strECUCmd.Format( L"\"C:\\Program Files\\STMicroelectronics\\STM32Cube\\STM32CubeProgrammer\\bin\\STM32_Programmer_CLI.exe\" -c port=SWD sn=%s -w %s -rst", m_sSTSN [ nIndex ], strFWPath );
  strLog.Format( L"MCU FW D/L CMD:%s", strECUCmd );
  //WriteLogFile(nIndex, strLog);
  logFile [ nIndex ].Log( strLog );
  if ( ( file = _wpopen( strECUCmd, _T( "r" ) ) ) != NULL )
  {
    while ( fgets( cmd, sizeof( cmd ) - 1, file ) != NULL )
    {
      strResult += cmd;
    }
    int closeStatus = _pclose( file );
    if ( closeStatus == -1 ) {
      logFile [ nIndex ].Log( L"Flash Firmware error: Can not close stream, t could potentially lead to issues, such as resource leaks." );
    }
  }

  nFindToken = strResult.Find( L"File download complete" );
  if ( nFindToken != -1 )
  {
    PostMessageToUpdateHistory( nIndex, this, L"(Ps)  ECU FW D/L success!" );
    bResult = TRUE;
  }
  strLog.Format( L"GPS D/L Result:%s", strResult );
  //WriteLogFile(nIndex, strLog);
  logFile [ nIndex ].Log( strLog );
  return bResult;
}

BOOL RadarATPTestDlg::CompareChecksum( LPCTSTR lpszFileName1, LPCTSTR lpszFileName2 )
{
  unsigned int uFileCRCOriginal = 0;
  if ( !FileCRC16( lpszFileName1, &uFileCRCOriginal ) ) {
    return FALSE;
  }
  unsigned int uFileCRCCopied = 0;
  if ( !FileCRC16( lpszFileName2, &uFileCRCCopied ) ) {
    return FALSE;
  }
  if ( uFileCRCOriginal != uFileCRCCopied ) {
    return FALSE;
  }
  return TRUE;
}

void RadarATPTestDlg::GeneralErrorHandle( CString str )
{
  StopTimeCounter( );
  m_EDInfo.SetWindowText( str );
}




void RadarATPTestDlg::OnCancel( )
{
 // MessageBox( L"OnCANCEl called" );
  m_tpWorkerThreadPool.Destroy( );
  SaveUISettings( );
  for ( int i = 0; i < 4; i++ )
  {
    SavePortSettings( i );
  }
  CDialog::OnCancel( );
}

BOOL RadarATPTestDlg::PreTranslateMessage( MSG * pMsg )
{
  if ( pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_RETURN )
  {
    return TRUE;
  }
  return CDialog::PreTranslateMessage( pMsg );
}

void RadarATPTestDlg::OnBnClickedButtonAutoFillData( )
{
  m_EDStation.SetWindowText( L"1234" );
  m_EDTester.SetWindowText( L"1234567" );
  m_EDSN [ 0 ].SetWindowText( L"19H1529999RT" );
}

BOOL RadarATPTestDlg::UpdateHistory( int nIndex, const CString & strMessage )
{
  //WriteLogFile(nIndex, strMessage);
  logFile [ nIndex ].Log( strMessage );
  CString logstr;
  if ( strMessage.GetLength( ) > 0 )
  {
    logstr.Format( L"%d. " + strMessage, nIndex + 1 );
    m_strHistory += logstr;
    m_strHistory += ( "\r\n" );
    m_EDInfo.SetWindowText( m_strHistory );
    m_EDInfo.LineScroll( m_EDInfo.GetLineCount( ), 0 );
  }
  return TRUE;
}



void RadarATPTestDlg::UpdateCurrentTestItem( const CString & strCurrentTestItem )
{
  m_stCurrentTestItem.SetTextColor( static_cast< COLORREF >( 0x00960A96 ) );
  m_stCurrentTestItem.SetText( strCurrentTestItem );
}

void RadarATPTestDlg::UpdateTestProgress( const TestProgress & tpTestProgress )
{
  CString strTestProgress;
  if ( ( tpTestProgress.nFinishedItemCount == 0 ) && ( tpTestProgress.nTotalItemCount == 0 ) ) {
    m_pcTestProgress.SetPos( 0 );
  }
  else {
    m_pcTestProgress.SetRange32( 0, tpTestProgress.nTotalItemCount );
    m_pcTestProgress.SetPos( tpTestProgress.nFinishedItemCount );
    strTestProgress.Format( L"%d/%d", tpTestProgress.nFinishedItemCount, tpTestProgress.nTotalItemCount );
  }

  m_stTestProgress.SetTextColor( static_cast< COLORREF >( 0x00960A96 ) );
  m_stTestProgress.SetText( strTestProgress );
}

void RadarATPTestDlg::UpdateOpTip( const CString & strOpTip )
{
  m_stOpTip.SetTextColor( LIGHTBLUE ).SetFontSize( 14 ).SetText( strOpTip );
}

BOOL RadarATPTestDlg::PostMessageToUpdateCurrentTestItem( int nIndex, RadarATPTestDlg * pMain, const CString & strCurrentTestItem )
{
  CString sOut;
  CString * pstrCurrentTestItem = new CString( strCurrentTestItem );

  sOut.Format( _T( "%1d." ), nIndex + 1 );
  //pMain->WriteLogFile(nIndex, strCurrentTestItem);
  pMain->logFile [ nIndex ].Log( strCurrentTestItem );
  if ( m_bSequential == TRUE )
  {
    *pstrCurrentTestItem = sOut + *pstrCurrentTestItem;
  }

  if ( pMain->PostMessage( WM_UPDATE_UI, WM_UPDATE_CURRENT_TEST_ITEM, ( LPARAM ) pstrCurrentTestItem ) != 1 )
  {
    delete pstrCurrentTestItem;
    pstrCurrentTestItem = nullptr;
    return FALSE;
  }

  return TRUE;
}

BOOL RadarATPTestDlg::PostMessageToUpdateTestProgress( RadarATPTestDlg * pMain, int nFinishedItemCount, int nTotalItemCount )
{
  TestProgress * ptpTestProgress = new TestProgress( );
  ptpTestProgress->nFinishedItemCount = nFinishedItemCount;
  ptpTestProgress->nTotalItemCount = nTotalItemCount;
  if ( pMain->PostMessage( WM_UPDATE_UI, WM_UPDATE_TEST_ITEM_PROGRESS, ( LPARAM ) ptpTestProgress ) != 1 )
  {
    delete ptpTestProgress;
    ptpTestProgress = nullptr;
    return FALSE;
  }

  return TRUE;
}

BOOL RadarATPTestDlg::PostMessageToClearTestProgress( RadarATPTestDlg * pMain )
{
  TestProgress * ptpTestProgress = new TestProgress( );
  ptpTestProgress->nFinishedItemCount = 0;
  ptpTestProgress->nTotalItemCount = 0;
  if ( pMain->PostMessage( WM_UPDATE_UI, WM_UPDATE_TEST_ITEM_PROGRESS, ( LPARAM ) ptpTestProgress ) != 1 )
  {
    delete ptpTestProgress;
    ptpTestProgress = nullptr;
    return FALSE;
  }

  return TRUE;
}

BOOL RadarATPTestDlg::PostMessageToUpdateOpTip( RadarATPTestDlg * pMain, const CString & strOpTip )
{
  CString * pstrOpTip = new CString( strOpTip );
  if ( pMain->PostMessage( WM_UPDATE_UI, WM_UPDATE_OP_TIP, ( LPARAM ) pstrOpTip ) != 1 )
  {
    delete pstrOpTip;
    pstrOpTip = nullptr;
    return FALSE;
  }

  return TRUE;
}

BOOL RadarATPTestDlg::PostMessageToUpdateHistory( int nIndex, RadarATPTestDlg * pMain, const CString & strMessage )
{
  CString * pstrMessage = new CString( strMessage );
  if ( pMain->PostMessage( WM_UPDATE_UI, WM_UPDATE_HISTORY + nIndex, ( LPARAM ) pstrMessage ) != 1 )
  {
    delete pstrMessage;
    pstrMessage = nullptr;
    return FALSE;
  }

  return TRUE;
  //return TRUE;
}

void RadarATPTestDlg::ClearConfig( int nIndex )
{
  m_stTestItem [ nIndex ].nATComPort = 0;
  //m_stTestItem[nIndex].nRadarComPort = 0;
  m_stTestItem [ nIndex ].nMeterComPort_1 = 0;
  m_stTestItem [ nIndex ].nNum = 0;
  m_stTestItem [ nIndex ].nPLCComPort = 0;
  m_stTestItem [ nIndex ].nSerialNumberLength = 14;
  m_stTestItem [ nIndex ].strConfigVer.Empty( );
  m_stTestItem [ nIndex ].strDriveName.Empty( );
  m_stTestItem [ nIndex ].strCANTest.Empty( );
  m_stTestItem [ nIndex ].strConfigfileVer.Empty( );
  m_stTestItem [ nIndex ].g_strfwVer.Empty( );
  m_stTestItem [ nIndex ].strLine.Empty( );
  //m_stTestItem[nIndex].strFactory_Line.Empty();
  //m_stTestItem[nIndex].bTestResult = FALSE;
  m_stTestItem [ nIndex ].strMCUFilePath.Empty( );
  m_stTestItem [ nIndex ].strRADARFilePath.Empty( );
  m_stTestItem [ nIndex ].strMCUVer.Empty( );
  m_stTestItem [ nIndex ].strModelName.Empty( );
  m_stTestItem [ nIndex ].vTester.clear( );

  m_AtQuery [ nIndex ].nResponseTest = 0;
  m_AtQuery [ nIndex ].nSVnum = 0;
}

BOOL RadarATPTestDlg::CheckTestConnection( int nIndex )
{
  return TRUE;
}

BOOL RadarATPTestDlg::DoSuspendTestDone( int nIndex )
{
  CString strErrorMessage;

  if ( g_iSuspendTestDone > 0 )
  {
    //if (m_PLC[nIndex].ReqPowerOFF(FACTORY_PLC_CMD_POWER_OFF) == FALSE)
    if ( m_PLC [ nIndex ].ArduinoCmd( REQ_ECU_OFF, REQ_ECU_OFF_OK ) == FALSE )
    {
      strErrorMessage.Format( L"Arduino OFF command FAIL, please check relay" );
      PostMessageToUpdateHistory( nIndex, this, strErrorMessage );
      return FALSE;
    }
    /*if (m_AtQuery[nIndex].SuspendSystem() == FALSE)
    {
     return FALSE;
    }*/
  }
  return TRUE;
}
//Begin TestJob�e��Init 
BOOL RadarATPTestDlg::DoTestInitJob( int nIndex ) // tomorrow need to add here.
{

#define NO_CHECK_CONNECT 3
  //Open ECU port
  //OpenSNLogFile(nIndex, m_strSerialNumber[nIndex]);
  // Minh changed Using Logger class to easy can modify the directory and file name 
  //logFile[nIndex];
  //CString logFolder = _T("C:\\Logs");
  logFile [ nIndex ].SetLogFolder( LOG_DIRECTORY );
  CString strLogFileName;
  CTime timeCurrentTime = CTime::GetCurrentTime( );
  strLogFileName.Format( L"RADAR-%04d%02d%02d-%s.log", timeCurrentTime.GetYear( ), timeCurrentTime.GetMonth( ), timeCurrentTime.GetDay( ), m_strSerialNumber [ nIndex ] );
  logFile [ nIndex ].SetLogFileName( strLogFileName );
  logFile [ nIndex ].OpenLogFile( );
  // add for failed Log  file 
  // End Minh add 
  if ( m_AtQuery [ nIndex ].Init( m_stTestItem [ nIndex ].nATComPort ) == FALSE )//Initial ECU port
  {
    CString sOut;
    //Fail--> Show the open fail result to History column
    //UpdateHistory(nIndex, L"Init AT COM port fail.");
    sOut.Format( L"%d.ECU port COM%d Open fail.Please Check", nIndex + 1, m_stTestItem [ nIndex ].nATComPort );
    MessageBox( sOut );
    return FALSE;
  }

  if ( m_PLC_Init_Port [ nIndex ] != 0 )
  {
    m_PLC [ nIndex ].Exit( );
    m_PLC_Init_Port [ nIndex ] = 0;
  }

  if ( m_stTestItem [ nIndex ].nPLCComPort != 0 && m_PLC_Init_Port [ nIndex ] != m_stTestItem [ nIndex ].nPLCComPort )
  {
    if ( InitPLC( nIndex ) == FALSE )
    {
      CString sOut;

      //UpdateHistory(nIndex, L"PLC COM port fail.");
      sOut.Format( L"%d.Arduino COM%d port open fail!! Please Check", ( nIndex + 1 ), m_stTestItem [ nIndex ].nPLCComPort );
      MessageBox( sOut );
      return FALSE;
    }
    CString strErrorMessage;

    /*if (m_PLC[nIndex].ArduinoCmd(REQ_JIG_ON, REQ_JIG_ON_OK) == FALSE)
    {
     strErrorMessage.Format(L"Arduino JIG ON command fail, please check relay");
     PostMessageToUpdateHistory(nIndex, this, strErrorMessage);
    }
    else
    {
     strErrorMessage.Format(L"Arduino JIG ON command OK");
     PostMessageToUpdateHistory(nIndex, this, strErrorMessage);
    }
    if (m_PLC[nIndex].ArduinoCmd(REQ_ECU_ON, REQ_ECU_ON_OK) == FALSE)
    {
     strErrorMessage.Format(L"Arduino ECU ON command fail, please check relay");
     PostMessageToUpdateHistory(nIndex, this, strErrorMessage);
    }
    else
    {
     strErrorMessage.Format(L"Arduino ECU ON command OK");
     PostMessageToUpdateHistory(nIndex, this, strErrorMessage);
    }
    Sleep(3000);*/
  }
  if ( g_iCheckConnect != NO_CHECK_CONNECT ) {   //for mcu download
 //Do the Active current Port operation
    if ( m_stTestItem [ nIndex ].nMeterComPort_1 != 0 && m_GDM360_1_Init_Port [ nIndex ] != m_stTestItem [ nIndex ].nMeterComPort_1 )
    {
      if ( m_GDM360_1_Init_Port [ nIndex ] != 0 )
      {
        m_GDM360_1_ActiveCurrent [ nIndex ].Exit( );
        m_GDM360_1_Init_Port [ nIndex ] = 0;
      }
      if ( InitGDM360_1( nIndex ) == FALSE )//Open Meter and set the Meter Range
      {
        CString sOut;

        sOut.Format( L"Open GDM360 COM%d port fail! Please Check", m_stTestItem [ nIndex ].nMeterComPort_1 );
        MessageBox( sOut );
        return FALSE;
      }
      else
      {
        m_GDM360_1_Init_Port [ nIndex ] = m_stTestItem [ nIndex ].nMeterComPort_1;
      }
    }
    //Do the Dark current operation
    /*if (m_stTestItem[1].nMeterComPort_1 != 0 && m_GDM360_1_Init_Port[1] != m_stTestItem[1].nMeterComPort_1)
    {
     if (m_GDM360_1_Init_Port[1] != 0)
     {
   m_GDM360_1_ActiveCurrent[1].Exit();
   m_GDM360_1_Init_Port[1] = 0;
     }
     if (InitGDM360_1(1) == FALSE)
     {
   UpdateHistory(nIndex, L"Open GDM360 Dark fail!");
   return FALSE;
     }
     else
     {
   m_GDM360_1_Init_Port[1] = m_stTestItem[1].nMeterComPort_1;
     }
    }*/
  }

  m_bFinalResult [ nIndex ] = FALSE;
  m_bTestEnd [ nIndex ] = FALSE;
  m_iTimeOut = DEFAULT_TIME;
  CString strEMP;
  CString strStation;
  //CString strSN;
  //CString strPBSN;
  CString strNG;
  CString strTmp;
  m_stTimerRst [ nIndex ].SetText( L"" );
  //m_EDInfo.SetWindowText(L"");
  //m_EDSN[nIndex].GetWindowText(strSN);
  m_EDTester.GetWindowText( strEMP );
  m_EDStation.GetWindowText( strStation );
  if ( strStation.IsEmpty( ) )
  {
    m_EDStation.SetFocus( );
    PostMessageToUpdateHistory( nIndex, this, L"Station IsEmpty fail!" );
    return FALSE;
  }
  if ( strEMP.IsEmpty( ) )
  {
    m_EDTester.SetFocus( );
    PostMessageToUpdateHistory( nIndex, this, L"Emp IsEmpty fail!" );
    return FALSE;
  }
  if ( m_strSerialNumber [ nIndex ].IsEmpty( ) )
  {
    AfxMessageBox( _T( "�п�J�Ǹ�" ) );
    m_EDSN [ nIndex ].SetFocus( );
    return FALSE;
  }
  if ( m_strSerialNumber [ nIndex ].GetLength( ) < BAR_CODE_LENGTH_MIN )
  {
    CString sOut;

    sOut.Format( _T( "%d.�Ǹ�����%d�����T" ), nIndex, m_strSerialNumber [ nIndex ].GetLength( ) );
    AfxMessageBox( sOut );
    m_EDSN [ nIndex ].SetSel( m_strSerialNumber [ nIndex ].GetLength( ) );
    return FALSE;
  }

  strAllMES [ nIndex ].Empty( );

  // Check MES command2
  TCHAR * wszAA = NULL;
  BOOL bResult = TRUE;
  size_t newsizew = ( m_strSerialNumber [ nIndex ].GetLength( ) + 1 ) * 2;
  wcscpy_s( m_pwchSerialNumber.get( ), newsizew, L"" );
  wcscpy_s( m_pwchSerialNumber.get( ), newsizew, m_strSerialNumber [ nIndex ] );

  //newsizew = (strPBSN.GetLength() + 1) * 2;
  //wcscpy_s(m_pwchPowerBoardSerialNumber.get(), newsizew, strPBSN);
  if ( m_chkGS.GetCheck( ) == BST_UNCHECKED )
  {
    critical_section.Lock( );
    bResult = ( m_Mes.CheckSNNO( m_pwchSerialNumber.get( ), &wszAA ) == ACK_NG );
    critical_section.Unlock( );
    if ( bResult )
    {
      m_stTimerRst [ nIndex ].SetText( L"FAIL" ).SetFontSize( 14 ).SetTextColor( RED ).SetFontBold( true );
      strNG.Format( L"%s", wszAA );
      PostMessageToUpdateHistory( nIndex, this, strNG );
      return FALSE;
    }
  }



  //m_strSerialNumber[nIndex] = strSN;
  ClearAllData( nIndex );
  m_EDSN [ nIndex ].SetWindowText( m_strSerialNumber [ nIndex ] );
  m_cbAtComPort [ nIndex ].EnableWindow( FALSE );
  m_cbMeterComPort [ nIndex ].EnableWindow( FALSE );
  //m_cbMeterComPort[0].EnableWindow(FALSE);
  //m_cbMeterComPort[1].EnableWindow(FALSE);
  m_cbArduinoComPort [ nIndex ].EnableWindow( FALSE );
  m_cbRadarComPort [ nIndex ].EnableWindow( FALSE );
  m_EDSN [ nIndex ].EnableWindow( FALSE );
  //m_butSetCom.EnableWindow(FALSE);
  //m_butAutoDetectComPort.EnableWindow(FALSE);
  m_chkGS.EnableWindow( FALSE );
  m_EDStation.EnableWindow( FALSE );
  m_EDTester.EnableWindow( FALSE );
  //m_menuMain.EnablezMenuItem(ID_FILE_OPENCONFIGFILE, MF_DISABLED);
  //WriteLogFile(nIndex, strStation);
  //WriteLogFile(nIndex, strEMP);
  //WriteLogFile(nIndex, m_strSerialNumber[nIndex]);
  //CheckATPort(this);
  logFile [ nIndex ].Log( strStation );
  logFile [ nIndex ].Log( strEMP );
  logFile [ nIndex ].Log( m_strSerialNumber [ nIndex ] );

  bResult = SwitchPLC( nIndex ); //  need to check here. 
  return bResult;
}

void RadarATPTestDlg::EnablePassAndFailButtons( )
{
  //	m_butPass.EnableWindow(TRUE);
  //	m_butPass.SetFocus();
  //	m_butFail.EnableWindow(TRUE);
}

void RadarATPTestDlg::DisablePassAndFailButtons( )
{
  //	m_butPass.EnableWindow(FALSE);
  //	m_butFail.EnableWindow(FALSE);
}

void RadarATPTestDlg::EnablePassButtons( )
{
  //	m_butPass.EnableWindow(TRUE);
  //	m_butPass.SetFocus();
}

void RadarATPTestDlg::DisablePassButtons( )
{
  //	m_butPass.EnableWindow(FALSE);
}

bool RadarATPTestDlg::PrepareImageListForPassAndFail( )
{
  bool is_success = true;

  DeleteObject( m_bitmapFail.Detach( ) );
  if ( m_bitmapFail.LoadBitmap( IDB_BITMAP_FAIL ) == FALSE ) {
    is_success = false;
    AfxMessageBox( L"Load \"FAIL\" bitmap fail." ); // TODO: using LOG to replace
  }
  DeleteObject( m_bitmapPass.Detach( ) );
  if ( m_bitmapPass.LoadBitmap( IDB_BITMAP_PASS ) == FALSE ) {
    is_success = false;
    AfxMessageBox( L"Load \"PASS\" bitmap fail." ); // TODO: using LOG to replace
  }
  if ( m_imagelistPassFail.Create( 32, 32, ILC_COLOR24, 2, 2 ) == FALSE ) {
    is_success = false;
    AfxMessageBox( L"Create image list fail." ); // TODO: using LOG to replace
  }
  if ( m_imagelistPassFail.Add( &m_bitmapFail, RGB( 0, 0, 0 ) ) == -1 ) {
    is_success = false;
    AfxMessageBox( L"Add \"FAIL bitmap\" to image list fail." ); // TODO: using LOG to replace
  }
  if ( m_imagelistPassFail.Add( &m_bitmapPass, RGB( 0, 0, 0 ) ) == -1 ) {
    is_success = false;
    AfxMessageBox( L"Add \"PASS bitmap\" to image list fail." ); // TODO: using LOG to replace
  }

  return is_success;
}

void RadarATPTestDlg::PrepareTestItemsListCtrl( )//��l��Test Result panel
{
  struct ColumnWidth {
    int iItem;
    int iCriteria;
    int iValue;
    int iResult;
  } column_width;

#if defined(_DEBUG)
  column_width.iItem = 150;
  column_width.iCriteria = 85;
  column_width.iValue = 85;
  column_width.iResult = 50;
#else
  column_width.iItem = 155;
  column_width.iCriteria = 85;
  column_width.iValue = 85;
  column_width.iResult = 60;
#endif
  for ( int i = 0; i < 4; i++ )
  {
    m_listctrlTestItems [ i ].SetExtendedStyle( m_listctrlTestItems [ 0 ].GetExtendedStyle( ) | LVS_EX_SUBITEMIMAGES | LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT );
    m_listctrlTestItems [ i ].InsertColumn( 0, L"Item", 0, column_width.iItem );
    m_listctrlTestItems [ i ].InsertColumn( 1, L"Criteria", 0, column_width.iCriteria );
    m_listctrlTestItems [ i ].InsertColumn( 2, L"Value", 0, column_width.iValue );
    m_listctrlTestItems [ i ].InsertColumn( 3, L"Res", 0, column_width.iResult );
    m_listctrlTestItems [ i ].SetImageList( &m_imagelistPassFail, LVSIL_SMALL );
  }
}
//��ܴ��ն��ة�test panel
bool RadarATPTestDlg::ShowTestItems( int nIndex )
{
  LVITEMW item;
  item.mask = LVIF_TEXT | LVIF_IMAGE;

  if ( m_listctrlTestItems [ nIndex ].DeleteAllItems( ) == FALSE ) {
    return false;
  }

  for ( size_t index = 0; index < m_stTestItem [ nIndex ].vTester.size( ); ++index ) {
    item.iItem = static_cast< int >( index );
    item.iSubItem = 0;
    item.pszText = m_stTestItem [ nIndex ].vTester [ index ].strItem.GetBuffer( );
    item.iImage = -1;
    m_listctrlTestItems [ nIndex ].InsertItem( &item );
  }

  return true;
}

void RadarATPTestDlg::ShowTestResult( int nDutIndex, int nIndex, CString strCriteria, CString strValue, BOOL bResult )
{
  LVITEMW item;
  item.mask = LVIF_TEXT | LVIF_IMAGE;
  item.iImage = -1;
  item.iItem = nIndex;
  item.pszText = nullptr;

  item.iSubItem = 1;
  //item.pszText = strCriteria.GetBuffer();
  item.pszText = const_cast< LPWSTR >( strCriteria.GetString( ) );
  m_listctrlTestItems [ nDutIndex ].SetItem( &item );



  item.iSubItem = 2;
  //item.pszText = strValue.GetBuffer();
  item.pszText = const_cast< LPWSTR >( strValue.GetString( ) );
  m_listctrlTestItems [ nDutIndex ].SetItem( &item );



  item.iSubItem = 3;
  item.iImage = ( bResult ) ? 1 : 0;
  item.pszText = ( bResult ) ? L"PASS" : L"FAIL";
  m_listctrlTestItems [ nDutIndex ].SetItem( &item );
  int nItem = m_listctrlTestItems [ nDutIndex ].GetTopIndex( ) + 6;
  CRect rc;
  m_listctrlTestItems [ nDutIndex ].GetItemRect( nItem, rc, LVIR_BOUNDS );
  CSize sz( 0, ( nIndex - nItem ) * rc.Height( ) );
  m_listctrlTestItems [ nDutIndex ].Scroll( sz );
}

bool RadarATPTestDlg::InitComPortComboBoxes( )
{

  std::vector<CString> com_port_numbers;
  if ( !ListAllComPort::GetOnlyPortNumber( com_port_numbers ) ) {
    return false;
  }
  for ( int j = 0; j < 4; j++ ) {
    // Delete all items 
    for ( int i = m_cbAtComPort [ j ].GetCount( ) - 1; i >= 0; i-- )
    {
      m_cbAtComPort [ j ].DeleteString( i );
    }
    for ( int i = m_cbMeterComPort [ j ].GetCount( ) - 1; i >= 0; i-- )
    {
      m_cbMeterComPort [ j ].DeleteString( i );
    }
    for ( int i = m_cbArduinoComPort [ j ].GetCount( ) - 1; i >= 0; i-- )
    {
      m_cbArduinoComPort [ j ].DeleteString( i );
    }
    for ( int i = m_cbRadarComPort [ j ].GetCount( ) - 1; i >= 0; i-- )
    {
      m_cbRadarComPort [ j ].DeleteString( i );
    }

    /*for (int i = m_cbESPComPort[j].GetCount() - 1; i >= 0; i--)
    {
     m_cbESPComPort[j].DeleteString(i);
    }*/

    // Fill combo boxes
    m_cbAtComPort [ j ].AddString( L"0" );
    m_cbMeterComPort [ j ].AddString( L"0" );
    m_cbArduinoComPort [ j ].AddString( L"0" );
    m_cbRadarComPort [ j ].AddString( L"0" );
    //m_cbESPComPort[j].AddString(L"0");
    for ( const auto & it : com_port_numbers ) {
      m_cbAtComPort [ j ].AddString( it );
      m_cbMeterComPort [ j ].AddString( it );
      m_cbArduinoComPort [ j ].AddString( it );
      m_cbRadarComPort [ j ].AddString( it );
      //m_cbESPComPort[j].AddString(it);
    }
  }
  return true;
}

bool RadarATPTestDlg::InitXMLComboBoxes( )
{
  m_cbXML.AddString( L"8200_ATP" );
  m_cbXML.AddString( L"FA_ECU" );
  m_cbXML.AddString( L"FA_INDICATOR" );
  m_cbXML.AddString( L"FA_RADAR" );
  m_cbXML.AddString( L"SA_ECU" );
  m_cbXML.AddString( L"SA_INDICATOR" );
  m_cbXML.AddString( L"SA_RFB_RADAR" );
  m_cbXML.AddString( L"SA_RRB_RADAR" );
  return true;
}


//��combobox���o�Ucomport���Ʀr
void RadarATPTestDlg::SettingComPort( int & nComPort, CComboBox & cbComPort )
{
  CString strComPort;
  strComPort.Format( L"%d", nComPort );
  int nIndex = cbComPort.FindString( -1, strComPort );
  if ( nIndex != CB_ERR ) {
    cbComPort.SetCurSel( nIndex );
  }
  else {
    nComPort = 0;
    cbComPort.SetCurSel( 0 );
  }
}


void RadarATPTestDlg::SetXMLCombo( CString strXML, CComboBox & cbXML )
{
  CString strName;
  strName = strXML;
  CString strFileFullPath;
  TCHAR NPath [ MAX_PATH + 10 ] = L"";
  int length1, length2;
  GetCurrentDirectory( MAX_PATH, NPath );
  strFileFullPath.Format( L"%s\\XML", NPath );
  strFileFullPath = strFileFullPath + L"\\";
  int nFindToken = strName.Find( strFileFullPath );
  if ( nFindToken == 0 )
  {
    length1 = strFileFullPath.GetLength( );
    length2 = strName.GetLength( );
    //strName = strName.TrimLeft(strFileFullPath);
    strName = strName.Right( length2 - length1 );
    //UpdateHistory(L"******" + strName);
    if ( strName.Right( 5 ).CompareNoCase( L".json" ) == 0 )
      strName = strName.TrimRight( L".json" );
  }
  int nIndex = cbXML.FindString( -1, strName );
  if ( nIndex != CB_ERR ) {
    cbXML.SetCurSel( nIndex );
  }
  else {
    cbXML.SetCurSel( -1 );
  }
}

bool RadarATPTestDlg::GetComPortCurrentSelectionString( const CComboBox & cbComboBox, CString * pstrCurrentSeletionString )
{
  const int knCurrentSeletion = cbComboBox.GetCurSel( );
  if ( knCurrentSeletion == CB_ERR ) {
    return false;
  }

  cbComboBox.GetLBText( knCurrentSeletion, *pstrCurrentSeletionString );
  return true;
}





bool RadarATPTestDlg::EnterATPMode( int nIndex )
{
  bool bResult;
  CString command, sOut, atpMode;
  // need to enter ATP testMode first. 
  for ( int i = 0; i < TEST_TIMES; i++ ) {// command to ECU first
    sOut.Format( L"Enter ATP mode %s", m_stTestItem [ nIndex ].testMode );
    PostMessageToUpdateHistory( nIndex, this, sOut );
    command.Format( L"%s%s", ENTER_ATP_MODE, atpTestingModes [ m_stTestItem [ nIndex ].testMode ] );
    CString detectedErrorMessageFromECU;
    //bResult = m_AtQuery[nIndex].GetLedTestPattern(sOut, strLed);
    //bResult = m_AtQuery[nIndex].CommandToECU(atpMode, command, ENTER_ATP_MODE_RESPONSE); original
    bResult = m_AtQuery [ nIndex ].CommandToECU( atpMode, command, ENTER_ATP_MODE_RESPONSE, 3, 300 );
    if ( !bResult ) {
      //	PostMessageToUpdateHistory(nIndex, this, detectedErrorMessageFromECU);
      bResult = false;
      sOut.Format( L"ENTER ATP MODE FAILED" );
      PostMessageToUpdateHistory( nIndex, this, sOut );
      //break;

    }
    if ( bResult ) {
      if ( atpMode == atpTestingModes [ m_stTestItem [ nIndex ].testMode ] ) {
        sOut.Format( L"ENTER ATP MODE SUCCESSFULLY" );
        PostMessageToUpdateHistory( nIndex, this, sOut );
        break;
      }
    }
    else {
      sOut.Format( L"ENTER ATP MODE FAILED" );
      Sleep( 500 );
      PostMessageToUpdateHistory( nIndex, this, sOut );
    }
  }
  return  bResult;
}



BOOL RadarATPTestDlg::CheckECUPowerOn( int nIndex )
{
  CString strResult;
  BOOL bResult = FALSE;
  for ( int i = 0; i < 5; i++ )
  {
    bResult = m_AtQuery [ nIndex ].CommandToECU( strResult, ECU_FW_CHECK_CMD, ECU_FW_CHECK_RESPONSE );

    if ( bResult )
    {
      return TRUE;
    }
    else
    {
      Sleep( 1000 );
    }
  }
  return FALSE;
}

BOOL RadarATPTestDlg::PowerOffAllBoard( int nIndex )
{

  return 0;
}

BOOL RadarATPTestDlg::CheckTIFlashCOMBATFile( int nIndex, int iCOM_No, CString csFWDirectory )
{
  int iReturn_Value = 0;
  CString CsFileName;

  CFileException file_exception;
  CsFileName = csFWDirectory + L"TI_Flash.bat";
  if ( !m_file_TI_Com.Open( CsFileName, CFile::modeRead | CFile::shareExclusive | CFile::modeNoTruncate, &file_exception ) )
  {
    CString strErrorMessage;
    strErrorMessage.Format( L"TI_Flash.bat file Not exist", CsFileName, file_exception.m_cause );
    AfxMessageBox( strErrorMessage );
    m_file_TI_Com.Close( );
    return FALSE;
  }
  m_file_TI_Com.Close( );
  CsFileName.Format( L"flash_COM%d.bat", iCOM_No );
  CsFileName = csFWDirectory + CsFileName;
  if ( !m_file_TI_Com.Open( CsFileName, CFile::modeRead | CFile::shareExclusive | CFile::modeNoTruncate, &file_exception ) )
  {
    CString strErrorMessage;
    strErrorMessage.Format( L"Open TI Flash file [%s] fail: [%d]", CsFileName, file_exception.m_cause );
    AfxMessageBox( strErrorMessage );
    m_file_TI_Com.Close( );
    return FALSE;
  }
  m_file_TI_Com.Close( );
  CsFileName.Format( L"TI_COM%d.txt", iCOM_No );
  CsFileName = csFWDirectory + CsFileName;
  if ( !m_file_TI_Com.Open( CsFileName, CFile::modeRead | CFile::shareExclusive | CFile::modeNoTruncate, &file_exception ) )
  {
    CString strErrorMessage;
    strErrorMessage.Format( L"Open TI Flash file [%s] fail: [%d]", CsFileName, file_exception.m_cause );
    AfxMessageBox( strErrorMessage );
    m_file_TI_Com.Close( );
    return FALSE;
  }
  m_file_TI_Com.Close( );
  return TRUE;
}


void RadarATPTestDlg::OnEnChangeEdSerialNumber( )
{
  CString strSerialNumber;
  m_EDSN [ 0 ].GetWindowText( strSerialNumber );

  if ( m_EDSN [ 0 ].GetWindowTextLength( ) == m_stTestItem [ 0 ].nSerialNumberLength &&
       strSerialNumber != m_strSerialNumber [ 0 ] )
  {
    if ( IsFA_UITest( ) == TRUE || IsOSDLTest( ) == TRUE )
    {
      m_butStart.SetFocus( );
    }
    else // IsFA_AUTOTest() 
    {
      m_EDSN [ 1 ].SetFocus( );
      CString strSerialNumber1;
      m_EDSN [ 1 ].GetWindowText( strSerialNumber1 );
      m_EDSN [ 1 ].SetSel( 0, strSerialNumber1.GetLength( ) );
    }
    return;
  }
}

void RadarATPTestDlg::OnEnChangeEdSerialNumber2( )
{
  CString strSerialNumber;
  m_EDSN [ 1 ].GetWindowText( strSerialNumber );

  if ( m_EDSN [ 1 ].GetWindowTextLength( ) == m_stTestItem [ 1 ].nSerialNumberLength &&
       strSerialNumber != m_strSerialNumber [ 1 ] ) {
    m_EDSN [ 2 ].SetFocus( );
    CString strSerialNumber2;
    m_EDSN [ 2 ].GetWindowText( strSerialNumber2 );
    m_EDSN [ 2 ].SetSel( 0, strSerialNumber2.GetLength( ) );
    return;
  }
}
void RadarATPTestDlg::OnEnChangeEdSerialNumber3( )
{

  CString strSerialNumber;
  m_EDSN [ 2 ].GetWindowText( strSerialNumber );

  if ( m_EDSN [ 2 ].GetWindowTextLength( ) == m_stTestItem [ 2 ].nSerialNumberLength &&
       strSerialNumber != m_strSerialNumber [ 2 ] ) {
    m_EDSN [ 3 ].SetFocus( );
    CString strSerialNumber3;
    m_EDSN [ 3 ].GetWindowText( strSerialNumber3 );
    m_EDSN [ 3 ].SetSel( 0, strSerialNumber3.GetLength( ) );
    return;
  }
}

void RadarATPTestDlg::OnEnChangeEdSerialNumber4( )
{
  CString strSerialNumber;
  m_EDSN [ 3 ].GetWindowText( strSerialNumber );

  if ( m_EDSN [ 3 ].GetWindowTextLength( ) == m_stTestItem [ 3 ].nSerialNumberLength &&
       strSerialNumber != m_strSerialNumber [ 3 ] ) {
    m_butStart.SetFocus( );
    return;
  }
}

void RadarATPTestDlg::LoadUISettings( )
{
  TCHAR   szWModelText [ MAX_PATH ] = { 0 };
  CString strTmp;

  GetPrivateProfileString( _T( "COMMON" ), _T( "Station" ), _T( "" ), szWModelText, MAX_PATH, strSettingIniPath );
  if ( 0 != wcscmp( _T( "" ), szWModelText ) )
  {
    strTmp.Format( _T( "%s" ), szWModelText );
    m_EDStation.SetWindowText( strTmp );
  }
  else
  {
    m_EDStation.SetFocus( );
    return;
  }
  GetPrivateProfileString( _T( "COMMON" ), _T( "Tester" ), _T( "" ), szWModelText, MAX_PATH, strSettingIniPath );
  if ( 0 != wcscmp( _T( "" ), szWModelText ) )
  {
    strTmp.Format( _T( "%s" ), szWModelText );
    m_EDTester.SetWindowText( strTmp );
  }
  else
  {
    m_EDTester.SetFocus( );
    return;
  }
  m_EDTester.SetFocus( );
}

void RadarATPTestDlg::SaveUISettings( )
{
  CString strTmp;
  m_EDStation.GetWindowText( strTmp );
  if ( !strTmp.IsEmpty( ) )
  {
    WritePrivateProfileString( _T( "COMMON" ), _T( "Station" ), strTmp, strSettingIniPath );
  }
  m_EDTester.GetWindowText( strTmp );
  if ( !strTmp.IsEmpty( ) )
  {
    //WritePrivateProfileString(_T("COMMON"), _T("Tester"), _T(""), strSettingIniPath);
    WritePrivateProfileString( _T( "COMMON" ), _T( "Tester" ), strTmp, strSettingIniPath );
  }
}

void RadarATPTestDlg::LoadPortSettings( int nIndex )
{
  TCHAR   szWModelText [ MAX_PATH ] = { 0 };
  CString strTmp, strAT, strMeter, strPlc, sRadar, strESP;
  strAT.Format( L"AT_COM_PORT_%d", nIndex );
  strMeter.Format( L"METER_1_COM_PORT_%d", nIndex );
  strPlc.Format( L"PLC_COM_PORT_%d", nIndex );
  sRadar.Format( L"RADAR_COM_PORT_%d", nIndex );
  //strESP.Format(L"ESP_COM_PORT_%d", nIndex);

  GetPrivateProfileString( _T( "COMMON" ), strAT, _T( "" ), szWModelText, MAX_PATH, strSettingIniPath );
  if ( 0 != wcscmp( _T( "" ), szWModelText ) )
  {
    strTmp.Format( _T( "%s" ), szWModelText );
    m_stTestItem [ nIndex ].nATComPort = _ttoi( strTmp );
  }
  GetPrivateProfileString( _T( "COMMON" ), strMeter, _T( "" ), szWModelText, MAX_PATH, strSettingIniPath );
  if ( 0 != wcscmp( _T( "" ), szWModelText ) )
  {
    strTmp.Format( _T( "%s" ), szWModelText );
    m_stTestItem [ nIndex ].nMeterComPort_1 = _ttoi( strTmp );
  }
  GetPrivateProfileString( _T( "COMMON" ), strPlc, _T( "" ), szWModelText, MAX_PATH, strSettingIniPath );
  if ( 0 != wcscmp( _T( "" ), szWModelText ) )
  {
    strTmp.Format( _T( "%s" ), szWModelText );
    m_stTestItem [ nIndex ].nPLCComPort = _ttoi( strTmp );
  }
  GetPrivateProfileString( _T( "COMMON" ), sRadar, _T( "" ), szWModelText, MAX_PATH, strSettingIniPath );
  if ( 0 != wcscmp( _T( "" ), szWModelText ) )
  {
    strTmp.Format( _T( "%s" ), szWModelText );
    m_stTestItem [ nIndex ].nRadarComPort = _ttoi( strTmp );
  }
}



void RadarATPTestDlg::SavePortSettings( int nIndex )
{
  CString strTmp, strAT, strMeter, strPlc, sRadar, strESP32;
  strAT.Format( L"AT_COM_PORT_%d", nIndex );//��ECU port AT_COM_PORT_nIndex��strAT
  strMeter.Format( L"METER_1_COM_PORT_%d", nIndex );//��q�y�p port METER_1_COM_PORT_nIndex��strMeter
  strPlc.Format( L"PLC_COM_PORT_%d", nIndex ); // ��ARduino port PLC_COM_PORT_nIndex��strPlc
  sRadar.Format( L"RADAR_COM_PORT_%d", nIndex ); // ��ARduino port PLC_COM_PORT_nIndex��strPlc
  strESP32.Format( L"ESP_COM_PORT_%d", nIndex ); // ��ARduino port PLC_COM_PORT_nIndex��strPlc

  strTmp.Format( _T( "%d" ), m_stTestItem [ nIndex ].nATComPort );//��ECU port m_stTestItem[nIndex].nATComPort ��strTmp
  WritePrivateProfileString( _T( "COMMON" ), strAT, strTmp, strSettingIniPath );//Write AT_COM_PORT_nIndex = m_stTestItem[nIndex].nATComPort��setting.ini[COMMON]�B
  strTmp.Format( _T( "%d" ), m_stTestItem [ nIndex ].nMeterComPort_1 ); //��q�y�p m_stTestItem[nIndex].nMeterComPort_1 ��strTmp
  WritePrivateProfileString( _T( "COMMON" ), strMeter, strTmp, strSettingIniPath );//Write METER_1_COM_PORT_nIndex = m_stTestItem[nIndex].nMeterComport_1 ��setting.ini[COMMON]�B
  strTmp.Format( _T( "%d" ), m_stTestItem [ nIndex ].nPLCComPort );//��Arduino port m_stTestItem[nIndex].nPLCComPort ��strTmp
  WritePrivateProfileString( _T( "COMMON" ), strPlc, strTmp, strSettingIniPath );//Write PLC_COM_PORT_nIndex = m_stTestItem[nIndex].nPLCComPort ��setting.ini[COMMON]�B
  strTmp.Format( _T( "%d" ), m_stTestItem [ nIndex ].nRadarComPort );//��Radar port m_stTestItem[nIndex].nRadarComPort ��strTmp
  WritePrivateProfileString( _T( "COMMON" ), sRadar, strTmp, strSettingIniPath );//Write RADAR_COM_PORT_nIndex = m_stTestItem[nIndex].nRadarComPort ��setting.ini[COMMON]�B
  //strTmp.Format(_T("%d"), m_stTestItem[nIndex].nEspComPort);//��Radar port m_stTestItem[nIndex].nRadarComPort ��strTmp
  //WritePrivateProfileString(_T("COMMON"), strESP32, strTmp, strSettingIniPath);//Write RADAR_COM_PORT_nIndex = m_stTestItem[nIndex].nRadarComPort ��setting.ini[COMMON]�B
}

void RadarATPTestDlg::ShowXMLPath( void )

{
  CString strFWVersion;

  CString skuKeyword = L"SKU_";
  CString extractedNumber, strCommand, strRespond;
  CString radarFilePath = m_stTestItem [ 0 ].strRADARFilePath;

  // Find the position of SKU_
  int skuPos = radarFilePath.Find( skuKeyword );
  // If SKU_ is found, extract the number after it
  if ( skuPos != -1 ) {
    // Move the position to the end of SKU_
    skuPos += skuKeyword.GetLength( );

    // Extract the number (assuming it's followed by an underscore or the end of the string)
    int underscorePos = radarFilePath.Find( L"_", skuPos );
    if ( underscorePos == -1 ) {
      underscorePos = radarFilePath.GetLength( ); // Reached the end of the string
    }

    extractedNumber = radarFilePath.Mid( skuPos, underscorePos - skuPos );
    if ( extractedNumber.CompareNoCase( L"8201" ) == 0 ) {
      strCommand = L"8201 RFB";
    }
    else if ( extractedNumber.CompareNoCase( L"8200" ) == 0 ) {
      strCommand = L"8200 RRB";;

    }
    else if ( extractedNumber.CompareNoCase( L"7201" ) == 0 ) {
      strCommand = L"";
    }
    else if ( extractedNumber.CompareNoCase( L"7203" ) == 0 ) {
      strCommand = L"";
    }
    else strCommand = L"";
  }

  m_strAtpTitle.Format( L"%s  %s config set:[%s] config file path:[%s] THE [%s]", ATP_NAME, ATP_VER, m_stTestItem [ 0 ].strLine, g_strXMLFilePath, strCommand );
  SetWindowText( m_strAtpTitle );
}

void RadarATPTestDlg::OnCbnSelchangeComboAtCom( )
{
  CString strCurrentSeletion;
  m_stTestItem [ 0 ].nATComPort = ( GetComPortCurrentSelectionString( m_cbAtComPort [ 0 ], &strCurrentSeletion ) ) ? _ttoi( strCurrentSeletion ) : 0;
  SettingComPort( m_stTestItem [ 0 ].nATComPort, m_cbAtComPort [ 0 ] );
}

void RadarATPTestDlg::OnCbnSelchangeComboAtCom2( )
{
  CString strCurrentSeletion;
  m_stTestItem [ 1 ].nATComPort = ( GetComPortCurrentSelectionString( m_cbAtComPort [ 1 ], &strCurrentSeletion ) ) ? _ttoi( strCurrentSeletion ) : 0;
  SettingComPort( m_stTestItem [ 1 ].nATComPort, m_cbAtComPort [ 1 ] );
}

void RadarATPTestDlg::OnCbnSelchangeComboAtCom3( )
{
  CString strCurrentSeletion;
  m_stTestItem [ 2 ].nATComPort = ( GetComPortCurrentSelectionString( m_cbAtComPort [ 2 ], &strCurrentSeletion ) ) ? _ttoi( strCurrentSeletion ) : 0;
  SettingComPort( m_stTestItem [ 2 ].nATComPort, m_cbAtComPort [ 2 ] );
}

void RadarATPTestDlg::OnCbnSelchangeComboAtCom4( )
{
  CString strCurrentSeletion;
  m_stTestItem [ 3 ].nATComPort = ( GetComPortCurrentSelectionString( m_cbAtComPort [ 3 ], &strCurrentSeletion ) ) ? _ttoi( strCurrentSeletion ) : 0;
  SettingComPort( m_stTestItem [ 3 ].nATComPort, m_cbAtComPort [ 3 ] );
}

void RadarATPTestDlg::OnCbnSelchangeComboXML( )
{
  for ( int i = 0; i < 4; ++i ) {
    if ( m_listctrlTestItems [ i ].GetSafeHwnd( ) != NULL ) {
      m_listctrlTestItems [ i ].DeleteAllItems( );
    }
    ClearConfig( i );
  }

  CString strCurrentSeletion;
  if ( GetComPortCurrentSelectionString( m_cbXML, &strCurrentSeletion ) )
  {
    TRACE( L"GetComPortCurrentSelectionString(m_cbXML, &strCurrentSeletion) fail!" );
  }
  CString strFileFullPath;
  TCHAR NPath [ MAX_PATH + 10 ] = L"";
  GetCurrentDirectory( MAX_PATH, NPath );
  strFileFullPath.Format( L"%s\\XML", NPath );
  strFileFullPath = strFileFullPath + L"\\" + strCurrentSeletion + L".json";
  DoOpenConfig( strFileFullPath );
}

void RadarATPTestDlg::OnCbnSelchangeComboMeterCom( )
{
  CString strCurrentSeletion;
  m_stTestItem [ 0 ].nMeterComPort_1 = ( GetComPortCurrentSelectionString( m_cbMeterComPort [ 0 ], &strCurrentSeletion ) ) ? _ttoi( strCurrentSeletion ) : 0;
  SettingComPort( m_stTestItem [ 0 ].nMeterComPort_1, m_cbMeterComPort [ 0 ] );
}

void RadarATPTestDlg::OnCbnSelchangeComboMeterCom2( )
{
  CString strCurrentSeletion;
  m_stTestItem [ 1 ].nMeterComPort_1 = ( GetComPortCurrentSelectionString( m_cbMeterComPort [ 1 ], &strCurrentSeletion ) ) ? _ttoi( strCurrentSeletion ) : 0;
  SettingComPort( m_stTestItem [ 1 ].nMeterComPort_1, m_cbMeterComPort [ 1 ] );
}

void RadarATPTestDlg::OnCbnSelchangeComboMeterCom3( )
{
  CString strCurrentSeletion;
  m_stTestItem [ 2 ].nMeterComPort_1 = ( GetComPortCurrentSelectionString( m_cbMeterComPort [ 2 ], &strCurrentSeletion ) ) ? _ttoi( strCurrentSeletion ) : 0;
  SettingComPort( m_stTestItem [ 2 ].nMeterComPort_1, m_cbMeterComPort [ 2 ] );
}

void RadarATPTestDlg::OnCbnSelchangeComboMeterCom4( )
{
  CString strCurrentSeletion;
  m_stTestItem [ 3 ].nMeterComPort_1 = ( GetComPortCurrentSelectionString( m_cbMeterComPort [ 3 ], &strCurrentSeletion ) ) ? _ttoi( strCurrentSeletion ) : 0;
  SettingComPort( m_stTestItem [ 3 ].nMeterComPort_1, m_cbMeterComPort [ 3 ] );
}

void RadarATPTestDlg::OnCbnSelchangeComboRadarCom1( )
{
  CString strCurrentSeletion;
  m_stTestItem [ 0 ].nRadarComPort = ( GetComPortCurrentSelectionString( m_cbRadarComPort [ 0 ], &strCurrentSeletion ) ) ? _ttoi( strCurrentSeletion ) : 0;
  SettingComPort( m_stTestItem [ 0 ].nRadarComPort, m_cbRadarComPort [ 0 ] );
}

void RadarATPTestDlg::OnCbnSelchangeComboRadarCom2( )
{
  CString strCurrentSeletion;
  m_stTestItem [ 1 ].nRadarComPort = ( GetComPortCurrentSelectionString( m_cbRadarComPort [ 1 ], &strCurrentSeletion ) ) ? _ttoi( strCurrentSeletion ) : 0;
  SettingComPort( m_stTestItem [ 1 ].nRadarComPort, m_cbRadarComPort [ 1 ] );
}

void RadarATPTestDlg::OnCbnSelchangeComboRadarCom3( )
{
  CString strCurrentSeletion;
  m_stTestItem [ 2 ].nRadarComPort = ( GetComPortCurrentSelectionString( m_cbRadarComPort [ 2 ], &strCurrentSeletion ) ) ? _ttoi( strCurrentSeletion ) : 0;
  SettingComPort( m_stTestItem [ 2 ].nRadarComPort, m_cbRadarComPort [ 2 ] );
}

void RadarATPTestDlg::OnCbnSelchangeComboRadarCom4( )
{
  CString strCurrentSeletion;
  m_stTestItem [ 3 ].nRadarComPort = ( GetComPortCurrentSelectionString( m_cbRadarComPort [ 3 ], &strCurrentSeletion ) ) ? _ttoi( strCurrentSeletion ) : 0;
  SettingComPort( m_stTestItem [ 3 ].nRadarComPort, m_cbRadarComPort [ 3 ] );
}

void RadarATPTestDlg::OnCbnSelchangeComboArduinoCom( )
{
  CString strCurrentSeletion;
  m_stTestItem [ 0 ].nPLCComPort = ( GetComPortCurrentSelectionString( m_cbArduinoComPort [ 0 ], &strCurrentSeletion ) ) ? _ttoi( strCurrentSeletion ) : 0;
  SettingComPort( m_stTestItem [ 0 ].nPLCComPort, m_cbArduinoComPort [ 0 ] );
}

void RadarATPTestDlg::OnCbnSelchangeComboArduinoCom2( )
{
  CString strCurrentSeletion;
  m_stTestItem [ 1 ].nPLCComPort = ( GetComPortCurrentSelectionString( m_cbArduinoComPort [ 1 ], &strCurrentSeletion ) ) ? _ttoi( strCurrentSeletion ) : 0;
  SettingComPort( m_stTestItem [ 1 ].nPLCComPort, m_cbArduinoComPort [ 1 ] );
}

void RadarATPTestDlg::OnCbnSelchangeComboArduinoCom3( )
{
  CString strCurrentSeletion;
  m_stTestItem [ 2 ].nPLCComPort = ( GetComPortCurrentSelectionString( m_cbArduinoComPort [ 2 ], &strCurrentSeletion ) ) ? _ttoi( strCurrentSeletion ) : 0;
  SettingComPort( m_stTestItem [ 2 ].nPLCComPort, m_cbArduinoComPort [ 2 ] );
}

void RadarATPTestDlg::OnCbnSelchangeComboArduinoCom4( )
{
  CString strCurrentSeletion;
  m_stTestItem [ 3 ].nPLCComPort = ( GetComPortCurrentSelectionString( m_cbArduinoComPort [ 3 ], &strCurrentSeletion ) ) ? _ttoi( strCurrentSeletion ) : 0;
  SettingComPort( m_stTestItem [ 3 ].nPLCComPort, m_cbArduinoComPort [ 3 ] );
}



void RadarATPTestDlg::OnBnClickedButtonSetCom( )
{
  auto GetCurrentSeletionString = [ ] ( const CComboBox & cbComboBox, CString * pstrCurrentSeletionString ) -> bool {
    const int knCurrentSeletion = cbComboBox.GetCurSel( );
    if ( knCurrentSeletion == CB_ERR ) {
      return false;
    }

    cbComboBox.GetLBText( knCurrentSeletion, *pstrCurrentSeletionString );

    return true;
  };

  CString strCurrentSeletion;
  for ( int i = 0; i < 4; i++ )
  {
    m_stTestItem [ i ].nATComPort = ( GetCurrentSeletionString( m_cbAtComPort [ i ], &strCurrentSeletion ) ) ? _ttoi( strCurrentSeletion ) : 0;
    SettingComPort( m_stTestItem [ i ].nATComPort, m_cbAtComPort [ i ] );

    m_stTestItem [ i ].nMeterComPort_1 = ( GetCurrentSeletionString( m_cbMeterComPort [ i ], &strCurrentSeletion ) ) ? _ttoi( strCurrentSeletion ) : 0;
    SettingComPort( m_stTestItem [ i ].nMeterComPort_1, m_cbMeterComPort [ i ] );

    m_stTestItem [ i ].nPLCComPort = ( GetCurrentSeletionString( m_cbArduinoComPort [ i ], &strCurrentSeletion ) ) ? _ttoi( strCurrentSeletion ) : 0;
    SettingComPort( m_stTestItem [ i ].nPLCComPort, m_cbArduinoComPort [ i ] );

    //m_stTestItem[i].nEspComPort = (GetCurrentSeletionString(m_cbESPComPort[i], &strCurrentSeletion)) ? _ttoi(strCurrentSeletion) : 0;
    //SettingComPort(m_stTestItem[i].nEspComPort, m_cbESPComPort[i]);
  }
}



void RadarATPTestDlg::OnMenuClickedOpenConfig( )
{
  CFileDialog fdFilePicker( TRUE, L"xml" );
  if ( fdFilePicker.DoModal( ) == IDCANCEL ) {
    return;
  }

  CString strFileFullPath = fdFilePicker.GetPathName( );
  DoOpenConfig( strFileFullPath );
}


void RadarATPTestDlg::DoOpenConfig( CString strFileFullPath )
{

  if ( !ReadConfigFile( strFileFullPath ) ) {
    AfxMessageBox( L"Read config file fail." );
    return;
  }

  g_strXMLFilePath = strFileFullPath;
  WritePrivateProfileString( _T( "COMMON" ), _T( "XML" ), g_strXMLFilePath, strSettingIniPath );
  SetXMLCombo( g_strXMLFilePath, m_cbXML );
  ShowXMLPath( );
  for ( int i = 0; i < 4; i++ )
  {
    ShowTestItems( i );
  }
  if ( IsFA_UITest( ) == TRUE || IsOSDLTest( ) == TRUE )
  {
    m_EDSN [ 1 ].ShowWindow( SW_HIDE );
    m_EDSN [ 2 ].ShowWindow( SW_HIDE );
    m_EDSN [ 3 ].ShowWindow( SW_HIDE );
    m_stSN [ 1 ].ShowWindow( SW_HIDE );
    m_stSN [ 2 ].ShowWindow( SW_HIDE );
    m_stSN [ 3 ].ShowWindow( SW_HIDE );
    m_cbMeterComPort [ 0 ].ShowWindow( SW_SHOW );
    m_cbMeterComPort [ 1 ].ShowWindow( SW_SHOW );
  }
  else // IsFA_AUTOTest() 
  {
    m_EDSN [ 1 ].ShowWindow( SW_SHOW );
    m_EDSN [ 2 ].ShowWindow( SW_SHOW );
    m_EDSN [ 3 ].ShowWindow( SW_SHOW );
    m_stSN [ 1 ].ShowWindow( SW_SHOW );
    m_stSN [ 2 ].ShowWindow( SW_SHOW );
    m_stSN [ 3 ].ShowWindow( SW_SHOW );
    //m_cbMeterComPort[0].ShowWindow(SW_HIDE);
    //m_cbMeterComPort[1].ShowWindow(SW_HIDE);
    m_stTestItem [ 0 ].nMeterComPort_1 = 0;
    m_stTestItem [ 1 ].nMeterComPort_1 = 0;
  }

  if ( !InitComPortComboBoxes( ) ) {
    AfxMessageBox( L"Scan and list all COM port fail. Please check this PC." );
    return;
  }

  for ( int i = 0; i < 4; i++ )
  {
    LoadPortSettings( i );
    SettingComPort( m_stTestItem [ i ].nATComPort, m_cbAtComPort [ i ] );
    SettingComPort( m_stTestItem [ i ].nMeterComPort_1, m_cbMeterComPort [ i ] );
    SettingComPort( m_stTestItem [ i ].nPLCComPort, m_cbArduinoComPort [ i ] );
    SettingComPort( m_stTestItem [ i ].nRadarComPort, m_cbRadarComPort [ i ] );
    //SettingComPort(m_stTestItem[i].nEspComPort, m_cbESPComPort[i]);
  }
}

void RadarATPTestDlg::OnMenuClickedExit( )
{
  OnCancel( );
}

UINT ThreadDoRepeatTest( LPVOID lParam )
{
  CString sss;
  int iii = 1;
  RadarATPTestDlg * pMain = ( RadarATPTestDlg * ) lParam;
  while ( g_iRepeatCounter > 0 )
  {
    if ( g_iTestingFlag == 0 )
    {
      pMain->m_EDSN [ 0 ].SetWindowText( L"11111111111111" );
      pMain->m_EDSN [ 1 ].SetWindowText( L"22222222222222" );
      pMain->m_EDSN [ 2 ].SetWindowText( L"33333333333333" );
      pMain->m_EDSN [ 3 ].SetWindowText( L"44444444444444" );
      if ( g_iRepeatReboot > 0 )
      {
        //pMain->m_AtQuery[0].SystemReset();
      }

      pMain->OnBnClickedButtonStart( );
      g_iRepeatCounter--;
      iii++;
      sss.Format( L"Repeat Test [%d] pass:%d", iii, g_iPassTimes );
      pMain->PostMessageToUpdateOpTip( pMain, sss );
    }
    Sleep( 1000 );
  }
  while ( g_iTestingFlag != 0 )
  {
    Sleep( 1000 );
  }
  g_iRepeatStart = 0;
  g_iRepeatCounter = g_iRepeatTimes;
  sss.Empty( );
  pMain->PostMessageToUpdateOpTip( pMain, sss );
  sss.Format( L"Repeat Test  is done!\ntotal test = %d\ntotal pass = %d\ntotal fail = %d", iii, g_iPassTimes, iii - g_iPassTimes );
  g_iPassTimes = 0;
  AfxMessageBox( sss );
  return 0;
}

void RadarATPTestDlg::RepeatTestInit( void )
{
  g_iRepeatTimes = GetPrivateProfileInt( _T( "REPEAT_SYSTEM" ), _T( "Repeat" ), 0, strSettingIniPath );
  g_iRepeatReboot = GetPrivateProfileInt( _T( "REPEAT_SYSTEM" ), _T( "Reboot" ), 0, strSettingIniPath );
  g_iRepeatCounter = g_iRepeatTimes;
  g_iRepeatStart = 0;
  g_iPassTimes = 0;
  if ( g_iRepeatTimes > 0 )
  {
    CString sss;
    sss.Format( L"Repeat Test [total=%d]", g_iRepeatTimes );
    PostMessageToUpdateOpTip( this, sss );
  }
}


void RadarATPTestDlg::RepeatTestEnd( BOOL p_result )
{
  g_iTestingFlag = 0;
  if ( p_result )
  {
    g_iPassTimes++;
  }
}

void RadarATPTestDlg::RepeatTestBreak( void )
{
  g_iTestingFlag = 0;
  g_iRepeatCounter = 0;
}



void RadarATPTestDlg::OnBnClickedButton2( )
{
  // TODO: Add your control notification handler code here
  //m_butCheck.EnableWindow(FALSE);
  g_bCheckDone = TRUE;
  m_butCheck.EnableWindow( FALSE );
}

LRESULT RadarATPTestDlg::OnDeviceChange( WPARAM wparam, LPARAM lparam )
{
  CString logstr;
  if ( DBT_DEVICEARRIVAL == wparam || DBT_DEVICEREMOVECOMPLETE == wparam )
  {
    PDEV_BROADCAST_HDR pHdr = ( PDEV_BROADCAST_HDR ) lparam;
    PDEV_BROADCAST_DEVICEINTERFACE pDevInf;
    PDEV_BROADCAST_HANDLE pDevHnd;
    PDEV_BROADCAST_OEM pDevOem;
    PDEV_BROADCAST_PORT pDevPort;

    switch ( pHdr->dbch_devicetype )
    {
    case DBT_DEVTYP_DEVICEINTERFACE:
      pDevInf = ( PDEV_BROADCAST_DEVICEINTERFACE ) pHdr;
      //UpdateDevice(pDevInf, wparam);
      break;

    case DBT_DEVTYP_HANDLE:
      pDevHnd = ( PDEV_BROADCAST_HANDLE ) pHdr;
      break;

    case DBT_DEVTYP_OEM:
      pDevOem = ( PDEV_BROADCAST_OEM ) pHdr;
      break;

    case DBT_DEVTYP_PORT:
      pDevPort = ( PDEV_BROADCAST_PORT ) pHdr;
      break;
    }
  }
  return 0;
}


BOOL RadarATPTestDlg::ResetArduino( int nIndex )
{
  CString sOut;
  BOOL bResult = TRUE;

  if ( m_PLC [ nIndex ].ArduinoCmd( REQ_ECU_OFF, REQ_ECU_OFF_OK ) == FALSE )//Set Arduino Reset Mode
 //if (pMain->m_PLC[nIndex].ArduinoCmd(FACTORY_PLC_CMD_POWER_OFF, FACTORY_PLC_CMD_POWER_OFF_OK) == FALSE)//Set Arduino Reset Mode
  {
    sOut.Format( L"(Er)Arduino ECU_OFF fail, please check relay" );
    PostMessageToUpdateHistory( nIndex, this, sOut );
    bResult = FALSE;
  }
  else
  {
    sOut.Format( L"(Ps)Arduino ECU_OFF OK" );
    PostMessageToUpdateHistory( nIndex, this, sOut );
  }
  Sleep( 1000 );
  if ( m_PLC [ nIndex ].ArduinoCmd( REQ_ECU_ON, REQ_ECU_ON_OK ) == FALSE )//Set Arduino ECU ON Mode
  {
    sOut.Format( L"(Er)Arduino ECU_ON fail, please check relay" );
    PostMessageToUpdateHistory( nIndex, this, sOut );
    bResult = FALSE;
  }
  return true;
}



BOOL RadarATPTestDlg::ResetArduinoNoEnterATPmode( int nIndex )
{
  CString sOut;
  BOOL bResult = TRUE;

  if ( m_PLC [ nIndex ].ArduinoCmd( REQ_ECU_OFF, REQ_ECU_OFF_OK ) == FALSE )//Set Arduino Reset Mode
  {
    sOut.Format( L"(Er)Arduino ECU_OFF fail, please check relay" );
    PostMessageToUpdateHistory( nIndex, this, sOut );
    bResult = FALSE;
  }
  else
  {
    sOut.Format( L"(Ps)Arduino ECU_OFF OK" );
    PostMessageToUpdateHistory( nIndex, this, sOut );
  }
  Sleep( 1000 );
  if ( m_PLC [ nIndex ].ArduinoCmd( REQ_ECU_ON, REQ_ECU_ON_OK ) == FALSE )//Set Arduino ECU ON Mode
  {
    sOut.Format( L"(Er)Arduino ECU_ON fail, please check relay" );
    PostMessageToUpdateHistory( nIndex, this, sOut );
    bResult = FALSE;
  }
  else
  {
    //bResult = CheckECUPowerOn(nIndex);
    if ( bResult ) {
      sOut.Format( L"(Ps)Arduino ECU_ON OK" );
      PostMessageToUpdateHistory( nIndex, this, sOut );
    }
    else {
      sOut.Format( L"(Er)Arduino ECU_ON fail, please check relay" );
      PostMessageToUpdateHistory( nIndex, this, sOut );
    }
  }
  //EnterATPMode(nIndex);
  return bResult;
}




BOOL RadarATPTestDlg::SwitchPLC( int nIndex )
{
  CString strErrorMessage;
  BOOL bResult = FALSE;
  bResult = m_PLC [ nIndex ].ArduinoCmd( REQ_ECU_ON, REQ_ECU_ON_OK );
  if ( !bResult )
  {
    strErrorMessage.Format( L"(Er)Arduino ECU ON command fail, please check relay" );
    PostMessageToUpdateHistory( nIndex, this, strErrorMessage );
    //bResult = FALSE;
  }
  else
  {
    strErrorMessage.Format( L"(Ps)Arduino ECU ON command OK" );
    PostMessageToUpdateHistory( nIndex, this, strErrorMessage );

  }
  return bResult;
}

BOOL RadarATPTestDlg::CheckPowerON( int nIndex )
{
  int retrycount = TEST_TIMES;
  BOOL bResult = FALSE;
  string str;
  CString strResult;
  CString sOut;
  Sleep( 3000 );
  do
  {
    if ( !m_AtQuery [ nIndex ].ReadDataFromSOC( strResult ) )
    {
      TRACE( L"ReadDataFromSOC fail !" );
    }
    sOut.Format( _T( "Send %s to ECU" ), ATP_MODE_CMD );
    PostMessageToUpdateHistory( nIndex, this, sOut );//Send to History
    bResult = m_AtQuery [ nIndex ].CheckATPMode( );
    if ( !bResult )
    {
      PostMessageToUpdateHistory( nIndex, this, L"(Er)Check ATPMode Fail,Retry!" );
    }
    else
    {
      PostMessageToUpdateHistory( nIndex, this, L"(Ps)Check ATPMode Pass!" );
      bResult = m_AtQuery [ nIndex ].CheckCANTest( );
      if ( bResult )
      {
        PostMessageToUpdateHistory( nIndex, this, L"(Ps)Check CANTest Pass!" );
        break;
      }
      else
      {
        PostMessageToUpdateHistory( nIndex, this, L"(Er)Check CANTest Fail,Retry!" );
      }
    }
    retrycount--;
  } while ( retrycount > 0 );
  return bResult;
}


BOOL RadarATPTestDlg::ResetRAR( int nIndex )
{
  BOOL bResult = TRUE;
  if ( ResetArduino( nIndex ) )
  {
    PostMessageToUpdateHistory( nIndex, this, L"(Ps)Reset Arduino Pass!" );
  }
  else
  {
    PostMessageToUpdateHistory( nIndex, this, L"(Er)Reset Arduino Fail,Retry!" );
    bResult = FALSE;
  }
  return bResult;
}


BOOL RadarATPTestDlg::GetFileData( LPCTSTR lpszFileName, CString & strResult )
{
  CFile OpenFile;
  if ( !OpenFile.Open( lpszFileName, CFile::modeRead ) )
  {
    return FALSE;
  }
  CByteArray fileData;
  fileData.SetSize( ( INT_PTR ) OpenFile.GetLength( ) );
  UINT bytesRead = OpenFile.Read( fileData.GetData( ), fileData.GetSize( ) );
  CString sss( fileData.GetData( ) );
  strResult = sss.Left( bytesRead );
  OpenFile.Close( );
  return TRUE;
}

BOOL RadarATPTestDlg::WriteFileData( LPCTSTR lpszFileName, CString strResult )
{
  CStdioFile file;
  file.Open( lpszFileName, CFile::modeCreate | CFile::modeWrite );
  file.Seek( 0, CFile::end );
  file.WriteString( strResult );
  file.Close( );
  return TRUE;
}

void RadarATPTestDlg::HandleButtonClick( int nIndex, bool result )
{

  /*if ( !userSelectedLedCheckResult [ nIndex ] ) {
    led_indicator [ nIndex ] = result;
    userSelectedLedCheckResult [ nIndex ] = true;
  }*/
}




void RadarATPTestDlg::OnBnClickedP1( )
{
  //HandleButtonClick( 0, TRUE );
  // TODO: Add your control notification handler code here
  ledIndicatorResult [ 0 ] = I_PASS;
}


void RadarATPTestDlg::OnBnClickedF1( )
{
  //HandleButtonClick( 0, FALSE );
  ledIndicatorResult [ 0 ] = I_FAIL;
}


void RadarATPTestDlg::OnBnClickedP2( )
{
  //HandleButtonClick( 1, true );
  ledIndicatorResult [ 1 ] = I_PASS;

}


void RadarATPTestDlg::OnBnClickedF2( )
{
  ledIndicatorResult [ 1 ] = I_FAIL;
  //HandleButtonClick( 1, false );
  // TODO: Add your control notification handler code here
}


void RadarATPTestDlg::OnBnClickedP3( )
{
  ledIndicatorResult [ 2 ] = I_PASS;
  // HandleButtonClick( 2, true );
  // TODO: Add your control notification handler code here
}


void RadarATPTestDlg::OnBnClickedF3( )
{
  //HandleButtonClick( 2, false );
  // TODO: Add your control notification handler code here
  ledIndicatorResult [ 2 ] = I_FAIL;
}


void RadarATPTestDlg::OnBnClickedP4( )
{

  ledIndicatorResult [ 3 ] = I_PASS;
  //HandleButtonClick( 3, true );
  // TODO: Add your control notification handler code here
}


void RadarATPTestDlg::OnBnClickedF4( )
{
  ledIndicatorResult [ 3 ] = I_FAIL;
  //HandleButtonClick( 3, false );
  // TODO: Add your control notification handler code here
}

void RadarATPTestDlg::CheckDT_G0_0( int nIndex, RadarATPTestDlg * pMain )
{
  pMain->m_tpWorkerThreadPool.Run( ThreadCheckDT_G0_0, ( LPVOID ) pMain, nIndex, Low );
}

void RadarATPTestDlg::CheckDT_G0_1( int nIndex, RadarATPTestDlg * pMain )
{
  pMain->m_tpWorkerThreadPool.Run( ThreadCheckDT_G0_1, ( LPVOID ) pMain, nIndex, Low );
}

void RadarATPTestDlg::CheckDT_G0_2( int nIndex, RadarATPTestDlg * pMain )
{
  pMain->m_tpWorkerThreadPool.Run( ThreadCheckDT_G0_2, ( LPVOID ) pMain, nIndex, Low );
}

void RadarATPTestDlg::CheckDT_G1_0( int nIndex, RadarATPTestDlg * pMain ) // Corresponds to original DT_8201_G0_0
{
  pMain->m_tpWorkerThreadPool.Run( ThreadCheckDT_G1_0, ( LPVOID ) pMain, nIndex, Low );
}

void RadarATPTestDlg::CheckDT_G1_1( int nIndex, RadarATPTestDlg * pMain ) // Corresponds to original DT_8201_G0_1
{
  pMain->m_tpWorkerThreadPool.Run( ThreadCheckDT_G1_1, ( LPVOID ) pMain, nIndex, Low );
}

void RadarATPTestDlg::CheckDT_G1_2( int nIndex, RadarATPTestDlg * pMain ) // Corresponds to original DT_8201_G0_2
{
  pMain->m_tpWorkerThreadPool.Run( ThreadCheckDT_G1_2, ( LPVOID ) pMain, nIndex, Low );
}

void RadarATPTestDlg::CheckDT_G2_0( int nIndex, RadarATPTestDlg * pMain ) // Corresponds to original DT_8201_G1_0
{
  pMain->m_tpWorkerThreadPool.Run( ThreadCheckDT_G2_0, ( LPVOID ) pMain, nIndex, Low );
}

void RadarATPTestDlg::CheckDT_G2_1( int nIndex, RadarATPTestDlg * pMain ) // Corresponds to original DT_8201_G1_1
{
  pMain->m_tpWorkerThreadPool.Run( ThreadCheckDT_G2_1, ( LPVOID ) pMain, nIndex, Low );
}

void RadarATPTestDlg::CheckDT_G2_2( int nIndex, RadarATPTestDlg * pMain ) // Corresponds to original DT_8201_G1_2
{
  pMain->m_tpWorkerThreadPool.Run( ThreadCheckDT_G2_2, ( LPVOID ) pMain, nIndex, Low );
}
