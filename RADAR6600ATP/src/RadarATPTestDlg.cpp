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
#include "CSmtp.h"
#include <iostream>
#include <regex>
#include <chrono>
//#include "byte_order_reverser.h"
#define LOG_DIRECTORY L"RADAR_LOG"
#define RADAR_FAILED_LOG L"RADAR_FAILED_LOG"
#ifdef _DEBUG
#define WRITE_LOG_IN_DEBUG_BUILD(pMain, strLogMessage) (pMain->WriteLogFile(strLogMessage))
#else
#define WRITE_LOG_IN_DEBUG_BUILD(pMain, strLogMessage)
#endif
DWORD WINAPI ThreadCheckMCUVer(LPVOID lParam);
DWORD WINAPI ThreadCheckFlashECU(LPVOID lParam);
DWORD WINAPI ThreadCheckEcuGpioTest(LPVOID lParam);
DWORD WINAPI ThreadCheckCANTest(LPVOID lParam);
DWORD WINAPI ThreadCheckEcuR322LoopTest(LPVOID lParam);
DWORD WINAPI ThreadCheckECUActiveCurrentRst(LPVOID lParam);
DWORD WINAPI ThreadCheckFlashRADAR(LPVOID lParam);
DWORD WINAPI ThreadCheckCPUVer(LPVOID lParam);
DWORD WINAPI ThreadCheckActiveCurrentRst(LPVOID lParam);
DWORD WINAPI ThreadCheckFlashINDICATOR(LPVOID lParam);
DWORD WINAPI ThreadCheckIndicatorVer(LPVOID lParam);
// Removed: ThreadCheckLeds
DWORD WINAPI ThreadCheckBuzzerMode(LPVOID lParam);
DWORD WINAPI ThreadCheckIndicatorActiveCurrentRst(LPVOID lParam);

CString strAllMES[4];
CString strSettingIniPath = _T(".\\Setting.ini");//Read parameter from current directory's setting.ini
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

RadarATPTestDlg::RadarATPTestDlg(CWnd* pParent /*=NULL*/)
	: CDialog(RadarATPTestDlg::IDD, pParent)
{
	//OpenLogFile();

	for (int i = 0; i < NO_OF_TEST_PANEL; i++)
	{
		m_AtQuery[i].SetRadarATPTestDlgPtr(this);
		m_PLC[i].SetRadarATPTestDlgPtr(this);
		m_nStatusIndex[i] = 0;
	}

	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	m_iTimeOut = DEFAULT_TIME;
	m_bfTimeOutFlag = FALSE;
	m_strAtpTitle.Empty();

	for (auto& it : m_bfClick) {
		it = I_INI;
	}
	for (int i = 0; i < NO_OF_TEST_PANEL; i++)
	{
		for (auto& it : m_bItemResult[i]) {
			it = TRUE;
		}

	}
	atpTestingModes[L"Normal"] = "1";
	atpTestingModes[L"SA"] = "2";
	atpTestingModes[L"FA"] = "3";
	FunctionIndexTable[L"RADAR_FW_CHECK"] = CPUVER;
	FunctionIndexTable[L"ECU_FW_CHECK"] = MCUVER;
	FunctionIndexTable[L"BUZZERMODE"] = BUZZERMODE;
  // removed LEDCHECK
	FunctionIndexTable[L"INDICATOR_FW_CHECK"] = INDICATORVER;
	FunctionIndexTable[L"INDICATOR_SN_WRITE"] = INDICATORWSN;
	FunctionIndexTable[L"INDICATOR_SN_READ"] = INDICATORRSN;
	FunctionIndexTable[L"INDICATOR_FW_UPDATE"] = FLASHINDICATOR;
	FunctionIndexTable[L"RADAR_FW_UPDATE"] = FLASHRADAR;
	FunctionIndexTable[L"ECU_FW_UPDATE"] = FLASHECU;
	FunctionIndexTable[L"MIX_TEST"] = MIXTEST;//
	FunctionIndexTable[L"CAN_TEST"] = CANTEST;
	FunctionIndexTable[L"ATP_MODE"] = ATPMODE;
	FunctionIndexTable[L"ACTIVE_CURRENT"] = ACTIVECURRENT; // Ladar.
	FunctionIndexTable[L"INDICATOR_ACTIVE_CURRENT"] = INDICATORACTIVECURRENT; // Ladar.
	FunctionIndexTable[L"ECU_ACTIVE_CURRENT"] = ECUACTIVECURRENT;
	FunctionIndexTable[L"ECU_SN_WRITE"] = WSN;
	FunctionIndexTable[L"ECU_SN_CHECK"] = RSN;
	FunctionIndexTable[L"ECU_GPIO_LOOP_TEST"] = ECUGPIOLOOPTEST;
	FunctionIndexTable[L"ECU_R322LOOP_TEST"] = ECUR322LOOPTEST;
	FunctionIndexTable[L"RADAR_SN_WRITE"] = WID;
	FunctionIndexTable[L"RADAR_SN_CHECK"] = RID;
	FunctionIndexTable[L"RADAR_TEST"] = DATACOLLECT;
	FunctionIndexTable[L"BANK0"] = BANK0;
	FunctionIndexTable[L"BANK1"] = BANK1;
	FunctionIndexTable[L"ST_POS_0_0"] = STPOS_0_0;
	FunctionIndexTable[L"ST_POS_0_1"] = STPOS_0_1;
	FunctionIndexTable[L"ST_POS_0_2"] = STPOS_0_2;
	FunctionIndexTable[L"ST_POS_0_3"] = STPOS_0_3;
	FunctionIndexTable[L"ST_POS_1_0"] = STPOS_1_0;
	FunctionIndexTable[L"ST_POS_1_1"] = STPOS_1_1;
	FunctionIndexTable[L"ST_POS_1_2"] = STPOS_1_2;
	FunctionIndexTable[L"ST_POS_1_3"] = STPOS_1_3;
	FunctionIndexTable[L"ST_ANG_0_0"] = STANG_0_0;
	FunctionIndexTable[L"ST_ANG_0_1"] = STANG_0_1;
	FunctionIndexTable[L"ST_ANG_0_2"] = STANG_0_2;
	FunctionIndexTable[L"ST_ANG_0_3"] = STANG_0_3;
	FunctionIndexTable[L"ST_ANG_1_0"] = STANG_1_0;
	FunctionIndexTable[L"ST_ANG_1_1"] = STANG_1_1;
	FunctionIndexTable[L"ST_ANG_1_2"] = STANG_1_2;
	FunctionIndexTable[L"ST_ANG_1_3"] = STANG_1_3;
	FunctionIndexTable[L"ST_CNO_0_0"] = STCNO_0_0;
	FunctionIndexTable[L"ST_CNO_0_1"] = STCNO_0_1;
	FunctionIndexTable[L"ST_CNO_0_2"] = STCNO_0_2;
	FunctionIndexTable[L"ST_CNO_0_3"] = STCNO_0_3;
	FunctionIndexTable[L"ST_CNO_1_0"] = STCNO_1_0;
	FunctionIndexTable[L"ST_CNO_1_1"] = STCNO_1_1;
	FunctionIndexTable[L"ST_CNO_1_2"] = STCNO_1_2;
	FunctionIndexTable[L"ST_CNO_1_3"] = STCNO_1_3;
	FunctionIndexTable[L"ST_EXIT"] = STEXIT;
}

RadarATPTestDlg::~RadarATPTestDlg()
{
	delete[] pBuffer;
	m_Mes.Exit();

	for (int i = 0; i < NO_OF_TEST_PANEL; i++)
	{//Close Port
		m_PLC[i].Exit();
		m_AtQuery[i].Exit();
		m_GDM360_1_ActiveCurrent[i].Exit();
		//m_ESP32[i].Exit();
	}
	//m_fileLog.Close();
}

bool RadarATPTestDlg::SendEmailToAptTeam()
{
	bool bError = false;

	try
	{
		CSmtp mail;

#define test_gmail_tls
#if defined(test_gmail_tls)
		mail.SetSMTPServer("smtp.gmail.com", 587);
		mail.SetSecurityType(USE_TLS);
#elif defined(test_gmail_ssl)
		mail.SetSMTPServer("smtp.gmail.com", 465);
		mail.SetSecurityType(USE_SSL);
#elif defined(test_hotmail_TLS)
		mail.SetSMTPServer("smtp.live.com", 25);
		mail.SetSecurityType(USE_TLS);
#elif defined(test_aol_tls)
		mail.SetSMTPServer("smtp.aol.com", 587);
		mail.SetSecurityType(USE_TLS);
#elif defined(test_yahoo_ssl)
		mail.SetSMTPServer("plus.smtp.mail.yahoo.com", 465);
		mail.SetSecurityType(USE_SSL);
#endif

		mail.SetLogin("chimobien91@gmail.com");
		mail.SetPassword("ebifabolozbhxucx");
		mail.SetSenderName("chimobien91");
		mail.SetSenderMail("chimobien91@gmail.com");
		mail.SetReplyTo("chimobien91@gmail.com");
		mail.SetSubject("The message");
		mail.AddRecipient("Minh.Nguyen@royaltek.com");
		mail.SetXPriority(XPRIORITY_NORMAL);
		mail.SetXMailer("The Bat! (v3.02) Professional");
		mail.AddMsgLine("Hello,");
		mail.AddMsgLine("");
		mail.AddMsgLine("...");
		mail.AddMsgLine("How are you today?");
		mail.AddMsgLine("");
		mail.AddMsgLine("Regards");
		mail.ModMsgLine(5, "regards");
		mail.DelMsgLine(2);
		mail.AddMsgLine("User");
		CStringList filesWithoutCheckSuffix;
		ListFilesWithoutCheckSuffix(LOG_DIRECTORY, filesWithoutCheckSuffix);
		//mail.AddAttachment("C:\\Users\\Minh.Nguyen\\Desktop\\WA1_APTmultipleControl\\WA1_LOG\\WA1-ShieldingBox[1]-20230208-111111111111[1].log");
		POSITION pos = filesWithoutCheckSuffix.GetHeadPosition();
		while (pos != nullptr)
		{
			CString filePath;
			CString filename = filesWithoutCheckSuffix.GetNext(pos);
			filePath.Format(_T("%s\\%s"), LOG_DIRECTORY, filename);
			TCHAR fullPath[MAX_PATH];
			DWORD result = GetFullPathName(filePath, MAX_PATH, fullPath, nullptr);
			if (result != 0) {
				CStringA narrowPath(fullPath);
				const char* path = narrowPath;
				mail.AddAttachment(path);
				bError = true;
			}
			else {
				AfxMessageBox(_T("Error getting full path of file."));
			}
		}
		mail.Send();
	}
	catch (ECSmtp e)
	{
		std::cout << "Error: " << e.GetErrorText().c_str() << ".\n";
		bError = true;
	}
	if (!bError) {
		std::cout << "Mail was send successfully.\n";
		// mark the log files are checked.
		AddCheckedToEndOfFileNames(LOG_DIRECTORY);
	}
	return bError;
}

void RadarATPTestDlg::ListFilesWithoutCheckSuffix(const CString& folderPath, CStringList& filesWithoutCheckSuffix) {

	CFileFind finder;
	BOOL bWorking = finder.FindFile(folderPath + _T("\\*.*"));

	while (bWorking)
	{
		bWorking = finder.FindNextFile();
		if (!finder.IsDots() && !finder.IsDirectory() &&
			finder.GetFileName().Right(7).CompareNoCase(_T("checked")))
		{
			CString filename = finder.GetFileName();
			filesWithoutCheckSuffix.AddTail(filename);
		}
	}
}

void RadarATPTestDlg::AddCheckedToEndOfFileNames(const CString& folderPath)
{
	CFileFind finder;
	BOOL bWorking = finder.FindFile(folderPath + _T("\\*.*"));

	while (bWorking)
	{
		bWorking = finder.FindNextFile();

		if (!finder.IsDots() && !finder.IsDirectory() &&
			finder.GetFileName().Right(7).CompareNoCase(_T("checked")))
		{
			CString filename = finder.GetFileName();
			CString newFilename = filename.Left(filename.GetLength() - 4) + _T("_checked");
			CString oldPath = folderPath + _T("\\") + filename;
			CString newPath = folderPath + _T("\\") + newFilename;
			CFile::Rename(oldPath, newPath);
		}
	}
}

void RadarATPTestDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	// Progress Control
	DDX_Control(pDX, IDC_PROGRESS_TEST, m_pcTestProgress);
	// Static Text
	DDX_Control(pDX, IDC_STATIC_CURRENT_TEST_ITEM, m_stCurrentTestItem);
	DDX_Control(pDX, IDC_STATIC_TEST_PROGRESS, m_stTestProgress);
	DDX_Control(pDX, IDC_STATIC_OPERATING_TIP, m_stOpTip);
	DDX_Control(pDX, IDC_STATIC_TIMER, m_stTimerRst[0]);
	DDX_Control(pDX, IDC_STATIC_TIMER2, m_stTimerRst[1]);
	DDX_Control(pDX, IDC_STATIC_TIMER3, m_stTimerRst[2]);
	DDX_Control(pDX, IDC_STATIC_TIMER4, m_stTimerRst[3]);
	DDX_Control(pDX, IDC_STATIC_TIMER5, m_stTimerCount);
	DDX_Control(pDX, IDC_STATIC_SERIAL_NUMBER, m_stSN[0]);
	DDX_Control(pDX, IDC_STATIC_SERIAL_NUMBER2, m_stSN[1]);
	DDX_Control(pDX, IDC_STATIC_SERIAL_NUMBER3, m_stSN[2]);
	DDX_Control(pDX, IDC_STATIC_SERIAL_NUMBER4, m_stSN[3]);

	// ButtonO
	DDX_Control(pDX, IDC_BUTTON_START, m_butStart);
	DDX_Control(pDX, IDC_BUTTON_AUTO_FILL_TEST_DATA, m_butAutoFillSN);
	DDX_Control(pDX, IDC_CHKGS, m_chkGS);
	//	DDX_Control(pDX, IDC_BUTTON_PASS, m_butPass);
	//	DDX_Control(pDX, IDC_BUTTON_FAIL, m_butFail);
	DDX_Control(pDX, IDC_BUTTON2, m_butCheck);

	// ComboBox
	DDX_Control(pDX, IDC_COMBO_AT_COM, m_cbAtComPort[0]);
	DDX_Control(pDX, IDC_COMBO_AT_COM2, m_cbAtComPort[1]);
	DDX_Control(pDX, IDC_COMBO_AT_COM3, m_cbAtComPort[2]);
	DDX_Control(pDX, IDC_COMBO_AT_COM4, m_cbAtComPort[3]);
	DDX_Control(pDX, IDC_COMBO_METER_COM, m_cbMeterComPort[0]);
	DDX_Control(pDX, IDC_COMBO_METER_COM2, m_cbMeterComPort[1]);
	DDX_Control(pDX, IDC_COMBO_METER_COM3, m_cbMeterComPort[2]);
	DDX_Control(pDX, IDC_COMBO_METER_COM4, m_cbMeterComPort[3]);
	DDX_Control(pDX, IDC_COMBO_ARDUINO_COM, m_cbArduinoComPort[0]);
	DDX_Control(pDX, IDC_COMBO_ARDUINO_COM2, m_cbArduinoComPort[1]);
	DDX_Control(pDX, IDC_COMBO_ARDUINO_COM3, m_cbArduinoComPort[2]);
	DDX_Control(pDX, IDC_COMBO_ARDUINO_COM4, m_cbArduinoComPort[3]);
	DDX_Control(pDX, IDC_COMBO_RADAR_COM, m_cbRadarComPort[0]);
	DDX_Control(pDX, IDC_COMBO_RADAR_COM2, m_cbRadarComPort[1]);
	DDX_Control(pDX, IDC_COMBO_RADAR_COM3, m_cbRadarComPort[2]);
	DDX_Control(pDX, IDC_COMBO_RADAR_COM4, m_cbRadarComPort[3]);

	/*DDX_Control(pDX, IDC_COMBO_ESP_COM, m_cbESPComPort[0]);
	DDX_Control(pDX, IDC_COMBO_ESP_COM2, m_cbESPComPort[1]);
	DDX_Control(pDX, IDC_COMBO_ESP_COM3, m_cbESPComPort[2]);
	DDX_Control(pDX, IDC_COMBO_ESP_COM4, m_cbESPComPort[3]);*/

	DDX_Control(pDX, IDC_COMBO1, m_cbXML);

	// Edit Control
	DDX_Control(pDX, IDC_EDIT_STATION, m_EDStation);
	DDX_Control(pDX, IDC_EDIT_TESTER, m_EDTester);
	DDX_Control(pDX, IDC_EDIT_SERIAL_NUMBER, m_EDSN[0]);
	DDX_Control(pDX, IDC_EDIT_SERIAL_NUMBER2, m_EDSN[1]);
	DDX_Control(pDX, IDC_EDIT_SERIAL_NUMBER3, m_EDSN[2]);
	DDX_Control(pDX, IDC_EDIT_SERIAL_NUMBER4, m_EDSN[3]);
	DDX_Control(pDX, IDC_EDIT_MES_MESSAGE, m_EDInfo);

	// List Control
	DDX_Control(pDX, IDC_LIST_TEST_ITEMS, m_listctrlTestItems[0]);
	DDX_Control(pDX, IDC_LIST_TEST_ITEMS2, m_listctrlTestItems[1]);
	DDX_Control(pDX, IDC_LIST_TEST_ITEMS3, m_listctrlTestItems[2]);
	DDX_Control(pDX, IDC_LIST_TEST_ITEMS4, m_listctrlTestItems[3]);
}

BEGIN_MESSAGE_MAP(RadarATPTestDlg, CDialog)
	//ON_MESSAGE(WM_DBG_STRING, OnDbgStringComing)
	//ON_MESSAGE(WM_FWPROG_UART_DATA, OnUartMsgComing)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_MESSAGE(WM_UPDATE_UI, UpdateUI)
	ON_MESSAGE(WM_DEVICECHANGE, OnDeviceChange)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BUTTON_START, &RadarATPTestDlg::OnBnClickedButtonStart)
	ON_BN_CLICKED(IDC_BUTTON_AUTO_FILL_TEST_DATA, &RadarATPTestDlg::OnBnClickedButtonAutoFillData)
	//ON_BN_CLICKED(IDC_CHECK_POWER_BOARD, &RadarATPTestDlg::OnBnClickedCheckPowerBoard)
	//ON_BN_CLICKED(IDC_CHECK_MAIN_BOARD, &RadarATPTestDlg::OnBnClickedCheckMainBoard)
	ON_EN_CHANGE(IDC_EDIT_SERIAL_NUMBER, &RadarATPTestDlg::OnEnChangeEdSerialNumber)
	ON_EN_CHANGE(IDC_EDIT_SERIAL_NUMBER2, &RadarATPTestDlg::OnEnChangeEdSerialNumber2)
	ON_EN_CHANGE(IDC_EDIT_SERIAL_NUMBER3, &RadarATPTestDlg::OnEnChangeEdSerialNumber3)
	ON_EN_CHANGE(IDC_EDIT_SERIAL_NUMBER4, &RadarATPTestDlg::OnEnChangeEdSerialNumber4)
	//ON_BN_CLICKED(IDC_BUTTON_AUTO_DETECT_COM_PORT, &RadarATPTestDlg::OnBnClickedButtonAutoDetectComPort)
	//ON_BN_CLICKED(IDC_BUTTON_PASS, &RadarATPTestDlg::OnBnClickedButtonPass)
	//ON_BN_CLICKED(IDC_BUTTON_FAIL, &RadarATPTestDlg::OnBnClickedButtonFail)
	ON_CBN_SELCHANGE(IDC_COMBO_AT_COM, &RadarATPTestDlg::OnCbnSelchangeComboAtCom)
	ON_CBN_SELCHANGE(IDC_COMBO_AT_COM2, &RadarATPTestDlg::OnCbnSelchangeComboAtCom2)
	ON_CBN_SELCHANGE(IDC_COMBO_AT_COM3, &RadarATPTestDlg::OnCbnSelchangeComboAtCom3)
	ON_CBN_SELCHANGE(IDC_COMBO_AT_COM4, &RadarATPTestDlg::OnCbnSelchangeComboAtCom4)

	ON_CBN_SELCHANGE(IDC_COMBO1, &RadarATPTestDlg::OnCbnSelchangeComboXML)
	ON_BN_CLICKED(IDC_BUTTON_SET_COM, &RadarATPTestDlg::OnBnClickedButtonSetCom)
	ON_COMMAND(ID_FILE_OPENCONFIGFILE, &RadarATPTestDlg::OnMenuClickedOpenConfig)
	ON_COMMAND(ID_FILE_EXIT, &RadarATPTestDlg::OnMenuClickedExit)
	ON_BN_CLICKED(IDC_BUTTON2, &RadarATPTestDlg::OnBnClickedButton2)
	ON_CBN_SELCHANGE(IDC_COMBO_ARDUINO_COM, &RadarATPTestDlg::OnCbnSelchangeComboArduinoCom)
	ON_CBN_SELCHANGE(IDC_COMBO_ARDUINO_COM2, &RadarATPTestDlg::OnCbnSelchangeComboArduinoCom2)
	ON_CBN_SELCHANGE(IDC_COMBO_ARDUINO_COM3, &RadarATPTestDlg::OnCbnSelchangeComboArduinoCom3)
	ON_CBN_SELCHANGE(IDC_COMBO_ARDUINO_COM4, &RadarATPTestDlg::OnCbnSelchangeComboArduinoCom4)
	ON_CBN_SELCHANGE(IDC_COMBO_METER_COM, &RadarATPTestDlg::OnCbnSelchangeComboMeterCom)
	ON_CBN_SELCHANGE(IDC_COMBO_METER_COM2, &RadarATPTestDlg::OnCbnSelchangeComboMeterCom2)
	ON_CBN_SELCHANGE(IDC_COMBO_METER_COM3, &RadarATPTestDlg::OnCbnSelchangeComboMeterCom3)
	ON_CBN_SELCHANGE(IDC_COMBO_METER_COM4, &RadarATPTestDlg::OnCbnSelchangeComboMeterCom4)


	ON_CBN_SELCHANGE(IDC_COMBO_RADAR_COM, &RadarATPTestDlg::OnCbnSelchangeComboRadarCom1)
	ON_CBN_SELCHANGE(IDC_COMBO_RADAR_COM2, &RadarATPTestDlg::OnCbnSelchangeComboRadarCom2)
	ON_CBN_SELCHANGE(IDC_COMBO_RADAR_COM3, &RadarATPTestDlg::OnCbnSelchangeComboRadarCom3)
	ON_CBN_SELCHANGE(IDC_COMBO_RADAR_COM4, &RadarATPTestDlg::OnCbnSelchangeComboRadarCom4)


	//ON_CBN_SELCHANGE(IDC_COMBO_ESP_COM, &RadarATPTestDlg::OnCbnSelchangeComboEspCom1)
	//ON_CBN_SELCHANGE(IDC_COMBO_ESP_COM2, &RadarATPTestDlg::OnCbnSelchangeComboEspCom2)
	//ON_CBN_SELCHANGE(IDC_COMBO_ESP_COM3, &RadarATPTestDlg::OnCbnSelchangeComboEspCom3)
	//ON_CBN_SELCHANGE(IDC_COMBO_ESP_COM4, &RadarATPTestDlg::OnCbnSelchangeComboEspCom4)
	ON_BN_CLICKED(IDC_P1, &RadarATPTestDlg::OnBnClickedP1)
	ON_BN_CLICKED(IDC_F1, &RadarATPTestDlg::OnBnClickedF1)
	ON_BN_CLICKED(IDC_P2, &RadarATPTestDlg::OnBnClickedP2)
	ON_BN_CLICKED(IDC_F2, &RadarATPTestDlg::OnBnClickedF2)
	ON_BN_CLICKED(IDC_P3, &RadarATPTestDlg::OnBnClickedP3)
	ON_BN_CLICKED(IDC_F3, &RadarATPTestDlg::OnBnClickedF3)
	ON_BN_CLICKED(IDC_P4, &RadarATPTestDlg::OnBnClickedP4)
	ON_BN_CLICKED(IDC_F4, &RadarATPTestDlg::OnBnClickedF4)
END_MESSAGE_MAP()

// RadarATPTestDlg message handlers


BOOL RadarATPTestDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	// Set the icon for this dialog. The framework does this automatically
	// when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE); // Set big icon
	SetIcon(m_hIcon, FALSE); // Set small icon
	//m_menuMain.LoadMenu(IDR_MENU_MAIN);
	//SetMenu(&m_menuMain);

	if (!Init())
	{
		MessageBox(L"���յ{����l�ƥ���,ATP Initial fail!");
		EndDialog(0);
	}

	PrepareImageListForPassAndFail();
	PrepareTestItemsListCtrl();
	for (int i = 0; i < 4; i++)
	{
		ShowTestItems(i);
	}

	m_EDStation.SetWindowText(L"");//PCBA_ATP01B
	LoadUISettings();
	if (!m_bTest)
	{
		m_EDTester.SetWindowText(L"");
	}

	for (int i = 0; i < 4; i++)
	{
		CFont m_font;

		//�]�w�j�p�� 4
		m_font.CreatePointFont(8, L"Arial");
		//���oUI�W������, �éI�sSetFont()
		m_listctrlTestItems[i].SetFont(&m_font);
		m_EDSN[i].SetWindowText(L"");
	}
	//m_EDInfo.SetWindowText(L"");//Clear Message 
	m_stOpTip.SetWindowText(L"");
	ShowXMLPath();

	//	m_butPass.EnableWindow(FALSE);
	//	m_butFail.EnableWindow(FALSE);
	m_butCheck.ShowWindow(SW_HIDE);
	m_butAutoFillSN.ShowWindow(SW_HIDE);
	//RepeatTestInit();
	//m_EDTester.SetFocus();
	return TRUE; // return TRUE unless you set the focus to a control
}

// If you add a minimize button to your dialog, you will need the code below
// to draw the icon. For MFC applications using the document/view model,
// this is automatically done for you by the framework.

void RadarATPTestDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		PostMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

// The system calls this function to obtain the cursor to display while the user drags
// the minimized window.
HCURSOR RadarATPTestDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

BOOL RadarATPTestDlg::Init()
{
	for (int i = 0; i < 4; i++) {
		m_GDM360_1_Init_Port[i] = 0;
		m_PLC_Init_Port[i] = 0;
	}
	//m_strHistory.Empty();

	//Function pointer
	CheckRadar[CPUVER] = &RadarATPTestDlg::CheckCPUVer;
	CheckRadar[MCUVER] = &RadarATPTestDlg::CheckMCUVer;
	CheckRadar[INDICATORVER] = &RadarATPTestDlg::CheckIndicatorVer;
	CheckRadar[BUZZERMODE] = &RadarATPTestDlg::CheckBuzzerMode;
    // removed LEDCHECK / FALEDCHECK


	CheckRadar[CANTEST] = &RadarATPTestDlg::CheckCANTest;
	CheckRadar[MIXTEST] = &RadarATPTestDlg::CheckMIXTest;
	CheckRadar[ATPMODE] = &RadarATPTestDlg::CheckATPMode;
	//CheckRadar[ATPEXIT] = &RadarATPTestDlg::ExitATPMode;
	CheckRadar[DATACOLLECT] = &RadarATPTestDlg::CheckDataCollect;
	CheckRadar[BANK0] = &RadarATPTestDlg::CheckBank0;
	CheckRadar[BANK1] = &RadarATPTestDlg::CheckBank1;

	CheckRadar[STPOS_0_0] = &RadarATPTestDlg::CheckSTPOS_0_0;
	CheckRadar[STPOS_0_1] = &RadarATPTestDlg::CheckSTPOS_0_1;
	CheckRadar[STPOS_0_2] = &RadarATPTestDlg::CheckSTPOS_0_2;
	CheckRadar[STPOS_0_3] = &RadarATPTestDlg::CheckSTPOS_0_3;
	CheckRadar[STPOS_1_0] = &RadarATPTestDlg::CheckSTPOS_1_0;
	CheckRadar[STPOS_1_1] = &RadarATPTestDlg::CheckSTPOS_1_1;
	CheckRadar[STPOS_1_2] = &RadarATPTestDlg::CheckSTPOS_1_2;
	CheckRadar[STPOS_1_3] = &RadarATPTestDlg::CheckSTPOS_1_3;



	CheckRadar[STANG_0_0] = &RadarATPTestDlg::CheckSTANG_0_0;
	CheckRadar[STANG_0_1] = &RadarATPTestDlg::CheckSTANG_0_1;
	CheckRadar[STANG_0_2] = &RadarATPTestDlg::CheckSTANG_0_2;
	CheckRadar[STANG_0_3] = &RadarATPTestDlg::CheckSTANG_0_3;
	CheckRadar[STANG_1_0] = &RadarATPTestDlg::CheckSTANG_1_0;
	CheckRadar[STANG_1_1] = &RadarATPTestDlg::CheckSTANG_1_1;
	CheckRadar[STANG_1_2] = &RadarATPTestDlg::CheckSTANG_1_2;
	CheckRadar[STANG_1_3] = &RadarATPTestDlg::CheckSTANG_1_3;


	CheckRadar[STCNO_0_0] = &RadarATPTestDlg::CheckSTCNO_0_0;
	CheckRadar[STCNO_0_1] = &RadarATPTestDlg::CheckSTCNO_0_1;
	CheckRadar[STCNO_0_2] = &RadarATPTestDlg::CheckSTCNO_0_2;
	CheckRadar[STCNO_0_3] = &RadarATPTestDlg::CheckSTCNO_0_3;
	CheckRadar[STCNO_1_0] = &RadarATPTestDlg::CheckSTCNO_1_0;
	CheckRadar[STCNO_1_1] = &RadarATPTestDlg::CheckSTCNO_1_1;
	CheckRadar[STCNO_1_2] = &RadarATPTestDlg::CheckSTCNO_1_2;
	CheckRadar[STCNO_1_3] = &RadarATPTestDlg::CheckSTCNO_1_3;



	//CheckRadar[STEXIT] = &RadarATPTestDlg::ExitSTMode;
	CheckRadar[ACTIVECURRENT] = &RadarATPTestDlg::CheckActiveCurrentRst;
	CheckRadar[INDICATORACTIVECURRENT] = &RadarATPTestDlg::CheckINDICATORActiveCurrentRst;
	CheckRadar[ECUACTIVECURRENT] = &RadarATPTestDlg::CheckECUActiveCurrentRst;

	CheckRadar[WSN] = &RadarATPTestDlg::CheckWriteECUSNRst;
	CheckRadar[RSN] = &RadarATPTestDlg::CheckReadECUSNRst;
	CheckRadar[INDICATORWSN] = &RadarATPTestDlg::CheckWriteIndicatorSNRst;
	CheckRadar[INDICATORRSN] = &RadarATPTestDlg::CheckReadIndicatorSNRst;

	CheckRadar[WID] = &RadarATPTestDlg::CheckWriteRADARSNRst;
	CheckRadar[RID] = &RadarATPTestDlg::CheckReadRADARSNRst;
	CheckRadar[FLASHECU] = &RadarATPTestDlg::CheckFlashECU;
	CheckRadar[FLASHRADAR] = &RadarATPTestDlg::CheckFlashRADAR;
	CheckRadar[FLASHINDICATOR] = &RadarATPTestDlg::CheckFlashINDICATOR;
	CheckRadar[ECUGPIOLOOPTEST] = &RadarATPTestDlg::CheckEcuGpioTest;
	CheckRadar[ECUR322LOOPTEST] = &RadarATPTestDlg::CheckEcuR322LoopTest;

	SetTimeOutFlag(FALSE);
	for (int i = 0; i < 4; i++)
	{
		m_stTestItem[i].vTester.clear();
	}

	TCHAR   szWModelText[MAX_PATH] = { 0 };
	/*	DWORD GetPrivateProfileString(
	  [in]  LPCTSTR lpAppName,COMMON
	  [in]  LPCTSTR lpKeyName,XML
	  [in]  LPCTSTR lpDefault,ATP>XML
	  [out] LPTSTR  lpReturnedString,szWModelText
	  [in]  DWORD   nSize,MAX_PATH(260)
	  [in]  LPCTSTR lpFileName strSettingIniPath
	);*/
	//strSettingIniPath = .\\Setting.ini
	GetPrivateProfileString(_T("COMMON"), _T("XML"), _T("ATP.xml"), szWModelText, MAX_PATH, strSettingIniPath);

	//�NŪ�쪺XML�ɦWszWModelText�A���g_strXMLFilePath
	g_strXMLFilePath.Format(_T("%s"), szWModelText);
	//�p�GŪ����g_strXMLFilePath�o���ɮסA���ERROR
	if (!ReadConfigFile(g_strXMLFilePath))
	{
		AfxMessageBox(L"Ū��XML����,XML Error!");
		return FALSE;
	}

	m_Mes.Init();
	if (IsFA_UITest() == TRUE || IsOSDLTest() == TRUE)
	{
		m_EDSN[1].ShowWindow(SW_HIDE);
		m_EDSN[2].ShowWindow(SW_HIDE);
		m_EDSN[3].ShowWindow(SW_HIDE);
		m_stSN[1].ShowWindow(SW_HIDE);
		m_stSN[2].ShowWindow(SW_HIDE);
		m_stSN[3].ShowWindow(SW_HIDE);
		m_cbMeterComPort[0].ShowWindow(SW_SHOW);
		m_cbMeterComPort[1].ShowWindow(SW_SHOW);
	}
	else // IsFA_AUTOTest() 
	{
		m_EDSN[1].ShowWindow(SW_SHOW);
		m_EDSN[2].ShowWindow(SW_SHOW);
		m_EDSN[3].ShowWindow(SW_SHOW);
		m_stSN[1].ShowWindow(SW_SHOW);
		m_stSN[2].ShowWindow(SW_SHOW);
		m_stSN[3].ShowWindow(SW_SHOW);
		//		m_cbMeterComPort[0].ShowWindow(SW_HIDE);
		//		m_cbMeterComPort[1].ShowWindow(SW_HIDE);
		//		m_stTestItem[0].nMeterComPort_1 = 0;
		//		m_stTestItem[1].nMeterComPort_1 = 0;
	}

	if (!InitComPortComboBoxes()) {
		AfxMessageBox(L"Scan and list all COM port fail. Please check this PC.");
		return FALSE;
	}
	InitXMLComboBoxes();
	SetXMLCombo(g_strXMLFilePath, m_cbXML);
	CWnd* pwd = GetDlgItem(IDC_COMBO1);
	pwd->EnableWindow(FALSE);
	//pwd = GetDlgItem(IDC_STATIC);
	//pwd->ShowWindow(FALSE);

	for (int i = 0; i < 4; i++)
	{
		LoadPortSettings(i);
		SettingComPort(m_stTestItem[i].nATComPort, m_cbAtComPort[i]);//��combobox���o�Ucomport���Ʀr
		SettingComPort(m_stTestItem[i].nMeterComPort_1, m_cbMeterComPort[i]);
		SettingComPort(m_stTestItem[i].nPLCComPort, m_cbArduinoComPort[i]);
		SettingComPort(m_stTestItem[i].nRadarComPort, m_cbRadarComPort[i]);
		//	SettingComPort(m_stTestItem[i].nEspComPort, m_cbESPComPort[i]);

			////PLC�n���W�q�~��}�l�B�@
			//if (m_stTestItem[i].nPLCComPort != 0)
			//{
			//	if (m_PLC[i].Init(m_stTestItem[i].nPLCComPort) == FALSE)//Init will begin to open COMPORT
			//	{
			//		CString logstr;

			//		//logstr.Format(L"PLC%d COM port fail.", i);
			//		logstr.Format(L"%d.Arduino COM%d port open fail!!Please Check", i + 1, m_stTestItem[i].nPLCComPort);
			//		//UpdateHistory(i, logstr);
			//		MessageBox(logstr);
			//	}
			//	else
			//	{
			//		m_PLC_Init_Port[i] = m_stTestItem[i].nPLCComPort;
			//	}
			//}
	}
	//	pMain->m_GDM360_1 = m_stTestItem[0].nMeterComPort_1;
	//	CString sOut;
	//	sOut.Format(L"Meter COM port= %d", m_stTestItem[0].nMeterComPort_1);
	//	MessageBox(sOut);
	if (m_bRADAR_Test)
	{
		m_EDSN[1].EnableWindow(FALSE);
		m_EDSN[2].EnableWindow(FALSE);
		m_EDSN[3].EnableWindow(FALSE);
		m_stSN[1].EnableWindow(FALSE);
		m_stSN[2].EnableWindow(FALSE);
		m_stSN[3].EnableWindow(FALSE);
	}
	PostMessageToUpdateCurrentTestItem(0, this, L"Ready for test");
	m_EDTester.SetWindowText(L"1234567");
	m_EDTester.SetFocus();
	return TRUE;
}

void RadarATPTestDlg::RADARTestItems(int index)
{
	TEST_ITEM_STRUCT stItemContent;
	std::vector<std::string> strItems = {
	"BANK0", "BANK1",
	"ST_POS_0_0", "ST_ANG_0_0", "ST_CNO_0_0",
	"ST_POS_0_1", /*"ST_ANG_0_1",*/ "ST_CNO_0_1",
	"ST_POS_0_2", "ST_ANG_0_2", "ST_CNO_0_2",
	"ST_POS_0_3", "ST_ANG_0_3", "ST_CNO_0_3",
	"ST_POS_1_0", "ST_ANG_1_0", "ST_CNO_1_0",
	"ST_POS_1_2", "ST_ANG_1_2", "ST_CNO_1_2",
	"ST_POS_1_3", "ST_ANG_1_3", "ST_CNO_1_3"
	};

	for (const std::string& strItem : strItems) {
		CString cstr(strItem.c_str());
		stItemContent.strItem = cstr;
		stItemContent.nIndex = GetFunctionIndex(stItemContent.strItem);
		m_stTestItem[index].vTester.push_back(stItemContent);
	}

}



BOOL RadarATPTestDlg::InitGDM360_1(int index)
{
	CString sOut;
	if (m_stTestItem[index].nMeterComPort_1 != 0)
	{
		if (m_GDM360_1_ActiveCurrent[index].Init(m_stTestItem[index].nMeterComPort_1) == TRUE)
		{
			m_GDM360_1_ActiveCurrent[index].SetMeterNum(ACTIVE_CURRENT_METER);
			m_GDM360_1_ActiveCurrent[index].SetRoughRange(CURRENT_MIN, CURRENT_MAX);
			sOut.Format(L"Min= %d, Max=%d", CURRENT_MIN, CURRENT_MAX);
			//MessageBox(sOut);
			return TRUE;
		}
	}
	return FALSE;
}


BOOL RadarATPTestDlg::InitPLC(int nIndex)
{
	if (m_stTestItem[nIndex].nPLCComPort != 0)
	{
		if (m_PLC[nIndex].Init(m_stTestItem[nIndex].nPLCComPort) == TRUE)
		{
			//PostMessageToUpdateCurrentTestItem(nIndex, this, L"Arduino Action");
			Sleep(4000);
			return TRUE;
		}
	}
	return FALSE;
}
//Read XML file

template <typename T>
bool RadarATPTestDlg::ReadJsonValue(const Json::Value& root, const std::string& key, T* value) {
	bool test = false;
	if (root.isMember(key)) {

		if constexpr (std::is_same_v<T, CString>) {
			if (root[key].isString()) {
				std::string stringValue = root[key].asString();
				*value = CA2W(stringValue.c_str(), CP_UTF8);
				return true;
			}
		}
		else if constexpr (std::is_same_v<T, int>) {
			if (root[key].isInt()) {
				*value = root[key].asInt();
				return true;
			}
		}
		else if constexpr (std::is_same_v<T, double>) {
			if (root[key].isDouble()) {
				*value = root[key].asDouble();
				return true;
			}
		}
	}

	CString strMsg;
	strMsg.Format(L"ReadConfigFile:[%s] error", CA2W(key.c_str(), CP_UTF8));
	AfxMessageBox(strMsg);
	return false;
}



BOOL RadarATPTestDlg::ReadConfigFile(const CString& strFileFullPath)
{

	CFile file;
	CString  strMsg, sXML;
	for (int i = 0; i < 4; i++) {
		m_stTestItem[i].strModelName.Empty();
	}
	std::ifstream inputFile(CW2A(strFileFullPath.GetString(), CP_UTF8));
	if (!inputFile.is_open())
	{
		sXML.Format(_T("Can't open config file %s!"), strFileFullPath);
		AfxMessageBox(sXML);
		return FALSE;
	}
	else {
		std::string fileContent((std::istreambuf_iterator<char>(inputFile)), std::istreambuf_iterator<char>());

		// �N JSON �r��ѪR�� JSON ��H //https://github.com/open-source-parsers/jsoncpp/wiki
		Json::Value parsedRoot;
		Json::CharReaderBuilder reader;
		std::string parseErrors;

		std::istringstream iss(fileContent);
		Json::parseFromStream(reader, iss, &parsedRoot, &parseErrors);
		TEST_ITEM_STRUCT stItemContent;
		CString sMES;
		CString sKeep_Going;
		CString sSequential, sAutoTest, sDeviceReset, sMesSimulate;
		using ValueVariant = std::variant<int*, double*, CString*>;
		std::map<std::string, ValueVariant> keyVariableMap;
		keyVariableMap["ConfigVer"] = &m_stTestItem[0].strConfigVer;
		keyVariableMap["ModelName"] = &m_stTestItem[0].strModelName;
		keyVariableMap["LINE"] = &m_stTestItem[0].strLine;
		keyVariableMap["Keep_Going"] = &sKeep_Going;
		keyVariableMap["Sequential"] = &sSequential;
		keyVariableMap["AutoTestMode"] = &sAutoTest;
		keyVariableMap["DeviceReset"] = &sDeviceReset;
		keyVariableMap["SerialNumberLength"] = &m_stTestItem[0].nSerialNumberLength;;
		keyVariableMap["MES_SIMULATE"] = &sMesSimulate;
		keyVariableMap["RADAR_VERSION"] = &m_stTestItem[0].strCPUVer;
		/*keyVariableMap["RADAR_RFB_VERSION"] = &m_stTestItem[0].strRFBversion;
		keyVariableMap["RADAR_RRB_VERSION"] = &m_stTestItem[0].strRRBversion;*/
		keyVariableMap["INDICATOR_VERSION"] = &m_stTestItem[0].strIndicatorVer;
		keyVariableMap["MODE"] = &m_stTestItem[0].testMode;
		keyVariableMap["MCU_VERSION"] = &m_stTestItem[0].strMCUVer;
		keyVariableMap["CAN_TEST_RESPONSE"] = &m_stTestItem[0].strCANTest;
		keyVariableMap["ATP_MODE_RESPONSE"] = &m_stTestItem[0].strATPMode;
		keyVariableMap["RRF_START_RESPONSE"] = &m_stTestItem[0].strRRFMode;
		keyVariableMap["ECU_SN_WRITE_RESPONSE"] = &m_stTestItem[0].strECUSNWrite;
		keyVariableMap["RADAR_SN_WRITE_RESPONSE"] = &m_stTestItem[0].strRADARSNWrite;
		keyVariableMap["MIX_TEST_RESPONSE"] = &m_stTestItem[0].strMIXTest;
		keyVariableMap["CONFIGFILE_VERSION"] = &m_stTestItem[0].strConfigfileVer;
		keyVariableMap["MCU_FW_PATH"] = &m_stTestItem[0].strMCUFilePath;
		keyVariableMap["RADAR_FW_PATH"] = &m_stTestItem[0].strRADARFilePath;
		// int 
		keyVariableMap["TEST_ITEM_NUM"] = &m_stTestItem[0].nNum;
		keyVariableMap["GPIOA_HI_MAX"] = &m_stTestItem[0].gpioA_HI_MAX;
		keyVariableMap["GPIOA_HI_MIN"] = &m_stTestItem[0].gpioA_HI_MIN;
		keyVariableMap["GPIOA_LO_MAX"] = &m_stTestItem[0].gpioA_LO_MAX;
		keyVariableMap["GPIOA_LO_MIN"] = &m_stTestItem[0].gpioA_LO_MIN;
		keyVariableMap["SERIAL_NUMBER_LENGTH"] = &m_stTestItem[0].nSerialNumberLength;
		keyVariableMap["SUSPEND_TESTDONE"] = &g_iSuspendTestDone;
		keyVariableMap["CHECK_CONNECT"] = &g_iCheckConnect;
		// double 
		keyVariableMap["ECU_ACTIVE_CURRENT_MAX"] = &m_stTestItem[0].dECU_Acive_current_max;
		keyVariableMap["ECU_ACTIVE_CURRENT_MIN"] = &m_stTestItem[0].dECU_Acive_current_min;
		keyVariableMap["TOTAL_ACTIVE_CURRENT_MAX"] = &m_stTestItem[0].dAcive_current_max;
		keyVariableMap["TOTAL_ACTIVE_CURRENT_MIN"] = &m_stTestItem[0].dAcive_current_min;
		std::string thekey;
		for (int i = 0; i < 4; i++)
		{
			for (int j = 0; j < NO_OF_BANK; j++)
			{
				for (int k = 0; k < NO_OF_OBJECT_PerLine; k++)
				{
					thekey = "POS" + std::to_string(i + 1) + "_Criteria_" + std::to_string(j) + "_" + std::to_string(k);
					keyVariableMap[thekey] = &m_stTestItem[i].m_fCriteria_Pos[j][k];

					thekey = "POS" + std::to_string(i + 1) + "_Delta_" + std::to_string(j) + "_" + std::to_string(k);
					keyVariableMap[thekey] = &m_stTestItem[i].m_fDelta_Pos[j][k];

					thekey = "ANG" + std::to_string(i + 1) + "_Criteria_" + std::to_string(j) + "_" + std::to_string(k);
					keyVariableMap[thekey] = &m_stTestItem[i].m_fCriteria_Ang[j][k];

					thekey = "ANG" + std::to_string(i + 1) + "_Delta_" + std::to_string(j) + "_" + std::to_string(k);
					keyVariableMap[thekey] = &m_stTestItem[i].m_fDelta_Ang[j][k];

					thekey = "CNO" + std::to_string(i + 1) + "_Criteria_" + std::to_string(j) + "_" + std::to_string(k);
					keyVariableMap[thekey] = &m_stTestItem[i].m_fCriteria_CNO[j][k];

					thekey = "CNO" + std::to_string(i + 1) + "_Delta_" + std::to_string(j) + "_" + std::to_string(k);
					keyVariableMap[thekey] = &m_stTestItem[i].m_fDelta_CNO[j][k];

				}
			}
		}

		for (const auto& entry : keyVariableMap) {
			const std::string& s_key = entry.first;
			auto& valueVariant = entry.second;
			std::visit([&](auto&& value) {

				if (!ReadJsonValue(parsedRoot, s_key, value)) {
					return FALSE;
				}
				}, valueVariant);
		}

		m_bKeep_Going = (sKeep_Going == L"Y") ? TRUE : FALSE;
		m_bSequential = (sSequential == L"Y") ? TRUE : FALSE;
		m_bDeviceReset = (sDeviceReset == L"Y") ? TRUE : FALSE;
		m_bMES = (sMesSimulate == L"Y") ? TRUE : FALSE;
		if (sAutoTest == L"Y")
		{
			strMsg.Format(L"AutoTest %d", TEST_STOP_TIME);
			m_bTest = TRUE;
			m_butStart.SetWindowTextW(strMsg);
		}
		else
		{
			m_bTest = FALSE;
		}

		for (int i = 0; i < m_stTestItem[0].nNum; i++)
		{
			stItemContent.Clear();
			std::string key = "TEST_ITEM_" + std::to_string(i);
			if (!ReadJsonValue(parsedRoot, key, &stItemContent.strItem)) {
				return FALSE;
			}
			stItemContent.nIndex = GetFunctionIndex(stItemContent.strItem);
			if (stItemContent.nIndex == 0)
			{
				strMsg.Format(L"Test Item[%d]%s error", stItemContent.nIndex, stItemContent.strItem);
				AfxMessageBox(strMsg);
				return FALSE;
			}
			m_stTestItem[0].vTester.push_back(stItemContent);
			if (stItemContent.strItem == "RADAR_TEST")
			{
				m_bRADAR_Test = TRUE;
				m_iRADAR_item_ID[0] = i - 1;
				RADARTestItems(0);
			}
		}

		/**********ST_Link_SN***************************************************/
		for (int i = 0; i < 4; ++i) {
			std::string mykey = "ST_Link_SN" + std::to_string(i);
			if (!ReadJsonValue(parsedRoot, mykey, &m_stTestItem[i].nSTSN)) {
				return FALSE;
			}
			m_sSTSN[i] = m_stTestItem[i].nSTSN;
		}
		m_stTestItem[3] = m_stTestItem[2] = m_stTestItem[1] = m_stTestItem[0];
		m_AtQuery[3] = m_AtQuery[2] = m_AtQuery[1] = m_AtQuery[0];
		m_stTestItem[3].vTester = m_stTestItem[2].vTester = m_stTestItem[1].vTester = m_stTestItem[0].vTester;
		for (int i = 0; i < 4; i++)
		{
			m_AtQuery[i].index = i;
			m_PLC[i].index = i;
		}
	}


}


void RadarATPTestDlg::OnBnClickedButtonStart() //20210713-Richard: Entry for test all items.
{
	//if (!SendEmailToAptTeam()) {
	//	// Write to log File

	//}
	BOOL bChkSNrst = TRUE;
	strEMP = L"";
	CString strStation;
	string str;
	CString cStr;
	//���oTester���strEMP
	m_EDTester.GetWindowText(strEMP);
	//���oStationName���strStation
	m_EDStation.GetWindowText(strStation);
	//AfxMessageBox(_T("�п�J�u�@���W��"));
	//Check if the Station Name if empty
	if (strStation.IsEmpty())
	{
		AfxMessageBox(_T("�п�J�u�@���W��"));
		m_EDStation.SetFocus();
		bChkSNrst = FALSE;
		return;
	}
	//Check if the Tester Name is empty
	if (strEMP.IsEmpty())
	{
		AfxMessageBox(_T("�п�J���դH���b��"));
		m_EDTester.SetFocus();
		bChkSNrst = FALSE;
		return;
	}
	//���o���էǸ�
	for (int i = 0; i < 4; i++)
	{
		m_EDSN[i].GetWindowText(m_strSerialNumber[i]);
		m_strRetestCount[i] = { L"0" };
		m_bRepeatTest[i] = FALSE;
		//��ܴ��ն��ة�test panel,CLEAR THE TEST ITEMS
		//ShowTestItems(i);
	}

	if (m_bTest)
	{
		CString sOut;
		sOut.Format(L"%d(/%d)", m_iTestCounter, TEST_STOP_TIME);
		m_butStart.SetWindowTextW(sOut);
		if (m_EDSN[0].IsWindowVisible() && m_stTestItem[0].nATComPort != 0 && m_stTestItem[0].nPLCComPort != 0)
		{
			m_strSerialNumber[0] = L"11111111111111";
		}
		if (m_EDSN[1].IsWindowVisible() && m_stTestItem[1].nATComPort != 0 && m_stTestItem[1].nPLCComPort != 0)
		{
			m_strSerialNumber[1] = L"22222222222222";
		}
		if (m_EDSN[2].IsWindowVisible() && m_stTestItem[2].nATComPort != 0 && m_stTestItem[2].nPLCComPort != 0)
		{
			m_strSerialNumber[2] = L"33333333333333";
		}
		if (m_EDSN[3].IsWindowVisible() && m_stTestItem[3].nATComPort != 0 && m_stTestItem[3].nPLCComPort != 0)
		{
			m_strSerialNumber[3] = L"44444444444444";
		}
		m_chkGS.SetCheck(BST_CHECKED);
		//m_bSequential = TRUE;
	}
	//If there is no seial number for 1~4 then ask the Tester to input the serial no.
	if (m_strSerialNumber[0].IsEmpty() && m_strSerialNumber[1].IsEmpty() && m_strSerialNumber[2].IsEmpty() && m_strSerialNumber[3].IsEmpty())
	{
		AfxMessageBox(_T("�п�J�Ǹ�"));
		m_EDSN[0].SetFocus();
		bChkSNrst = FALSE;
	}
	//Check if the serial no length < BAR_CODE_LENGTH_MIN then output �Ǹ����פ����T
	for (int i = 0; i < 4; i++)
	{//m_stTestItem[0].nSerialNumberLength
		if (m_stTestItem[i].nATComPort != 0 && m_stTestItem[i].nPLCComPort != 0)
		{
			if (!m_strSerialNumber[i].IsEmpty() && m_strSerialNumber[i].GetLength() < m_stTestItem[0].nSerialNumberLength)
			{
				CString sOut;

				sOut.Format(_T("%d�Ǹ�����%d�����T"), i, m_strSerialNumber[i].GetLength());
				AfxMessageBox(sOut);
				m_EDSN[i].SetSel(m_strSerialNumber[i].GetLength());
				bChkSNrst = FALSE;
			}
		}
	}
	for (int i = 0; i < 4; i++)
	{
		if (m_stTestItem[i].nATComPort != 0 && m_stTestItem[i].nPLCComPort != 0 && !m_strSerialNumber[i].IsEmpty())
		{
			for (int j = 0; j < 4; j++)
			{
				if (i != j)
				{
					if (m_stTestItem[j].nATComPort != 0 && m_stTestItem[j].nPLCComPort != 0 && !m_strSerialNumber[j].IsEmpty())
					{
						if (m_strSerialNumber[i] == m_strSerialNumber[j])
						{
							AfxMessageBox(_T("�Ǹ��ۦP"));
							m_EDSN[i].SetSel(m_strSerialNumber[i].GetLength());
							bChkSNrst = FALSE;
							break;
						}
					}
				}
			}
			if (!bChkSNrst)
				break;
		}
	}
	// Check MES command1
	TCHAR* wszAA = NULL;
	size_t newsizew = (strEMP.GetLength() + 1) * 2;
	wcscpy_s(m_pwchEmployee.get(), newsizew, strEMP);
	newsizew = (strStation.GetLength() + 1) * 2;
	wcscpy_s(m_pwchStation.get(), newsizew, strStation);

	if (m_chkGS.GetCheck() == BST_UNCHECKED)
	{
		if (m_Mes.CheckEmpNO(m_pwchEmployee.get(), m_pwchStation.get(), &wszAA) == ACK_NG)
		{
			m_stTimerRst[0].SetText(L"FAIL").SetFontSize(14).SetTextColor(RED).SetFontBold(true);
			CString strNG;
			strNG.Format(L"Emp NG :%s", wszAA);
			PostMessageToUpdateHistory(0, this,strNG);
			AfxMessageBox(_T("CheckEmpNO ACK_NG."));
			bChkSNrst = FALSE;
		}
	}
	if (bChkSNrst)
	{
		//RepeatTestStart();
		m_butStart.EnableWindow(FALSE);
		m_stCurrentTestItem.SetText(L"");
		m_stTestProgress.SetText(L"");
		m_pcTestProgress.SetPos(0);
		m_strHistory.Empty();
		m_EDInfo.SetWindowText(L"");
		SetTimeOutFlag(FALSE);//m_bfTimeOutFlag = FALSE;
		m_stTimerCount.SetText(L"0").SetFontSize(14).SetTextColor(LIGHTGREEN).SetFontBold(true);
		m_bThroughputTest[0] = FALSE;
		m_bThroughputTest[1] = FALSE;
		m_bThroughputTest[2] = FALSE;
		m_bThroughputTest[3] = FALSE;
		for (int i = 0; i < 4; i++)
		{
			m_strRegDriverName[i] = L"";//20200930 Denny add
			m_stTimerRst[i].SetText(L"");
			m_bFinalResult[i] = FALSE;
			m_bTestEnd[i] = FALSE;
			SetStatusIndex(i, -1);//m_nStatusIndex = 0;
			for (auto& it : m_bItemResult[i])
			{
				it = TRUE;
			}
			if (!m_strSerialNumber[i].IsEmpty())
			{
				m_listctrlTestItems[i].DeleteColumn(0);
				m_listctrlTestItems[i].InsertColumn(0, m_strSerialNumber[i], 0, 155);
				ShowTestItems(i);
			}
		}
		StartCycleTimeCounter();
		for (int i = 0; i < 4; i++) // minh changed 4 to 1 , remember to back.
		{
			if (!m_strSerialNumber[i].IsEmpty())
			{
				DoTestInit(i, this);//�I�s m_tpWorkerThreadPool.Run(ThreadDoTestInit, (LPVOID)pMain, nIndex, Low);
			}
		}
	}
}

void RadarATPTestDlg::ClearAllData(int nIndex)
{
	for (int i = 0; i < 4; i++) {
		m_bFinalResult[i] = FALSE;
		m_bTestEnd[i] = FALSE;
	}
	m_EDSN[nIndex].SetWindowText(L"");
	for (auto& it : m_stTestItem[0].vTester) {
		it.dValue = 0;
		it.bResult = TRUE;
		it.str.Empty();
	}
	for (auto& it : m_stTestItem[1].vTester) {
		it.dValue = 0;
		it.bResult = TRUE;
		it.str.Empty();
	}
	for (auto& it : m_stTestItem[2].vTester) {
		it.dValue = 0;
		it.bResult = TRUE;
		it.str.Empty();
	}
	for (auto& it : m_stTestItem[3].vTester) {
		it.dValue = 0;
		it.bResult = TRUE;
		it.str.Empty();
	}
	KillTimer(TIMER_COUNT);
	for (int i = 0; i < 4; i++)
	{
		SetStatusIndex(i, 0);//m_nStatusIndex = 0;
	}
	m_iTimeOut = DEFAULT_TIME;
	for (auto& it : m_bfClick) {
		it = I_INI;
	}
	SetTimeOutFlag(FALSE);//m_bfTimeOutFlag = FALSE;

	for (int i = 0; i < 4; i++)
	{
		m_stTimerRst[i].SetText(L"");
		for (auto& it : m_bItemResult[i]) {
			it = TRUE;
		}
	}
	m_stTimerCount.SetText(L"");
	//m_strHistory.Empty();//Here will clean the history 
	m_stCurrentTestItem.SetText(L"");
	m_stTestProgress.SetText(L"");
	m_pcTestProgress.SetPos(0);
}

void RadarATPTestDlg::CheckFlashECU(int nIndex, RadarATPTestDlg* pMain)
{
	/*auto function = std::bind(&RadarATPTestDlg::ThreadCheckFlashECU, pMain, std::placeholders::_1);
	std::future<void> ff = m_pool.commit(function, nIndex);*/
	pMain->m_tpWorkerThreadPool.Run(ThreadCheckFlashECU, (LPVOID)pMain, nIndex, Low);
}

DWORD WINAPI ThreadCheckFlashECU(LPVOID lParam)
{
	UserPoolData* poolData = (UserPoolData*)lParam;
	RadarATPTestDlg* pMain = (RadarATPTestDlg*)poolData->pData;
	int nIndex = poolData->nIndex;

	int nRetryCount = 3;
	BOOL bResult = FALSE;
	do
	{
		/*if (m_PLC[nIndex].ArduinoCmd(REQ_BOOT_ON, REQ_BOOT_ON_OK) == FALSE)
		{
			UpdateHistory(nIndex, L"(Er)Arduino JIG OFF fail, please check relay");
			bResult = FALSE;
		}
		Sleep(200);*/
		if (pMain->FlashECU(nIndex))
		{
			/*if (m_PLC[nIndex].ArduinoCmd(REQ_BOOT_OFF, REQ_BOOT_OFF_OK) == FALSE)
			{
				UpdateHistory(nIndex, L"(Er)Arduino JIG OFF fail, please check relay");
				bResult = FALSE;
			}*/
			bResult = TRUE;
			
			break;
		}
		pMain->ResetArduino(nIndex);
		pMain->PostMessageToUpdateHistory(nIndex, pMain, L"(Er)ECU FW D/L Fail,Retry!");
		nRetryCount--;
		Sleep(2000);
	} while (nRetryCount > 0);
	//CString* pstrResult = new CString;
	//pstrResult->Format(L"%d%s", bResult?1:0, strReturnValue);// getSN);
	//this->PostMessageToUpdateHistory(nIndex, this, *pstrResult);
	if (bResult) pMain->EnterATPMode(nIndex);
	pMain->m_bItemResult[nIndex][FLASHECU] = bResult;
	DataToPass* pData = new DataToPass;
	pData->strValue = bResult ? L"PASS" : L"FAIL"; // Assuming strLed is a CString
	pData->bValue = bResult;
	pData->strResult = L"N/A";
	pData->testItemIndex = FLASHECU;
	pData->errorCode = ECU_FW_UPDATE_ERROR;
	// Assuming the bool value you want to pass
	if (pMain->PostMessage(WM_UPDATE_UI, nIndex, reinterpret_cast<LPARAM>(pData)) != 1)
	{
		delete pData; // Remember to delete the dynamically allocated object when done
		pData = nullptr;
	}
	return 0;

}



void RadarATPTestDlg::CheckFlashRADAR(int nIndex, RadarATPTestDlg* pMain)
{
	/*auto function = std::bind(&RadarATPTestDlg::ThreadCheckFlashRADAR, pMain, std::placeholders::_1);
	std::future<void> ff = m_pool.commit(function, nIndex);*/
	pMain->m_tpWorkerThreadPool.Run(ThreadCheckFlashRADAR, (LPVOID)pMain, nIndex, Low);

}


//void RadarATPTestDlg::ThreadCheckFlashRADAR(int nIndex)
DWORD WINAPI ThreadCheckFlashRADAR(LPVOID lParam)

{
	UserPoolData* poolData = (UserPoolData*)lParam;
	RadarATPTestDlg* pMain = (RadarATPTestDlg*)poolData->pData;
	int nIndex = poolData->nIndex;
	CString sOut;
	//Put the TI to Boot Mode
	if (pMain->m_PLC[nIndex].ArduinoCmd(REQ_BOOT_MODE, REQ_BOOT_MODE_OK) == FALSE)//Set Arduino Boot Mode
	{
		sOut.Format(L"Arduino REQ_BOOT_MODE fail, please check relay");
		pMain->PostMessageToUpdateHistory(nIndex, pMain, sOut);
	}
	else
	{
		sOut.Format(L"Arduino REQ_BOOT_MODE OK");
		//strErrorMessage.Format(L"Arduino JIG ON command OK");
		pMain->PostMessageToUpdateHistory(nIndex, pMain, sOut);
	}
	
	BOOL bResult = FALSE;
	int nRetryCount = 3;
	do
	{
		if (pMain->FlashRADAR(nIndex))
		{
			bResult = TRUE;
			
			break;
		}
		pMain->PostMessageToUpdateHistory(nIndex, pMain, L"(Er)RADAR FW D/L Fail,Retry!");
		nRetryCount--;
		Sleep(2000);
	} while (nRetryCount > 0);
	pMain->ResetArduino(nIndex);
	if(bResult) pMain->EnterATPMode(nIndex);
	DataToPass* pData = new DataToPass;
	pData->strValue = bResult ? "PASS" : "FAIL"; // Assuming strLed is a CString
	pData->bValue = bResult;
	pData->strResult = L"N/A";
	pData->testItemIndex = FLASHRADAR;
	pData->errorCode = RADAR_FW_UPDATE_ERROR;
	// Assuming the bool value you want to pass
	if (pMain->PostMessage(WM_UPDATE_UI, nIndex, reinterpret_cast<LPARAM>(pData)) != 1)
	{
		delete pData; // Remember to delete the dynamically allocated object when done
		pData = nullptr;
	}
	return 0;
}

void RadarATPTestDlg::CheckEcuR322LoopTest(int nIndex, RadarATPTestDlg* pMain) {
	pMain->m_tpWorkerThreadPool.Run(ThreadCheckEcuR322LoopTest, (LPVOID)pMain, nIndex, Low);

	/*auto function = std::bind(&RadarATPTestDlg::ThreadCheckEcuR322LoopTest, pMain, std::placeholders::_1);
	std::future<void> ff = m_pool.commit(function, nIndex);*/
}
DWORD WINAPI ThreadCheckEcuR322LoopTest(LPVOID lParam) {
	//void RadarATPTestDlg::ThreadCheckEcuR322LoopTest(int nIndex) {
	UserPoolData* poolData = (UserPoolData*)lParam;
	RadarATPTestDlg* pMain = (RadarATPTestDlg*)poolData->pData;
	int nIndex = poolData->nIndex;
	int retrycount, retrycount_s;
	retrycount = TEST_TIMES;
	BOOL bResult = FALSE;
	CString  sOut, strReturnValue;
	do
	{
		sOut.Format(_T("Send %s to ECU"), ECU_R322_LOOP_TEST_CMD);
		pMain->PostMessageToUpdateHistory(nIndex, pMain, sOut);//Send to History
		bResult = pMain->m_AtQuery[nIndex].CommandToECU(strReturnValue, ECU_R322_LOOP_TEST_CMD, ECU_R322_LOOP_TEST_RESPONSE);
		if (bResult)
		{
			if (strReturnValue == L"0") {
				bResult = TRUE;
				break;
			}
			else {
				bResult = FALSE;
			}
		}
		pMain->PostMessageToUpdateHistory(nIndex, pMain, L"Check GPIO test failed");
		retrycount--;
	} while (retrycount > 0);


	//CString* pstrResult = new CString;
	//pstrResult->Format(L"%1d%s", bResult, strReturnValue);// getSN);
	//this->PostMessageToUpdateHistory(nIndex, this, *pstrResult);

	DataToPass* pData = new DataToPass;
	pData->strValue = bResult ? L"PASS" : L"FAIL"; // Assuming strLed is a CString
	pData->bValue = bResult;
	pData->strResult = L"N/A";
	pData->testItemIndex = ECUR322LOOPTEST;
	pData->errorCode = ECU_R322_LOOP_TEST_ERROR;
	// Assuming the bool value you want to pass
	if (pMain->PostMessage(WM_UPDATE_UI, nIndex, reinterpret_cast<LPARAM>(pData)) != 1)
	{
		delete pData; // Remember to delete the dynamically allocated object when done
		pData = nullptr;
	}
	return 0;
}


void RadarATPTestDlg::CheckEcuGpioTest(int nIndex, RadarATPTestDlg* pMain)
{
	/*auto function = std::bind(&RadarATPTestDlg::ThreadCheckEcuGpioTest, pMain, std::placeholders::_1);
	std::future<void> ff = m_pool.commit(function, nIndex);*/
	pMain->m_tpWorkerThreadPool.Run(ThreadCheckEcuGpioTest, (LPVOID)pMain, nIndex, Low);
}
bool RadarATPTestDlg::ConvertStringToArray(CString* theArray, int arraySize, CString& theString) {
	bool bResult = false;
	// Tokenize the input string
	int start = 0;
	int count = 0;
	CString token = theString.Tokenize(L" ", start);

	// Iterate through tokens and store them in theArray
	while (!token.IsEmpty() && count < arraySize) {
		if (token != _T("0") && token != _T("1")) {
			bResult = false;
			break;
		}
		theArray[count++] = token;
		token = theString.Tokenize(L" ", start);
	}

	// Check if exactly arraySize valid tokens were found
	if (count == arraySize) {
		bResult = true;
	}
	else {
		bResult = false;
	}

	return bResult;
}

double RadarATPTestDlg::readCurrentFromINA266(int nIndex)
{
	return 0;
}
DWORD WINAPI ThreadCheckEcuGpioTest(LPVOID lParam) {

	//void RadarATPTestDlg::ThreadCheckEcuGpioTest(int nIndex) {
		// only check for sa or fa.

	UserPoolData* poolData = (UserPoolData*)lParam;
	RadarATPTestDlg* pMain = (RadarATPTestDlg*)poolData->pData;
	int nIndex = poolData->nIndex;
	if (pMain->m_stTestItem[nIndex].testMode == L"LA" || pMain->m_stTestItem[nIndex].testMode == L"SA") {
		const int MAX_RETRY_COUNT = 3; // read USBbuffer maximum 3 times until end.
		const int PIN_COUNT = 4; // Left, Right, Reverst , Odometery.
		const int MAX_TOGGLE_COUNT = 3; // each pin try 3 times.
		bool finalResult = true;
		CString ecuMode, settedEcuState, sOut;
		CString ECU_GPIO_TEST_SET_RESPONSE = ECU_GPIO_TEST_SET_RESPONSE23;
		CString strTheGPIOArray[PIN_COUNT];
		Sleep(1000);
		for (int retrycountECU = MAX_RETRY_COUNT; retrycountECU > 0; retrycountECU--) {
			sOut.Format(_T("%s %s"), ECU_GPIO_TEST_SET_CMD, pMain->atpTestingModes[pMain->m_stTestItem[nIndex].testMode]);
			bool bResult = pMain->m_AtQuery[nIndex].CommandToECU(ecuMode, sOut, ECU_GPIO_TEST_SET_RESPONSE);
			if (bResult) {
				//strTheGPIOArray.RemoveAll();
				if (!pMain->ConvertStringToArray(strTheGPIOArray, PIN_COUNT, ecuMode)) {
					bResult = false;
				}
			}

			if (!bResult) {
				pMain->PostMessageToUpdateHistory(nIndex, pMain, L"Check GPIO test failed");
				finalResult = false;
			}
			else break;
		} // finish to read initial state.


		bool b_Result = FALSE;
		CString functionNames[] = { L"LEFT", L"RIGHT", L"REVERSE", L"ODOMETRY" };
		if (finalResult) {
			for (int i = 0; i < PIN_COUNT; i++) { // test for each pin 3 times, one of the pins failed so failed . 
				if (!finalResult) break;
				CString elementValue = strTheGPIOArray[i];
				elementValue = (elementValue == L"0") ? L"1" : L"0";//togle the PIN
				int m = MAX_TOGGLE_COUNT; // each pin check 3 times. one of them failed mean failed. 
				while (m > 0) { // for example : FORMAT�@REQ_LEFT_LO 
					CString respond; // RES_LEFT_LO_OK *CS
					if (functionNames[i] == L"ODOMETRY") { // only the pin if 0 ->  low 1 : high
						sOut.Format(_T("%s_%s_%s"), L"REQ", functionNames[i], (elementValue == L"0") ? L"HI" : L"LO");
						respond.Format(_T("%s_%s_%s_%s"), L"RES", functionNames[i], (elementValue == L"0") ? L"HI" : L"LO", L"OK");
					}
					else {
						sOut.Format(_T("%s_%s_%s"), L"REQ", functionNames[i], (elementValue == L"0") ? L"LO" : L"HI");
						respond.Format(_T("%s_%s_%s_%s"), L"RES", functionNames[i], (elementValue == L"0") ? L"LO" : L"HI", L"OK");
					}

					for (int retry = 0;retry < MAX_RETRY_COUNT; retry++) { // send to ESP32 maximum 3 times
						b_Result = pMain->m_PLC[nIndex].ArduinoCmd(sOut, respond);
						if (b_Result) {
							pMain->PostMessageToUpdateHistory(nIndex, pMain, sOut);
							break;

						}
					} // 
					if (!b_Result) { // after 3 times can not read mean failed.
						CString temp;
						sOut.Format(_T("can not command to Android to  control GPIO ECU PIN %s"), functionNames[i]);
						//sOut.Format(_T(" command %s failed "), sOut);
						pMain->PostMessageToUpdateHistory(nIndex, pMain, sOut);
						finalResult = false;
						break;
					}
					// Check if the set operation was successful
					sOut.Format(_T("%s_%s"), ECU_GPIO_TEST_SET_CMD, pMain->atpTestingModes[pMain->m_stTestItem[nIndex].testMode]);
					CString theNumberArray[PIN_COUNT];
					int retrycountECU = 3;
					bool bResult = TRUE;
					Sleep(100);
					do { // read maximum 3 times.
						sOut.Format(_T("%s %s"), ECU_GPIO_TEST_SET_CMD, pMain->atpTestingModes[pMain->m_stTestItem[nIndex].testMode]); // read ECU and compare, ECU will return as format  0, 0, 0 , 0 
						Sleep(500);
						if (pMain->m_AtQuery[nIndex].CommandToECU(ecuMode, sOut, ECU_GPIO_TEST_SET_RESPONSE,4,500)) {
							// convert the string to an array of string 
							bool isAnNumberArray = pMain->ConvertStringToArray(theNumberArray, PIN_COUNT, ecuMode);
							if (isAnNumberArray) {
								if (theNumberArray[i] == elementValue) {
									bResult = TRUE;
									break;
								}
								else {
									pMain->ResetArduino(nIndex);
									sOut.Format(_T("can not control GPIO ECU PIN %s"), functionNames[i]);
									pMain->PostMessageToUpdateHistory(nIndex, pMain, sOut);
									bResult = FALSE;
								}
							}
						}
						retrycountECU--;
					} while (retrycountECU > 0);

					if (!bResult) {
						finalResult = false;
						break;
					}
					m--;
					elementValue = (elementValue == L"0") ? L"1" : L"0";
				}
			}
		}
		DataToPass* pData = new DataToPass;
		pData->strValue = finalResult ? L"PASS" : L"FAIL"; // Assuming strLed is a CString
		pData->bValue = finalResult;
		pData->strResult = L"";
		pData->testItemIndex = ECUGPIOLOOPTEST;
		pData->errorCode = ECU_GPIO_LOOP_TEST_ERROR;

		if (pMain->PostMessage(WM_UPDATE_UI, nIndex, reinterpret_cast<LPARAM>(pData)) != 1) {
			delete pData; // Remember to delete the dynamically allocated object when done
			pData = nullptr;
		}
	}
	return 0;
}

void RadarATPTestDlg::CheckFlashINDICATOR(int nIndex, RadarATPTestDlg* pMain)
{
	/*auto function = std::bind(&RadarATPTestDlg::ThreadCheckFlashINDICATOR, pMain, std::placeholders::_1);
	std::future<void> ff = m_pool.commit(function, nIndex);*/
	pMain->m_tpWorkerThreadPool.Run(ThreadCheckFlashINDICATOR, (LPVOID)pMain, nIndex, Low);

}
DWORD WINAPI ThreadCheckFlashINDICATOR(LPVOID lParam)
//void RadarATPTestDlg::ThreadCheckFlashINDICATOR(int nIndex)
{
	UserPoolData* poolData = (UserPoolData*)lParam;
	RadarATPTestDlg* pMain = (RadarATPTestDlg*)poolData->pData;
	int nIndex = poolData->nIndex;

	int nRetryCount = 3;
	BOOL bResult = FALSE;
	do
	{
		/*if (m_PLC[nIndex].ArduinoCmd(REQ_BOOT_ON, REQ_BOOT_ON_OK) == FALSE)
		{
			UpdateHistory(nIndex, L"(Er)Arduino JIG OFF fail, please check relay");
			bResult = FALSE;
		}
		Sleep(200);*/
		if (pMain->FlashECU(nIndex))
		{
			/*if (m_PLC[nIndex].ArduinoCmd(REQ_BOOT_OFF, REQ_BOOT_OFF_OK) == FALSE)
			{
				UpdateHistory(nIndex, L"(Er)Arduino JIG OFF fail, please check relay");
				bResult = FALSE;
			}*/
			bResult = TRUE;
			pMain->ResetArduino(nIndex);
			break;
		}
		pMain->PostMessageToUpdateHistory(nIndex, pMain, L"(Er)ECU FW D/L Fail,Retry!");
		nRetryCount--;
		Sleep(2000);
	} while (nRetryCount > 0);

	if (bResult) pMain->EnterATPMode(nIndex);
	pMain->m_bItemResult[nIndex][FLASHECU] = bResult;
	DataToPass* pData = new DataToPass;
	pData->strValue = bResult ? L"PASS" : L"FAIL"; // Assuming strLed is a CString
	pData->bValue = bResult;
	pData->strResult = L"N/A";
	pData->testItemIndex = FLASHINDICATOR;
	pData->errorCode = INDICATOR_FW_UPDATE_ERROR;
	if (pMain->PostMessage(WM_UPDATE_UI, nIndex, LPARAM(pData)) != 1)
	{
		delete pData;
		pData = nullptr;
	}
	return 0;
}



void RadarATPTestDlg::ThreadResetDevice(int  nIndex)
{

	CString sOut;
	int retrycount = TEST_TIMES;
	CString* psATP = new CString();

	PostMessageToUpdateHistory(nIndex, this, L"Reset the device");
	if (m_PLC[nIndex].ArduinoCmd(REQ_JIG_OFF, REQ_JIG_OFF_OK) == FALSE)
	{
		sOut.Format(L"Arduino JIG OFF fail, please check relay");
		PostMessageToUpdateHistory(nIndex, this, sOut);
	}
	else
	{
		sOut.Format(L"Arduino JIG OFF OK");
		PostMessageToUpdateHistory(nIndex, this, sOut);
	}
	Sleep(1000);
	if (m_PLC[nIndex].ArduinoCmd(REQ_ECU_OFF, REQ_ECU_OFF_OK) == FALSE)//Set Arduino Reset Mode
		//if (pMain->m_PLC[nIndex].ArduinoCmd(FACTORY_PLC_CMD_POWER_OFF, FACTORY_PLC_CMD_POWER_OFF_OK) == FALSE)//Set Arduino Reset Mode
	{
		sOut.Format(L"Arduino ECU_OFF fail, please check relay");
		PostMessageToUpdateHistory(nIndex, this, sOut);
	}
	else
	{
		sOut.Format(L"Arduino ECU_OFF OK");
		//strErrorMessage.Format(L"Arduino JIG ON command OK");
		PostMessageToUpdateHistory(nIndex, this, sOut);
	}
	Sleep(1000);
	//Sleep(5000);
	PostMessageToUpdateCurrentTestItem(nIndex, this, L"Arduino JIG ON");
	if (m_PLC[nIndex].ArduinoCmd(REQ_JIG_ON, REQ_JIG_ON_OK) == FALSE)//Set Arduino JIG ON Mode
	{
		sOut.Format(L"Arduino JIG_ON fail, please check relay");
		PostMessageToUpdateHistory(nIndex, this, sOut);
	}
	else
	{
		sOut.Format(L"Arduino JIG_ON OK");
		PostMessageToUpdateHistory(nIndex, this, sOut);
	}
	Sleep(1000);
	PostMessageToUpdateCurrentTestItem(nIndex, this, L"Arduino ECU ON");
	if (m_PLC[nIndex].ArduinoCmd(REQ_ECU_ON, REQ_ECU_ON_OK) == FALSE)//Set Arduino ECU ON Mode
	{
		sOut.Format(L"Arduino ECU_ON fail, please check relay");
		PostMessageToUpdateHistory(nIndex, this, sOut);
	}
	else
	{
		sOut.Format(L"Arduino ECU_ON OK");
		PostMessageToUpdateHistory(nIndex, this, sOut);
	}
	Sleep(MY_RESET_SYSTEM_SEND_WAIT);
	//Set to the ATP Mode
	do
	{
		sOut.Format(_T("Send %s to ECU"), ATP_MODE_CMD);
		PostMessageToUpdateHistory(nIndex, this, sOut);//Send to History
		m_bItemResult[nIndex][ATPMODE] = m_AtQuery[nIndex].ResponseMode(ATP_MODE_CMD, ATP_MODE_RESPONSE, m_stTestItem[nIndex].strATPMode, NULL, *psATP);

		retrycount--;
		if (!m_bItemResult[nIndex][ATPMODE])
		{
			if (m_bDeviceReset)
			{
				sOut.Format(_T("Receive %s from ECU, ATP retry"), *psATP);
			}
			else
			{
				sOut.Format(_T("Receive %s from ECU, Keep waiting"), *psATP);
			}
			PostMessageToUpdateHistory(nIndex, this, sOut);
		}
		else
		{
			sOut.Format(_T("Receive %s from ECU, ATP Restart OK"), *psATP);
			PostMessageToUpdateHistory(nIndex, this, sOut);
		}
	} while (!m_bItemResult[nIndex][ATPMODE] && retrycount > 0);
	delete psATP;

}



void RadarATPTestDlg::ThreadRePowerRadar(int nIndex)
{

	CString sOut;

	PostMessageToUpdateHistory(nIndex, this, L"Power off the radar");
	if (m_AtQuery[nIndex].SendRadarPowerCtrlCmd(RADAR_POWER_MS_OFF) == FALSE)
	{
		sOut.Format(L"Power off the radar NG");
	}
	else
	{
		sOut.Format(L"Power off the radar OK");
	}
	PostMessageToUpdateHistory(nIndex, this, sOut);

	PostMessageToUpdateHistory(nIndex, this, L"Power on the radar");
	if (m_AtQuery[nIndex].SendRadarPowerCtrlCmd(RADAR_POWER_MS_ON) == FALSE)
	{
		sOut.Format(L"Power on the radar NG");
	}
	else
	{
		sOut.Format(L"Power on the radar OK");
	}
	PostMessageToUpdateHistory(nIndex, this, sOut);
}

/*DWORD WINAPI ThreadSendEnter2CPU(LPVOID lParam)
{
	UserPoolData* poolData = (UserPoolData*)lParam;
	RadarATPTestDlg* pMain = (RadarATPTestDlg*)poolData->pData;
	int nIndex = poolData->nIndex;
	pMain->SendEnter2CPU(nIndex);

	return 0;
}*/

void RadarATPTestDlg::CheckCPUVer(int nIndex, RadarATPTestDlg* pMain)
{
	/*auto function = std::bind(&RadarATPTestDlg::ThreadCheckCPUVer, pMain, std::placeholders::_1);
	std::future<void> ff = m_pool.commit(function, nIndex);*/
	pMain->m_tpWorkerThreadPool.Run(ThreadCheckCPUVer, (LPVOID)pMain, nIndex, Low);

}


//void  RadarATPTestDlg::ThreadCheckCPUVer(int nIndex)
DWORD WINAPI ThreadCheckCPUVer(LPVOID lParam)
{
	UserPoolData* poolData = (UserPoolData*)lParam;
	RadarATPTestDlg* pMain = (RadarATPTestDlg*)poolData->pData;
	int nIndex = poolData->nIndex;

	CString str_checkRadarVersion;
	CString strCPUVersion, sOut;
	BOOL bResult = FALSE;
	CString extractedNumber, strCommand, strRespond;
	CString radarFilePath = pMain->m_stTestItem[0].strRADARFilePath;
	CString skuKeyword = L"SKU_";

	// Find the position of SKU_
	int skuPos = radarFilePath.Find(skuKeyword);

	// If SKU_ is found, extract the number after it
	if (skuPos != -1) {
		// Move the position to the end of SKU_
		skuPos += skuKeyword.GetLength();

		// Extract the number (assuming it's followed by an underscore or the end of the string)
		int underscorePos = radarFilePath.Find(L"_", skuPos);
		bResult = TRUE;
		if (underscorePos == -1) {
			underscorePos = radarFilePath.GetLength(); // Reached the end of the string
		}

		extractedNumber = radarFilePath.Mid(skuPos, underscorePos - skuPos);
		if (extractedNumber.CompareNoCase(L"8201") == 0) {
			strCommand = RAR_8201_CHECK_CMD;
			strRespond = RAR_8201_CHECK_CMD_RESPONSE;
		}
		else if (extractedNumber.CompareNoCase(L"8200") == 0) {
			strCommand = RAR_8200_CHECK_CMD;
			strRespond = RAR_8200_CHECK_CMD_RESPONSE;
		}
		else if (extractedNumber.CompareNoCase(L"7201") == 0) {
			strCommand = RAR_7201_CHECK_CMD;
			strRespond = RAR_7201_CHECK_CMD_RESPONSE;
		}
		else if (extractedNumber.CompareNoCase(L"7203") == 0) {
			strCommand = RAR_7203_CHECK_CMD;
			strRespond = RAR_7203_CHECK_CMD_RESPONSE;
		}
		else bResult = false;
	}
	if (bResult) {

		int iRetryCount = TEST_TIMES;
		do
		{
			sOut.Format(L"Send %s to ECU to check", strCommand);
			pMain->PostMessageToUpdateHistory(nIndex, pMain, sOut);
			//bResult = m_AtQuery[nIndex].GetCPUVer(RADAR_FW_RRB_CHECK_CMD, strCPUVersion);
			bResult = pMain->m_AtQuery[nIndex].CommandToECU(strCPUVersion, strCommand, strRespond);
			if (bResult) {
				if (pMain->m_stTestItem[nIndex].strCPUVer.CompareNoCase(strCPUVersion) == 0) {
					bResult = true;
					break;
				}
				else {
					bResult = false;
					sOut.Format(L"Receive : %s from ECU, not the same with expectation", strCPUVersion);
					pMain->PostMessageToUpdateHistory(nIndex, pMain, sOut);
				}
			}
			iRetryCount--;
		} while (iRetryCount > 0);
	}
	DataToPass* pData = new DataToPass;
	pData->strValue = strCPUVersion; // Assuming strLed is a CString
	pData->bValue = bResult;
	pData->strResult = pMain->m_stTestItem[nIndex].strCPUVer;
	pData->testItemIndex = CPUVER;
	pData->errorCode = RADAR_FW_CHECK_ERROR;
	// Assuming the bool value you want to pass
	if (pMain->PostMessage(WM_UPDATE_UI, nIndex, reinterpret_cast<LPARAM>(pData)) != 1)
	{
		delete pData; // Remember to delete the dynamically allocated object when done
		pData = nullptr;
	}
	return 0;
}


void RadarATPTestDlg::CheckMCUVer(int nIndex, RadarATPTestDlg* pMain)
{
	pMain->m_tpWorkerThreadPool.Run(ThreadCheckMCUVer, (LPVOID)pMain, nIndex, Low);
	//pMain->m_tpWorkerThreadPool.Run(ThreadCheckMCUVer, (LPVOID)pMain, nIndex, Low);
	//auto function = std::bind(&RadarATPTestDlg::ThreadCheckMCUVer, pMain, std::placeholders::_1);
	//std::future<void> ff = m_pool.commit(function, nIndex);
}
DWORD WINAPI ThreadCheckMCUVer(LPVOID lParam)
{
	UserPoolData* poolData = (UserPoolData*)lParam;
	RadarATPTestDlg* pMain = (RadarATPTestDlg*)poolData->pData;
	int nIndex = poolData->nIndex;
	int retrycount = TEST_TIMES;
	CString strMCUVer, sOut;
	BOOL bResult = FALSE;
	do
	{
		bResult = FALSE;
		sOut.Format(_T("Send %s to ECU"), ECU_FW_CHECK_CMD);
		pMain->PostMessageToUpdateHistory(nIndex, pMain, sOut);//Send to History
		bResult = pMain->m_AtQuery[nIndex].GetMCUVer(ECU_FW_CHECK_CMD, strMCUVer);
		if (bResult)
		{
			bResult = FALSE;
			pMain->PostMessageToUpdateHistory(nIndex, pMain, L"(Ps)Get MCU ver Pass!");
			if (pMain->m_stTestItem[nIndex].strMCUVer.CompareNoCase(strMCUVer) == 0)
			{
				bResult = TRUE;
				pMain->PostMessageToUpdateHistory(nIndex, pMain, L"(Ps)Check MCU ver Pass!");
				break;
			}
			else
			{
				bResult = FALSE;
				pMain->PostMessageToUpdateHistory(nIndex, pMain, L"(Er)Check MCU ver Fail,Retry!");
				if (retrycount == 1)
				{
					break;
				}
			}
		}
		else
		{
			pMain->PostMessageToUpdateHistory(nIndex, pMain, L"(Er)Get MCU ver Fail,Retry!");
		}
		/*if (!pMain->ResetRAR(nIndex))
		{
			pMain->PostMessageToUpdateHistory(nIndex, pMain, L"(Er)Reset RAR Fail,Retry!");
			if (!pMain->ResetRAR(nIndex))
			{
				bResult = FALSE;
				pMain->PostMessageToUpdateHistory(nIndex, pMain, L"(Er)Reset RAR Fail!");
				break;
			}
		}*/
		retrycount--;
	} while (retrycount > 0);
	//CString* pstrMCUVer = new CString(strMCUVer);
	/*if (pMain->PostMessage(WM_UPDATE_UI, WM_MCU_VER_RST + nIndex, LPARAM(pstrMCUVer)) != 1)
	{
		delete pstrMCUVer;
		pstrMCUVer = NULL;
	}*/
	//	this->m_bItemResult[nIndex][MCUVER] = bResult;
	DataToPass* pData = new DataToPass;
	pData->strValue = strMCUVer; // Assuming strLed is a CString
	pData->bValue = bResult;      // Assuming the bool value you want to pass
	pData->strResult = pMain->m_stTestItem[nIndex].strMCUVer; // the request firmware version.
	pData->testItemIndex = MCUVER;
	pData->errorCode = ECU_FW_CHECK_ERROR;
	if (pMain->PostMessage(WM_UPDATE_UI, nIndex, LPARAM(pData)) != 1)
	{
		delete pData;
		pData = nullptr;
	}
	return 0;

}

//void RadarATPTestDlg::ThreadCheckMCUVer(int nIndex)
//{
//	int retrycount = TEST_TIMES;
//	CString strMCUVer, sOut;
//	BOOL bResult = FALSE;
//	do
//	{
//		bResult = FALSE;
//		sOut.Format(_T("Send %s to ECU"), ECU_FW_CHECK_CMD);
//		PostMessageToUpdateHistory(nIndex, this, sOut);//Send to History
//		bResult = m_AtQuery[nIndex].GetMCUVer(ECU_FW_CHECK_CMD, strMCUVer);
//		if (bResult)
//		{
//			bResult = FALSE;
//			PostMessageToUpdateHistory(nIndex, this, L"(Ps)Get MCU ver Pass!");
//			if (m_stTestItem[nIndex].strMCUVer.CompareNoCase(strMCUVer) == 0)
//			{
//				bResult = TRUE;
//				PostMessageToUpdateHistory(nIndex, this, L"(Ps)Check MCU ver Pass!");
//				break;
//			}
//			else
//			{
//				bResult = FALSE;
//				PostMessageToUpdateHistory(nIndex, this, L"(Er)Check MCU ver Fail,Retry!");
//				if (retrycount == 1)
//				{
//					break;
//				}
//			}
//		}
//		else
//		{
//			PostMessageToUpdateHistory(nIndex, this, L"(Er)Get MCU ver Fail,Retry!");
//		}
//		// need to check
//		/*if (!ResetRAR(nIndex))
//		{
//			PostMessageToUpdateHistory(nIndex, this, L"(Er)Reset RAR Fail,Retry!");
//			if (!ResetRAR(nIndex))
//			{
//				bResult = FALSE;
//				PostMessageToUpdateHistory(nIndex, this, L"(Er)Reset RAR Fail!");
//				break;
//			}
//		}*/
//		retrycount--;
//	} while (retrycount > 0);
//	CString* pstrResult = new CString;
//	pstrResult->Format(L"%d%s", bResult ? 1 : 0, L"Check ECU firmware");// getSN);
//	this->PostMessageToUpdateHistory(nIndex, this, *pstrResult);
//	this->m_bItemResult[nIndex][MCUVER] = bResult;
//	DataToPass* pData = new DataToPass;
//	pData->strValue = strMCUVer; // Assuming strLed is a CString
//	pData->bValue = bResult;      // Assuming the bool value you want to pass
//	pData->strResult = m_stTestItem[nIndex].strMCUVer; // the request firmware version.
//	pData->testItemIndex = MCUVER;
//	pData->errorCode = ECU_FW_CHECK_ERROR;
//	if (PostMessage(WM_UPDATE_UI, nIndex, LPARAM(pData)) != 1)
//	{
//		delete pData;
//		pData = nullptr;
//	}
//}


// minh add here 
void RadarATPTestDlg::CheckIndicatorVer(int nIndex, RadarATPTestDlg* pMain)
{
	/*auto function = std::bind(&RadarATPTestDlg::ThreadCheckIndicatorVer, pMain, std::placeholders::_1);
	std::future<void> ff = m_pool.commit(function, nIndex);*/
	pMain->m_tpWorkerThreadPool.Run(ThreadCheckIndicatorVer, (LPVOID)pMain, nIndex, Low);

}
DWORD WINAPI ThreadCheckIndicatorVer(LPVOID lParam)

//void RadarATPTestDlg::ThreadCheckIndicatorVer(int nIndex)
{

	UserPoolData* poolData = (UserPoolData*)lParam;
	RadarATPTestDlg* pMain = (RadarATPTestDlg*)poolData->pData;
	int nIndex = poolData->nIndex;
	int iRetryCount = TEST_TIMES;
	CString strIndicatorVersion, sOut;
	BOOL bResult = FALSE;
	do
	{
		sOut.Format(L"Send %s to ECU", INDICATOR_FW_CHECK_CMD);
		pMain->PostMessageToUpdateHistory(nIndex, pMain, sOut);
		//bResult = m_AtQuery[nIndex].GetIndicatorVer(INDICATOR_FW_CHECK_CMD, strIndicatorVersion);
		bResult = pMain->m_AtQuery[nIndex].CommandToECU(strIndicatorVersion, INDICATOR_FW_CHECK_CMD, INDICATOR_FW_CHECK_RESPONSE);
		iRetryCount--;
		if (bResult == FALSE)//(strCPUVersion == L"0.0.0")
		{
			sOut.Format(L"Receive %s from ECU:", strIndicatorVersion);
			pMain->PostMessageToUpdateHistory(nIndex, pMain, sOut);
		}
		else
		{
			sOut.Format(L"Receive %s from ECU:", strIndicatorVersion);
			pMain->PostMessageToUpdateHistory(nIndex, pMain, sOut);
			if (pMain->m_stTestItem[nIndex].strIndicatorVer.CompareNoCase(strIndicatorVersion) == 0)
			{
				//If the version received, then break this loop 
				break;
			}
		}
	} while (iRetryCount > 0);
	DataToPass* pData = new DataToPass;
	pData->strValue = strIndicatorVersion; // Assuming strLed is a CString
	pData->bValue = bResult;      // Assuming the bool value you want to pass
	pData->strResult = pMain->m_stTestItem[nIndex].strIndicatorVer; // the request firmware version.
	pData->testItemIndex = INDICATORVER;
	pData->errorCode = INDICATOR_MCU_VER_ERROR;
	//CString* pstrIndicatorVersion = new CString(strIndicatorVersion);
	if (pMain->PostMessage(WM_UPDATE_UI, nIndex, LPARAM(pData)) != 1)
	{
		delete pData;
		pData = nullptr;
	}
	return 0;

}

// minh add 9/19/2023
void RadarATPTestDlg::CheckBuzzerMode(int nIndex, RadarATPTestDlg* pMain)
{
	pMain->m_tpWorkerThreadPool.Run(ThreadCheckBuzzerMode, (LPVOID)pMain, nIndex, Low);
	/*auto function = std::bind(&RadarATPTestDlg::ThreadCheckBuzzerMode, pMain, std::placeholders::_1);
	std::future<void> ff = m_pool.commit(function, nIndex);*/
}
DWORD WINAPI ThreadCheckBuzzerMode(LPVOID lParam)

{
	UserPoolData* poolData = (UserPoolData*)lParam;
	RadarATPTestDlg* pMain = (RadarATPTestDlg*)poolData->pData;
	int nIndex = poolData->nIndex;
	// select Normal, FA, SA mode ;
	CString SET_INDICATOR_CMCU_BUZZER_MODE;
	SET_INDICATOR_CMCU_BUZZER_MODE.Format(L"%s %s", SET_GENERAL_INDICATOR_CMCU_BUZZER_MODE, pMain->atpTestingModes[pMain->m_stTestItem[nIndex].testMode]);
	int iRetryCount = TEST_TIMES;
	CString strBuzzerMode, sOut;
	BOOL bResult = FALSE;
	do
	{
		sOut.Format(L"Set CMCU Buzzer mode�@", SET_INDICATOR_CMCU_BUZZER_MODE);
		pMain->PostMessageToUpdateHistory(nIndex, pMain, sOut);
		//bResult = m_AtQuery[nIndex].GetBuzzerMode(SET_INDICATOR_CMCU_BUZZER_MODE, strBuzzerMode);
		bResult = pMain->m_AtQuery[nIndex].CommandToECU(strBuzzerMode, SET_INDICATOR_CMCU_BUZZER_MODE, INDICATOR_BUZZER_RESPONSE);
		iRetryCount--;
		if (bResult == FALSE)//(strCPUVersion == L"0.0.0")
		{
			sOut.Format(L"Receive %s from ECU", strBuzzerMode);
			pMain->PostMessageToUpdateHistory(nIndex, pMain, sOut);

		}
		else
		{
			sOut.Format(L"Receive %s from ECU", strBuzzerMode);
			pMain->PostMessageToUpdateHistory(nIndex, pMain, sOut);
			if (pMain->atpTestingModes[pMain->m_stTestItem[nIndex].testMode].CompareNoCase(strBuzzerMode) == 0)
			{
				//If the version received, then break this loop 
				do
				{

					sOut.Format(L"GET CMCU Buzzer mode�@", GET_CMCU_BUZZER_MODE);
					pMain->PostMessageToUpdateHistory(nIndex, pMain, sOut);

					bResult = pMain->m_AtQuery[nIndex].CommandToECU(strBuzzerMode, GET_CMCU_BUZZER_MODE, INDICATOR_BUZZER_RESPONSE);
					//bResult = m_AtQuery[nIndex].GetBuzzerMode(GET_CMCU_BUZZER_MODE, strBuzzerMode);
					iRetryCount--;
					if (bResult == FALSE)//(strCPUVersion == L"0.0.0")
					{
						sOut.Format(L"Receive %s from ECU but the current testMode is %s  ", strBuzzerMode, pMain->atpTestingModes[pMain->m_stTestItem[nIndex].testMode]);
						pMain->PostMessageToUpdateHistory(nIndex, pMain, sOut);
					}
					else
					{
						sOut.Format(L"Receive %s from ECU  the current testMode is %s ", strBuzzerMode, pMain->atpTestingModes[pMain->m_stTestItem[nIndex].testMode]);
						pMain->PostMessageToUpdateHistory(nIndex, pMain, sOut);
						if (pMain->atpTestingModes[pMain->m_stTestItem[nIndex].testMode].CompareNoCase(strBuzzerMode) == 0) { break; }
					}
				} while (iRetryCount > 0);

				break;
			}
		}
	} while (iRetryCount > 0);

	DataToPass* pData = new DataToPass;
	pData->strValue = bResult ? L"PASS" : L"FAIL"; // Assuming strLed is a CString
	pData->bValue = bResult;      // Assuming the bool value you want to pass
	pData->strResult = pMain->atpTestingModes[pMain->m_stTestItem[nIndex].testMode];
	pData->testItemIndex = BUZZERMODE;
	pData->errorCode = BUZZER_MODE_ERROR;
	if (pMain->PostMessage(WM_UPDATE_UI, nIndex, reinterpret_cast<LPARAM>(pData)) != 1)
	{
		delete pData; // Remember to delete the dynamically allocated object when done
		pData = nullptr;
	}
	return 0;
}


void RadarATPTestDlg::CheckLeds(int nIndex, RadarATPTestDlg* pMain)
{
    DataToPass* pData = new DataToPass;
    pData->strValue = L"PASS";
    pData->bValue = TRUE;
    pData->strResult = L"";
    pData->testItemIndex = INITIAL;
    pData->errorCode = L"LED";
    if (pMain->PostMessage(WM_UPDATE_UI, nIndex, reinterpret_cast<LPARAM>(pData)) != 1)
    {
        delete pData;
        pData = nullptr;
    }
}




// Removed: ThreadCheckLeds implementation
void RadarATPTestDlg::FACheckLeds(int nIndex, RadarATPTestDlg* pMain)
{
	auto function = std::bind(&RadarATPTestDlg::ThreadFACheckLeds, pMain, std::placeholders::_1);
	std::future<void> ff = m_pool.commit(function, nIndex);
}
void RadarATPTestDlg::ThreadFACheckLeds(int nIndex)
{
	EnterATPMode(nIndex);
	CString set_indicator_led_mode, indicator_led_respond;
	set_indicator_led_mode.Format(L"%s%s", SET_INDICATOR_CMCU_LED_MODE, atpTestingModes[m_stTestItem[nIndex].testMode]); // 1 for normal test, 2 for sa test, 3 for FA test.
	indicator_led_respond.Format(L"%s %s", INDICATOR_LED_RESPONSE, atpTestingModes[m_stTestItem[nIndex].testMode]);
	CString strLed, sOut, command;
	BOOL bResult = FALSE;
	CString strTestPartern, tempResult;
	runningIndicatorTimer[nIndex] = FALSE;
	led_indicator[nIndex] = FALSE;
	for (int testPattern = 0; testPattern <= 5; testPattern++) {
		int iRetryCount = TEST_TIMES;
		int iRetryCount_s = TEST_TIMES;
		strTestPartern.Format(_T("%d"), testPattern);

		do
		{
			sOut.Format(L"Set CMCU LED %s #TestPattern%d", set_indicator_led_mode, testPattern);
			PostMessageToUpdateHistory(nIndex, this, sOut);
			command.Format(L"%s %d", set_indicator_led_mode, testPattern);
			//bResult = m_AtQuery[nIndex].GetLedTestPattern(sOut, strLed);

			bResult = m_AtQuery[nIndex].CommandToECU(strLed, command, indicator_led_respond);
			iRetryCount--;

			if (!bResult)
			{
				sOut.Format(L"Can not command %s to ECU", command);
				PostMessageToUpdateHistory(nIndex, this, command);
				// need to check here.
				//ThreadRePowerRadar(nIndex); //20230207Richard: Use AT+POW= 0 to power off radar then AT+POW= 3 to power on radar to get radar version.
			}
			else break;
		} while (iRetryCount > 0);
		if (bResult)
		{
			UINT timerID = INDICATOR_TIMER1 + nIndex;
			SetTimer(timerID, 3000, nullptr);
			runningIndicatorTimer[nIndex] = TRUE;
			while (TRUE) {
				// check timer 
				if (!runningIndicatorTimer[nIndex]) {
					break;
				}
			}
			bResult = led_indicator[nIndex];
		}


		if (!bResult)  break;
		led_indicator[nIndex] = FALSE;
	}
	DataToPass* pData = new DataToPass;
	pData->strValue = L""; // Assuming strLed is a CString
	pData->bValue = bResult;      // Assuming the bool value you want to pass
	pData->strResult = L"";
    pData->testItemIndex = INITIAL;
    pData->errorCode = L"LED";
	if (PostMessage(WM_UPDATE_UI, nIndex, reinterpret_cast<LPARAM>(pData)) != 1)
	{
		// Write a log file.
		delete pData; // Remember to delete the dynamically allocated object when done
		pData = nullptr;
	}
}



// end minh add 
void RadarATPTestDlg::DoTestInit(int nIndex, RadarATPTestDlg* pMain)
{
	auto function = std::bind(&RadarATPTestDlg::ThreadDoTestInit, pMain, std::placeholders::_1);
	std::future<void> ff = m_pool.commit(function, nIndex);
}

//Set Arduino ECU on

void RadarATPTestDlg::ThreadDoTestInit(int nIndex)
{
	CString strErrorMessage;
	//CRITICAL_SECTION cs;
	int nFindToken = 0;
	int nCount = 0;
	CString strFindRetestTxtPath;
	CString strResult;
	CString strLength;
	CString strRetestCount;
	//InitializeCriticalSection(pMain->critical_section);//m_CriticalSection);
	if (m_chkGS.GetCheck() == BST_UNCHECKED)
	{
		strFindRetestTxtPath.Format(L".//Retest//%s.txt", m_strSerialNumber[nIndex]);
		if (PathFileExists(strFindRetestTxtPath) != 0)
		{
			GetFileData(strFindRetestTxtPath, strResult);
			DeleteFile(strFindRetestTxtPath);
			strLength = L"Retest:";
			nCount = strLength.GetLength();
			nFindToken = strResult.Find(L"Retest:");
			if (nFindToken != -1)
			{
				strRetestCount = strResult.Mid(nFindToken + nCount, 1);
				m_strRetestCount[nIndex] = strRetestCount;
			}
		}
	}
	if (DoTestInitJob(nIndex) == FALSE)
	{
		m_stTimerRst[nIndex].SetText(L"FAIL").SetFontSize(14).SetTextColor(RED).SetFontBold(true);
		if (m_chkGS.GetCheck() == BST_UNCHECKED)
		{
			if (_ttoi(m_strRetestCount[nIndex]) < 2)
			{
				strFindRetestTxtPath.Format(L".//Retest//%s.txt", m_strSerialNumber[nIndex]);
				strRetestCount.Format(L"Retest:%d", _ttoi(m_strRetestCount[nIndex]) + 1);
				WriteFileData(strFindRetestTxtPath, strRetestCount);
				m_bRepeatTest[nIndex] = TRUE;
			}
		}
		m_bTestEnd[nIndex] = TRUE;
		m_strSerialNumber[nIndex].Empty();
		//m_fileSNLog[nIndex].Close();
		logFile[nIndex].CloseLogFile();
	}
	else
	{
		SetStatusIndex(nIndex, 0); // set current test item index is  0; 
		m_iVisit[nIndex] = 0;
		//if (pMain->m_bSequential == TRUE && nIndex > 0)
		//{
		//	int i = nIndex;
		//	Sleep(1000);
		//	do
		//	{
		//		while (pMain->GetStatusIndex(nIndex - 1) == 0 && !pMain->m_strSerialNumber[nIndex - 1].IsEmpty())
		//		{
		//			Sleep(1000);
		//			i--;
		//		}
		//	} while (i == 0);
	//	}
		//if (!pMain->m_bSequential && nIndex > 0)
		//{
		//	Sleep(nIndex * JOB_DELAY_TIME);
		//}
		m_iVisit[nIndex]++;
		if (m_stTestItem[nIndex].vTester.size() > 0)
		{
			PostMessageToUpdateCurrentTestItem(nIndex, this, m_stTestItem[nIndex].vTester[0].strItem);
			//while (pMain->m_bSequential == TRUE && pMain->m_bCriticalZone == TRUE)
			//{
			//	Sleep(1000);
			//}
			//EnterCriticalSection(&cs);
			//pMain->m_bCriticalZone = TRUE;
			//LeaveCriticalSection(&cs);
			Start(nIndex);
			SetTimer(TIMER_COUNT, 1000, NULL);
		}
	}
	//DeleteCriticalSection(&cs);
}

void RadarATPTestDlg::CheckCANTest(int nIndex, RadarATPTestDlg* pMain)
{
	/*auto function = std::bind(&RadarATPTestDlg::ThreadCheckCANTest, pMain, std::placeholders::_1);
	std::future<void> ff = m_pool.commit(function, nIndex);*/
	pMain->m_tpWorkerThreadPool.Run(ThreadCheckCANTest, (LPVOID)pMain, nIndex, Low);

}

//void RadarATPTestDlg::ThreadCheckCANTest(int nIndex)
DWORD WINAPI ThreadCheckCANTest(LPVOID lParam)
{
	UserPoolData* poolData = (UserPoolData*)lParam;
	RadarATPTestDlg* pMain = (RadarATPTestDlg*)poolData->pData;
	int nIndex = poolData->nIndex;
	BOOL bResult = FALSE;
	int retrycount = TEST_TIMES;
	CString sOut, strReturnValue;
	do
	{

		sOut.Format(_T("Send %s to ECU"), CAN_TEST_CMD);
		pMain->PostMessageToUpdateHistory(nIndex, pMain, sOut);
		bResult = pMain->m_AtQuery[nIndex].CommandToECU(strReturnValue, CAN_TEST_CMD, CAN_TEST_RESPONSE);
		//bResult = m_AtQuery[nIndex].CheckCANTest();
		if (!bResult)
		{
			pMain->PostMessageToUpdateHistory(nIndex, pMain, L"(Er)Check CANTest Fail,Retry!");
			/*if (retrycount == 1)
			{
				break;
			}*/
		}
		else
		{
			if (strReturnValue == L"0") {
				pMain->PostMessageToUpdateHistory(nIndex, pMain, L"(Ps)Check CANTest Pass!");
				break;
			}
			else bResult = FALSE;
		}
		retrycount--;
		pMain->PostMessageToUpdateHistory(nIndex, pMain, L"Reset Arduino!");
		pMain->ResetArduino(nIndex); // need to check here.
	} while (retrycount > 0);
	DataToPass* pData = new DataToPass;
	pData->strValue = bResult ? L"PASS" : L"FAIL";
	pData->bValue = bResult;
	pData->strResult = L"NA";
	pData->testItemIndex = CANTEST;
	pData->errorCode = CAN_TEST_ERROR;
	// Assuming the bool value you want to pass
	if (pMain->PostMessage(WM_UPDATE_UI, nIndex, reinterpret_cast<LPARAM>(pData)) != 1)
	{
		delete pData; // Remember to delete the dynamically allocated object when done
		pData = nullptr;
	}
	return 0;
	//CANTEST
	//PostMessage(WM_UPDATE_UI, WM_CAN_TEST_RST + nIndex, LPARAM(bResult));
}
// please check here. 
void RadarATPTestDlg::CheckMIXTest(int nIndex, RadarATPTestDlg* pMain)
{
	Mix_Test_critical_section.Lock();
	auto function = std::bind(&RadarATPTestDlg::ThreadCheckMIXTest, pMain, std::placeholders::_1);
	std::future<void> ff = m_pool.commit(function, nIndex);
	//pMain->m_tpWorkerThreadPool.Run(ThreadCheckMIXTest, (LPVOID)pMain, nIndex, Low);
	Mix_Test_critical_section.Unlock();
}

void  RadarATPTestDlg::ThreadCheckMIXTest(int nIndex)
{
	int retrycount = TEST_TIMES;
	CString sOut;
	CString strResult;
	CString strMixtest;
	BOOL bResult = FALSE;
	do
	{
		bResult = FALSE;
		sOut.Format(_T("Send %s to ECU"), MIX_TEST_CMD);
		PostMessageToUpdateHistory(nIndex, this, sOut);//Send to History
		bResult = m_AtQuery[nIndex].GetMIXTest(MIX_TEST_CMD, strMixtest);
		if (bResult)
		{
			bResult = FALSE;
			PostMessageToUpdateHistory(nIndex, this, L"(Ps)Get Mix Test Pass!");
			strResult = strMixtest.TrimLeft(MIX_TEST_RESPONSE);
			strResult = strResult.Left(1);
			if (_ttoi(strResult) == 1)
			{
				PostMessageToUpdateHistory(nIndex, this, L"(Ps)Check Mix Test Pass!");
				bResult = TRUE;
				break;
			}
			else
			{
				bResult = FALSE;
				PostMessageToUpdateHistory(nIndex, this, L"(Er)Check Mix Test Fail,Retry!");
				if (retrycount == 1)
				{
					break;
				}
			}
		}
		else
		{
			PostMessageToUpdateHistory(nIndex, this, L"(Er)Get Mix Test Fail,Retry!");
		}
		if (!ResetRAR(nIndex))
		{
			if (!ResetRAR(nIndex))
			{
				bResult = FALSE;
				PostMessageToUpdateHistory(nIndex, this, L"(Er)Reset RAR Fail!");
				break;
			}
		}
		retrycount--;
	} while (retrycount > 0);

	m_bItemResult[nIndex][MIXTEST] = bResult;
	CString* psMIXTest = new CString(strMixtest);
	if (PostMessage(WM_UPDATE_UI, WM_MIX_TEST_RST + nIndex, LPARAM(psMIXTest)) != 1)
	{
		delete psMIXTest;
		psMIXTest = NULL;
	}
}
void RadarATPTestDlg::CheckATPMode(int nIndex, RadarATPTestDlg* pMain)
{

	//pMain->m_tpWorkerThreadPool.Run(ThreadCheckATPMode, (LPVOID)pMain, nIndex, Low);
	auto function = std::bind(&RadarATPTestDlg::ThreadCheckATPMode, pMain, std::placeholders::_1);
	std::future<void> ff = m_pool.commit(function, nIndex);

}

void  RadarATPTestDlg::ThreadCheckATPMode(int nIndex)
{

	int retrycount = TEST_TIMES;
	int reTestCount = TEST_TIMES;
	BOOL bResult = FALSE;
	string str;
	CString strResult;
	CString sOut;
	do
	{
		bResult = FALSE;
		Sleep(3000);
		if (!m_AtQuery[nIndex].ReadDataFromSOC(strResult))
		{
			TRACE(L"m_AtQuery[nIndex].ReadDataFromSOC(strResult) fail!");
		}
		sOut.Format(_T("Send %s to ECU"), ATP_MODE_CMD);
		PostMessageToUpdateHistory(nIndex, this, sOut);//Send to History
		bResult = m_AtQuery[nIndex].CheckATPMode();
		if (!bResult)
		{
			PostMessageToUpdateHistory(nIndex, this, L"(Er)Check ATPMode Fail,Retry!");
			if (retrycount == 1)
			{
				break;
			}
		}
		else
		{
			bResult = FALSE;
			PostMessageToUpdateHistory(nIndex, this, L"(Ps)Check ATPMode Pass!");
			Sleep(200);
			bResult = m_AtQuery[nIndex].CheckCANTest();
			if (bResult)
			{
				PostMessageToUpdateHistory(nIndex, this, L"(Ps)Check CANTest Pass!");
				break;
			}
			else
			{
				PostMessageToUpdateHistory(nIndex, this, L"(Er)Check CANTest Fail,Retry!");
				if (retrycount == 1)
				{
					break;
				}
			}
		}
		retrycount--;
		PostMessageToUpdateHistory(nIndex, this, L"Reset Arduino!");
		ResetArduino(nIndex);
	} while (retrycount > 0);

	//if (bResult)
	//{
	//	sOut.Format(_T("Receive from ECU, OK"));
	//	pMain->PostMessageToUpdateHistory(nIndex, pMain, sOut);//Send to History
	//}
	//else
	//{
	//	if (reTestCount > 0)
	//	{
	//		sOut.Format(_T("ATP No response,Reset the device now"));
	//		pMain->PostMessageToUpdateHistory(nIndex, pMain, sOut);//Send to History
	//		//ATP Fail Reset the device to do again
	//		ThreadResetDevice(lParam);
	//		reTestCount--;
	//		retrycount = TEST_TIMES;
	//		goto RETEST;
	//	}
	//	else
	//	{
	//		sOut.Format(_T("ATP Fail 3 times,Progarm Fail"));
	//		pMain->PostMessageToUpdateHistory(nIndex, pMain, sOut);//Send to History
	//	}
	//}
	m_bItemResult[nIndex][ATPMODE] = bResult;
	PostMessage(WM_UPDATE_UI, WM_ATP_MODE_RST + nIndex, LPARAM(bResult));

}

void RadarATPTestDlg::CheckDataCollect(int nIndex, RadarATPTestDlg* pMain)
{
	//pMain->m_tpWorkerThreadPool.Run(ThreadCheckDataCollect, (LPVOID)pMain, nIndex, Low);
	auto function = std::bind(&RadarATPTestDlg::ThreadCheckDataCollect, pMain, std::placeholders::_1);
	std::future<void> ff = m_pool.commit(function, nIndex);
}
void RadarATPTestDlg::ThreadCheckDataCollect(int nIndex)
{
	int iRADAR_BANK = 0;
	int retrycount = TEST_TIMES;
	CString sOut;

	int j = 0, k = 0;
	CString sSignal;//, sSignal1;
	CString* psRRF = new CString();
	do
	{
		sOut.Format(_T("Send %s to ECU"), SIGNAL_TEST_CMD);
		PostMessageToUpdateHistory(nIndex, this, sOut);//Send to History
		m_bItemResult[nIndex][DATACOLLECT] = m_AtQuery[nIndex].ResponseMode(SIGNAL_TEST_CMD, SIGNAL_TEST_START_RESPONSE, m_stTestItem[nIndex].strRRFMode, NULL, *psRRF);
		retrycount--;
		if (!m_bItemResult[nIndex][DATACOLLECT])
		{
			PostMessageToUpdateHistory(nIndex, this, L"RRFG mode start retry");
		}
	} while (!m_bItemResult[nIndex][DATACOLLECT] && retrycount > 0);

	if (m_bItemResult[nIndex][DATACOLLECT])
	{
		sOut.Format(_T("Receive %s from ECU"), *psRRF);
		PostMessageToUpdateHistory(nIndex, this, sOut);//Send to History
		for (int i = 0; i < DISCARD_INIT_SENTENCE; i++)
		{
			m_sSignal[nIndex][0] = m_AtQuery[nIndex].GetRADARSignalSentence();

			if (!m_sSignal[nIndex][0].IsEmpty())
			{
				sOut.Format(_T("Rcv Discard sentence %d.%s from ECU"), i, m_sSignal[nIndex][0]);
				PostMessageToUpdateHistory(nIndex, this, sOut);//Send to History
			}
			else
			{
				sOut.Format(_T("Something wrong while Receive Discard %dRRF sentence from ECU"), i);
				PostMessageToUpdateHistory(nIndex, this, sOut);//Send to History
				break;
			}
		}
		sOut.Format(_T("Begin to collect the RRFG Signal"));
		PostMessageToUpdateHistory(nIndex, this, sOut);//Send to History
		for (int i = 0; i < COLLECT_SIG_SENTENCE; i++)
		{
			m_sSignal[nIndex][i] = m_AtQuery[nIndex].GetRADARSignalSentence();

			if (!m_sSignal[nIndex][i].IsEmpty())
			{
				sOut.Format(_T("Rcv Signal %d.%s from ECU"), i, m_sSignal[nIndex][i]);
				PostMessageToUpdateHistory(nIndex, this, sOut);//Send to History
				m_bItemResult[nIndex][BANK0] = TRUE;
			}
			else
			{
				sOut.Format(_T("Something wrong while Rcv Signal %dRRF sentence from ECU"), i);
				PostMessageToUpdateHistory(nIndex, this, sOut);//Send to History
				m_bItemResult[nIndex][BANK0] = FALSE;
				break;
			}
		}
	}
	else
	{
		sOut.Format(_T("Can't Receive %s from ECU"), m_stTestItem[nIndex].strRRFMode);
		PostMessageToUpdateHistory(nIndex, this, sOut);//Send to History
		m_bItemResult[nIndex][BANK0] = FALSE;
	}

	m_bItemResult[nIndex][BANK1] = m_bItemResult[nIndex][BANK0];
	if (PostMessage(WM_UPDATE_UI, WM_ST_DATACOLLECT_RST + nIndex, LPARAM(psRRF)) != 1)
	{
		delete psRRF;
		psRRF = NULL;
	}

}





void RadarATPTestDlg::CheckBank0(int nIndex, RadarATPTestDlg* pMain)
{
	//pMain->m_tpWorkerThreadPool.Run(ThreadCheckBank0, (LPVOID)pMain, nIndex, Low);
	auto function = std::bind(&RadarATPTestDlg::ThreadCheckBank, pMain, std::placeholders::_1, std::placeholders::_2);
	std::future<void> ff = m_pool.commit(function, nIndex, 0);

}

void RadarATPTestDlg::CheckBank1(int nIndex, RadarATPTestDlg* pMain)
{
	//pMain->m_tpWorkerThreadPool.Run(ThreadCheckBank1, (LPVOID)pMain, nIndex, Low);
	auto function = std::bind(&RadarATPTestDlg::ThreadCheckBank, pMain, std::placeholders::_1, std::placeholders::_2);
	std::future<void> ff = m_pool.commit(function, nIndex, 1);
}

void RadarATPTestDlg::ThreadCheckBank(int  nIndex, int Bank) {

	int iRADAR_BANK = Bank;

	//BOOL bResult = FALSE;
	int retrycount = TEST_TIMES;
	CString sOut;
	double dValue;
	double dDCTerm[NO_OF_DCTerm_PerLine], dSum_DCTerm[NO_OF_DCTerm_PerLine], dAvg_DCTerm[NO_OF_DCTerm_PerLine];
	double dSum_OBJECT_POS[NO_OF_OBJECT_PerLine], dSum_OBJECT_ANG[NO_OF_OBJECT_PerLine], dSum_OBJECT_CNO[NO_OF_OBJECT_PerLine];
	int j = 0, k = 0;
	CString sSignal;
	CString* psRRF = new CString();
	int theBank = iRADAR_BANK == 0 ? BANK0 : BANK1;
	int messageBase = (theBank == 0) ? WM_ST_BANK0_RST : WM_ST_BANK1_RST;
	if (this->m_bItemResult[nIndex][theBank])
	{
		for (int i = 0; i < NO_OF_DCTerm_PerLine; i++)
		{
			dSum_DCTerm[i] = 0.0;
			dAvg_DCTerm[i] = 0.0;
		}
		for (int i = 0; i < NO_OF_OBJECT_PerLine; i++)
		{
			dSum_OBJECT_POS[i] = 0.0;
			dSum_OBJECT_ANG[i] = 0.0;
			dSum_OBJECT_CNO[i] = 0.0;
		}
		sOut.Format(_T("Begin to extract the RRFG%d Signal"), iRADAR_BANK);
		this->PostMessageToUpdateHistory(nIndex, this, sOut);//Send to History
		for (int i = 0; i < COLLECT_SIG_SENTENCE; i++)
		{
			int nLength = 0;
			int nFindToken = 0;

			nLength = this->m_sSignal[nIndex][i].GetLength();
			if (nLength != 0)
			{

				nFindToken = this->m_sSignal[nIndex][i].Find(SIGNAL_TEST_G1_SENTENCE);
				//	break;
				//}
				if (nFindToken != -1)
				{
					this->m_AtQuery[nIndex].GetResponseChecksum(this->m_sSignal[nIndex][i].Right(nLength - nFindToken - 7), sSignal);
				}
			}
			sOut.Format(_T("Process RRF%d %d.%s from ECU"), iRADAR_BANK, i, sSignal);
			this->PostMessageToUpdateHistory(nIndex, this, sOut);//Send to History
			if (!sSignal.IsEmpty())
			{
				int nFindToken = 0, nLength = 0;
				CString sItem, sTmp;

				sTmp = sSignal;
				for (j = 0; j < NO_OF_DCTerm_PerLine; j++)//
				{
					nFindToken = sTmp.Find(_T(","));
					if (nFindToken != -1)
					{
						sItem = sTmp.Left(nFindToken);
						dDCTerm[j] = _wtof(sItem);

						sTmp = sTmp.Mid(nFindToken + 1);
						dSum_DCTerm[j] += dDCTerm[j];
					}
					else
					{
						continue;
					}
				}

				for (j = 0; j < NO_OF_OBJECT_PerLine; j++)//
				{
					for (k = 0; k < 3; k++)
					{
						if (j == NO_OF_OBJECT_PerLine - 1 && k == 2)
						{
							nFindToken = sTmp.GetLength();
						}
						else
						{
							nFindToken = sTmp.Find(_T(","));
						}
						if (nFindToken != -1)
						{
							sItem = sTmp.Left(nFindToken);
							dValue = _wtof(sItem);
							switch (k)
							{
							case 0:
								dSum_OBJECT_POS[j] += dValue;
								break;
							case 1:
								dValue = 10 * log10(dValue);//power conversion
								dSum_OBJECT_CNO[j] += dValue;
								break;
							case 2:
								dSum_OBJECT_ANG[j] += dValue;
								break;
							}
							if (j != NO_OF_OBJECT_PerLine && k != 3)
							{
								sTmp = sTmp.Mid(nFindToken + 1);
							}
						}
					}
				}
			}
			else
			{
				sOut.Format(_T("Something wrong while Receive %dSignal Sentence from ECU"), i);
				this->PostMessageToUpdateHistory(nIndex, this, sOut);//Send to History
				break;
			}
		}

		// Get DCTerm
		this->m_stTestItem[nIndex].m_sDCTerm[iRADAR_BANK] = _T("");
		for (j = 0; j < NO_OF_DCTerm_PerLine - 1; j++)//
		{
			dAvg_DCTerm[j] = dSum_DCTerm[j] / COLLECT_SIG_SENTENCE;
			dAvg_DCTerm[j] = 10.0 * log10(dAvg_DCTerm[j]);
			this->m_stTestItem[nIndex].m_sDCTerm[iRADAR_BANK].Format(_T("%s%.2f,"), this->m_stTestItem[nIndex].m_sDCTerm[iRADAR_BANK], dAvg_DCTerm[j]);
		}
		dAvg_DCTerm[NO_OF_DCTerm_PerLine - 1] = dSum_DCTerm[NO_OF_DCTerm_PerLine - 1] / COLLECT_SIG_SENTENCE;
		dAvg_DCTerm[NO_OF_DCTerm_PerLine - 1] = 10.0 * log10(dAvg_DCTerm[NO_OF_DCTerm_PerLine - 1]);
		this->m_stTestItem[nIndex].m_sDCTerm[iRADAR_BANK].Format(_T("%s%.2f"), this->m_stTestItem[nIndex].m_sDCTerm[iRADAR_BANK], dAvg_DCTerm[NO_OF_DCTerm_PerLine - 1]);
		this->PostMessageToUpdateHistory(nIndex, this, this->m_stTestItem[nIndex].m_sDCTerm[iRADAR_BANK]);//Send to History
		for (j = 0; j < NO_OF_OBJECT_PerLine; j++)//
		{
			this->m_stTestItem[nIndex].m_fObject_Pos[iRADAR_BANK][j] = dSum_OBJECT_POS[j] / COLLECT_SIG_SENTENCE;
			this->m_stTestItem[nIndex].m_fObject_Ang[iRADAR_BANK][j] = dSum_OBJECT_ANG[j] / COLLECT_SIG_SENTENCE;
			this->m_stTestItem[nIndex].m_fObject_CNO[iRADAR_BANK][j] = dSum_OBJECT_CNO[j] / COLLECT_SIG_SENTENCE;
			sOut.Format(_T("OBJECT%dPOS = %.2f,"), j, this->m_stTestItem[nIndex].m_fObject_Pos[iRADAR_BANK][j]);
			this->PostMessageToUpdateHistory(nIndex, this, sOut);//Send to History
			sOut.Format(_T("OBJECT%dANG = %.2f,"), j, this->m_stTestItem[nIndex].m_fObject_Ang[iRADAR_BANK][j]);
			this->PostMessageToUpdateHistory(nIndex, this, sOut);//Send to History
			sOut.Format(_T("OBJECT%dCNO = %.2f,"), j, this->m_stTestItem[nIndex].m_fObject_CNO[iRADAR_BANK][j]);
			this->PostMessageToUpdateHistory(nIndex, this, sOut);//Send to History
		}
	}
	else
	{
		sOut.Format(_T("Can't Receive %s from ECU"), this->m_stTestItem[nIndex].strRRFMode);
		this->PostMessageToUpdateHistory(nIndex, this, sOut);//Send to History
	}

	//MES processing
	this->PostMessage(WM_UPDATE_UI, messageBase + nIndex);

}


void RadarATPTestDlg::ThreadCheckSTPOS(int nIndex, int iBank_no, int iObject_no)
{

	BOOL bResult = FALSE, bRRFResult = FALSE;
	//int iBank_no = 0, iObject_no = 0;

	if (abs(this->m_stTestItem[nIndex].m_fObject_Pos[iBank_no][iObject_no] - this->m_stTestItem[nIndex].m_fCriteria_Pos[iBank_no][iObject_no]) - ERROR_TOLERANCE < this->m_stTestItem[nIndex].m_fDelta_Pos[iBank_no][iObject_no])
	{
		bResult = TRUE;
	}

	int message =
		iBank_no == 0 && iObject_no == 0 ? WM_ST_POS_0_0_RST :
		iBank_no == 0 && iObject_no == 1 ? WM_ST_POS_0_1_RST :
		iBank_no == 0 && iObject_no == 2 ? WM_ST_POS_0_2_RST :
		iBank_no == 0 && iObject_no == 3 ? WM_ST_POS_0_3_RST :
		iBank_no == 1 && iObject_no == 0 ? WM_ST_POS_1_0_RST :
		iBank_no == 1 && iObject_no == 1 ? WM_ST_POS_1_1_RST :
		iBank_no == 1 && iObject_no == 2 ? WM_ST_POS_1_2_RST :
		iBank_no == 1 && iObject_no == 3 ? WM_ST_POS_1_3_RST :
		0; // Set a default value in case none of the conditions are true.
	this->PostMessage(WM_UPDATE_UI, message, LPARAM(bResult));

}


// Helper function to perform the common logic of CheckSTPOS functions.
void RadarATPTestDlg::CheckSTPOS_Helper(int nIndex, RadarATPTestDlg* pMain, int iBank_no, int iObject_no)
{
	auto function = std::bind(&RadarATPTestDlg::ThreadCheckSTPOS, pMain, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3);
	std::future<void> ff = m_pool.commit(function, nIndex, iBank_no, iObject_no);
}

// Macro to define the CheckSTPOS functions with different indices.
#define DEFINE_CHECKSTPOS_FUNCTION(index, bank, object) \
void RadarATPTestDlg::CheckSTPOS_##index(int nIndex, RadarATPTestDlg* pMain) \
{ \
    CheckSTPOS_Helper(nIndex, pMain, bank, object); \
}
// Example: Generate CheckSTPOS_0_0, CheckSTPOS_1_0, CheckSTPOS_1_1, and so on.
DEFINE_CHECKSTPOS_FUNCTION(0_0, 0, 0)
DEFINE_CHECKSTPOS_FUNCTION(0_1, 0, 1)
DEFINE_CHECKSTPOS_FUNCTION(0_2, 0, 2)
DEFINE_CHECKSTPOS_FUNCTION(0_3, 0, 3)
DEFINE_CHECKSTPOS_FUNCTION(1_0, 1, 0)
DEFINE_CHECKSTPOS_FUNCTION(1_1, 1, 1)
DEFINE_CHECKSTPOS_FUNCTION(1_2, 1, 2)
DEFINE_CHECKSTPOS_FUNCTION(1_3, 1, 3)

void RadarATPTestDlg::ThreadCheckSTANG(int nIndex, int iBank_no, int iObject_no)
{

	BOOL bResult = FALSE, bRRFResult = FALSE;
	if (abs(this->m_stTestItem[nIndex].m_fObject_Ang[iBank_no][iObject_no] - this->m_stTestItem[nIndex].m_fCriteria_Ang[iBank_no][iObject_no]) - ERROR_TOLERANCE < this->m_stTestItem[nIndex].m_fDelta_Ang[iBank_no][iObject_no])
	{
		bResult = TRUE;
	}
	int message =
		iBank_no == 0 && iObject_no == 0 ? WM_ST_ANG_0_0_RST :
		iBank_no == 0 && iObject_no == 1 ? WM_ST_ANG_0_1_RST :
		iBank_no == 0 && iObject_no == 2 ? WM_ST_ANG_0_2_RST :
		iBank_no == 0 && iObject_no == 3 ? WM_ST_ANG_0_3_RST :
		iBank_no == 1 && iObject_no == 0 ? WM_ST_ANG_1_0_RST :
		iBank_no == 1 && iObject_no == 1 ? WM_ST_ANG_1_1_RST :
		iBank_no == 1 && iObject_no == 2 ? WM_ST_ANG_1_2_RST :
		iBank_no == 1 && iObject_no == 3 ? WM_ST_ANG_1_3_RST :
		0; // Set a default value in case none of the conditions are true.
	this->PostMessage(WM_UPDATE_UI, message, LPARAM(bResult));
}

void RadarATPTestDlg::CheckSTANG_Helper(int nIndex, RadarATPTestDlg* pMain, int iBank_no, int iObject_no)
{
	auto function = std::bind(&RadarATPTestDlg::ThreadCheckSTANG, pMain, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3);
	std::future<void> ff = m_pool.commit(function, nIndex, iBank_no, iObject_no);
}

// Macro to define the CheckSTPOS functions with different indices.
#define DEFINE_CHECKSTANG_FUNCTION(index, bank, object) \
void RadarATPTestDlg:: CheckSTANG_##index(int nIndex, RadarATPTestDlg* pMain) \
{ \
    CheckSTANG_Helper(nIndex, pMain, bank, object); \
}
// Example: Generate CheckSTANG_0_0, CheckSTANG_1_0, CheckSTANG_1_1, and so on.
DEFINE_CHECKSTANG_FUNCTION(0_0, 0, 0)
DEFINE_CHECKSTANG_FUNCTION(0_1, 0, 1)
DEFINE_CHECKSTANG_FUNCTION(0_2, 0, 2)
DEFINE_CHECKSTANG_FUNCTION(0_3, 0, 3)
DEFINE_CHECKSTANG_FUNCTION(1_0, 1, 0)
DEFINE_CHECKSTANG_FUNCTION(1_1, 1, 1)
DEFINE_CHECKSTANG_FUNCTION(1_2, 1, 2)
DEFINE_CHECKSTANG_FUNCTION(1_3, 1, 3)


void RadarATPTestDlg::ThreadCheckSTCNO(int nIndex, int iBank_no, int iObject_no)
{
	BOOL bResult = FALSE, bRRFResult = FALSE;
	if (abs(this->m_stTestItem[nIndex].m_fObject_CNO[iBank_no][iObject_no] - this->m_stTestItem[nIndex].m_fCriteria_CNO[iBank_no][iObject_no]) - ERROR_TOLERANCE < this->m_stTestItem[nIndex].m_fDelta_CNO[iBank_no][iObject_no])
	{
		bResult = TRUE;
	}

	int message =
		iBank_no == 0 && iObject_no == 0 ? WM_ST_CNO_0_0_RST :
		iBank_no == 0 && iObject_no == 1 ? WM_ST_CNO_0_1_RST :
		iBank_no == 0 && iObject_no == 2 ? WM_ST_CNO_0_2_RST :
		iBank_no == 0 && iObject_no == 3 ? WM_ST_CNO_0_3_RST :
		iBank_no == 1 && iObject_no == 0 ? WM_ST_CNO_1_0_RST :
		iBank_no == 1 && iObject_no == 1 ? WM_ST_CNO_1_1_RST :
		iBank_no == 1 && iObject_no == 2 ? WM_ST_CNO_1_2_RST :
		iBank_no == 1 && iObject_no == 3 ? WM_ST_CNO_1_3_RST :
		0; // Set a default value in case none of the conditions are true.
	this->PostMessage(WM_UPDATE_UI, message, LPARAM(bResult));
}


void RadarATPTestDlg::CheckSTCNO_Helper(int nIndex, RadarATPTestDlg* pMain, int iBank_no, int iObject_no)
{
	auto function = std::bind(&RadarATPTestDlg::ThreadCheckSTCNO, pMain, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3);
	std::future<void> ff = m_pool.commit(function, nIndex, iBank_no, iObject_no);
}

// Macro to define the CheckSTPOS functions with different indices.
#define DEFINE_CHECKSTCNO_FUNCTION(index, bank, object) \
void RadarATPTestDlg:: CheckSTCNO_##index(int nIndex, RadarATPTestDlg* pMain) \
{ \
    CheckSTCNO_Helper(nIndex, pMain, bank, object); \
}
// Example: Generate CheckSTANG_0_0, CheckSTANG_1_0, CheckSTANG_1_1, and so on.
DEFINE_CHECKSTCNO_FUNCTION(0_0, 0, 0)
DEFINE_CHECKSTCNO_FUNCTION(0_1, 0, 1)
DEFINE_CHECKSTCNO_FUNCTION(0_2, 0, 2)
DEFINE_CHECKSTCNO_FUNCTION(0_3, 0, 3)
DEFINE_CHECKSTCNO_FUNCTION(1_0, 1, 0)
DEFINE_CHECKSTCNO_FUNCTION(1_1, 1, 1)
DEFINE_CHECKSTCNO_FUNCTION(1_2, 1, 2)
DEFINE_CHECKSTCNO_FUNCTION(1_3, 1, 3)



/*void RadarATPTestDlg::ExitSTMode(int nIndex, RadarATPTestDlg* pMain)
{
	pMain->m_tpWorkerThreadPool.Run(ThreadExitSTMode, (LPVOID)pMain, nIndex, Low);
}

DWORD WINAPI ThreadExitSTMode(LPVOID lParam)
{
	UserPoolData* poolData = (UserPoolData*)lParam;
	RadarATPTestDlg* pMain = (RadarATPTestDlg*)poolData->pData;
	int nIndex = poolData->nIndex;
	BOOL bResult = FALSE;
	int retrycount = TEST_TIMES;
	CString sOut;

	Sleep(1000);
	do
	{
		sOut.Format(_T("Send %s to ECU"), SIGNAL_TEST_STOP_CMD);
		pMain->PostMessageToUpdateHistory(nIndex, pMain, sOut);//Send to History
		pMain->m_AtQuery[nIndex].ExitSTMode(SIGNAL_TEST_STOP_CMD, bResult);
		retrycount--;
		if (!bResult)
		{
			pMain->PostMessageToUpdateHistory(nIndex, pMain, L"RRFG0 mode stop retry");
		}
	} while (!bResult && retrycount > 0);

	if (bResult)
	{
		sOut.Format(_T("Receive %s from ECU"), SIGNAL_TEST_STOP_RESPONSE);
		pMain->PostMessageToUpdateHistory(nIndex, pMain, sOut);//Send to History
	}

	pMain->PostMessage(WM_UPDATE_UI, WM_ST_EXIT_RST + nIndex, LPARAM(bResult));

	return 0;
}
*/

void RadarATPTestDlg::CheckWriteECUSNRst(int nIndex, RadarATPTestDlg* pMain)
{
	auto function = std::bind(&RadarATPTestDlg::ThreadCheckWSN, pMain, std::placeholders::_1);
	std::future<void> ff = m_pool.commit(function, nIndex);
}

void RadarATPTestDlg::ThreadCheckWSN(int nIndex)
{

	int retrycount = TEST_TIMES;
	BOOL bResult = FALSE;

	CString sOut, tempSerialNumber;
	do
	{
		sOut.Format(_T("Send %s %s to ECU"), ECU_SN_WRITE_CMD, this->m_strSerialNumber[nIndex]);
		this->PostMessageToUpdateHistory(nIndex, this, sOut);//Send to History
		sOut.Format(_T("%s %s"), ECU_SN_WRITE_CMD, this->m_strSerialNumber[nIndex]);
		//CString tempSerialNumber;
		//bResult = this->m_AtQuery[nIndex].WriteDeviceID(this->m_strSerialNumber[nIndex]);
		bResult = this->m_AtQuery[nIndex].CommandToECU(tempSerialNumber, sOut, ECU_SN_WRITE_RESPONSE);
		if (bResult)
		{
			if (tempSerialNumber == "0") {
				this->PostMessageToUpdateHistory(nIndex, this, L"(Ps)Write ECU SN Pass!");
				break;
			}
			else bResult = FALSE;
		}
		this->PostMessageToUpdateHistory(nIndex, this, L"(Er)Write ECU SN Fail!");
		retrycount--;
	} while (retrycount > 0);

	CString* pstrResult = new CString;
	pstrResult->Format(L"%s %s", bResult ? "TRUE" : "FALSE", tempSerialNumber);// getSN);
	this->PostMessageToUpdateHistory(nIndex, this, *pstrResult);
	this->m_bItemResult[nIndex][WSN] = bResult;
	DataToPass* pData = new DataToPass;
	pData->strValue = (tempSerialNumber == L"0") ? this->m_strSerialNumber[nIndex] : L"N/A";
	// Assuming strLed is a CString
	pData->bValue = bResult;
	pData->strResult = this->m_strSerialNumber[nIndex]; // criteriar. 
	pData->testItemIndex = WSN;
	pData->errorCode = ECU_SN_WRITE_ERROR;
	// Assuming the bool value you want to pass
	if (PostMessage(WM_UPDATE_UI, nIndex, reinterpret_cast<LPARAM>(pData)) != 1)
	{
		delete pData; // Remember to delete the dynamically allocated object when done
		pData = nullptr;
	}

}

// Minh added 
void RadarATPTestDlg::CheckWriteIndicatorSNRst(int nIndex, RadarATPTestDlg* pMain)
{
	//pMain->m_tpWorkerThreadPool.Run(ThreadCheckWSN, (LPVOID)pMain, nIndex, Low);
	auto function = std::bind(&RadarATPTestDlg::ThreadCheckIndicatorWSN, pMain, std::placeholders::_1);
	std::future<void> ff = m_pool.commit(function, nIndex);
}
void RadarATPTestDlg::ThreadCheckIndicatorWSN(int nIndex)
{
	int retrycount = TEST_TIMES;
	BOOL bResult = FALSE;
	CString tempSerialNumber;
	CString sOut;
	do
	{
		sOut.Format(_T("Send %s #SRN%s to ECU"), INDICATOR_SN_WRITE_CMD, this->m_strSerialNumber[nIndex]);
		this->PostMessageToUpdateHistory(nIndex, this, sOut);//Send to History
		sOut.Format(_T("%s %s"), INDICATOR_SN_WRITE_CMD, this->m_strSerialNumber[nIndex]);
		bResult = this->m_AtQuery[nIndex].CommandToECU(tempSerialNumber, sOut, INDICATOR_SN_WRITE_RESPONSE);
		if (bResult)
		{
			if (tempSerialNumber == this->m_strSerialNumber[nIndex]) {
				this->PostMessageToUpdateHistory(nIndex, this, L"(Ps)Write Indicator SN Pass!");
				break;
			}
			else bResult = FALSE;
		}

		this->PostMessageToUpdateHistory(nIndex, this, L"(Er)Write Indicator SN Fail!");
		retrycount--;
	} while (retrycount > 0);
	CString* pstrResult = new CString;
	pstrResult->Format(L"%d %s", bResult ? 1 : 0, tempSerialNumber);// getSN);
	this->PostMessageToUpdateHistory(nIndex, this, *pstrResult);
	DataToPass* pData = new DataToPass;
	pData->strValue = tempSerialNumber; // Assuming strLed is a CString
	pData->bValue = bResult;
	pData->strResult = this->m_strSerialNumber[nIndex];
	pData->testItemIndex = INDICATORWSN;
	pData->errorCode = INDICATOR_WSN_ERROR;
	// Assuming the bool value you want to pass

	if (PostMessage(WM_UPDATE_UI, nIndex, reinterpret_cast<LPARAM>(pData)) != 1)
	{
		delete pData; // Remember to delete the dynamically allocated object when done
		pData = nullptr;
	}

}

void RadarATPTestDlg::CheckReadIndicatorSNRst(int nIndex, RadarATPTestDlg* pMain)
{
	//pMain->m_tpWorkerThreadPool.Run(ThreadCheckWSN, (LPVOID)pMain, nIndex, Low);
	auto function = std::bind(&RadarATPTestDlg::ThreadCheckIndicatorRSN, pMain, std::placeholders::_1);
	std::future<void> ff = m_pool.commit(function, nIndex);
}
void RadarATPTestDlg::ThreadCheckIndicatorRSN(int nIndex)
{

	int retrycount = TEST_TIMES;
	BOOL bResult = FALSE;
	CString tempSerialNumber;
	CString sOut;
	do
	{
		sOut.Format(_T("Send %s to ECU"), INDICATOR_SN_READ_CMD);
		this->PostMessageToUpdateHistory(nIndex, this, sOut);//Send to History
		tempSerialNumber = this->m_strSerialNumber[nIndex];
		//bResult = this->m_AtQuery[nIndex].WriteIndicatorDeviceID(tempSerialNumber);
		//bResult = this->m_AtQuery[nIndex].WriteIndicatorDeviceID(tempSerialNumber);
		bResult = this->m_AtQuery[nIndex].CommandToECU(tempSerialNumber, INDICATOR_SN_READ_CMD, INDICATOR_SN_READ_RESPONSE);
		if (bResult)
		{
			if (tempSerialNumber == this->m_strSerialNumber[nIndex]) {
				this->PostMessageToUpdateHistory(nIndex, this, L"(Ps)Read Indicator SN Pass!");
				break;
			}
			else bResult = FALSE;
		}
		this->PostMessageToUpdateHistory(nIndex, this, L"(Er)Read Indicator SN Fail!");
		retrycount--;
	} while (retrycount > 0);

	DataToPass* pData = new DataToPass;
	pData->strValue = tempSerialNumber; // Assuming strLed is a CString
	pData->bValue = bResult;      // Assuming the bool value you want to pass
	pData->strResult = this->m_strSerialNumber[nIndex]; // Assuming strLed is a CString
	pData->testItemIndex = INDICATORRSN;
	pData->errorCode = INDICATOR_RSN_ERROR;// Assuming the bool value you want to pass
	if (PostMessage(WM_UPDATE_UI, nIndex, reinterpret_cast<LPARAM>(pData)) != 1)
	{
		delete pData; // Remember to delete the dynamically allocated object when done
		pData = nullptr;
	}

}
// end Minh added. 


void RadarATPTestDlg::CheckReadECUSNRst(int nIndex, RadarATPTestDlg* pMain)
{
	//pMain->m_tpWorkerThreadPool.Run(ThreadCheckRSN, (LPVOID)pMain, nIndex, Low);
	auto function = std::bind(&RadarATPTestDlg::ThreadCheckRSN, pMain, std::placeholders::_1);
	std::future<void> ff = m_pool.commit(function, nIndex);
}
void RadarATPTestDlg::ThreadCheckRSN(int nIndex)
{

	int retrycount = TEST_TIMES;
	CString strECUSN, sOut;
	BOOL bResult = FALSE;
	do
	{
		bResult = FALSE;
		sOut.Format(_T("Send %s to ECU"), ECU_SN_READ_CMD);
		this->PostMessageToUpdateHistory(nIndex, this, sOut);//Send to History
		bResult = this->m_AtQuery[nIndex].ReadDeviceID(ECU_SN_READ_CMD, strECUSN);
		if (bResult)
		{
			bResult = FALSE;
			this->PostMessageToUpdateHistory(nIndex, this, L"(Ps)Get ECU SN Pass!");
			if (this->m_strSerialNumber[nIndex].CompareNoCase(strECUSN) == 0)
			{
				bResult = TRUE;
				this->PostMessageToUpdateHistory(nIndex, this, L"(Ps)Check ECU SN Pass!");
				break;
			}
			else
			{
				bResult = FALSE;
				this->PostMessageToUpdateHistory(nIndex, this, L"(Er)Check ECU SN Fail,Retry!");
			}
		}
		else
		{
			this->PostMessageToUpdateHistory(nIndex, this, L"(Er)Get ECU SN Fail,Retry!");
		}
		retrycount--;
	} while (retrycount > 0);
	CString* pstrResult = new CString;
	pstrResult->Format(L"%d%s", bResult ? 1 : 0, strECUSN);// getSN);
	this->PostMessageToUpdateHistory(nIndex, this, *pstrResult);

	DataToPass* pData = new DataToPass;
	pData->strValue = strECUSN; // Assuming strLed is a CString
	pData->bValue = bResult;
	pData->strResult = this->m_strSerialNumber[nIndex];
	pData->testItemIndex = RSN;
	pData->errorCode = ECU_R322_LOOP_TEST_ERROR;
	// Assuming the bool value you want to pass
	if (PostMessage(WM_UPDATE_UI, nIndex, reinterpret_cast<LPARAM>(pData)) != 1)
	{
		delete pData; // Remember to delete the dynamically allocated object when done
		pData = nullptr;
	}
}

void RadarATPTestDlg::CheckWriteRADARSNRst(int nIndex, RadarATPTestDlg* pMain)
{
	//pMain->m_tpWorkerThreadPool.Run(ThreadCheckWID, (LPVOID)pMain, nIndex, Low);
	auto function = std::bind(&RadarATPTestDlg::ThreadCheckWID, pMain, std::placeholders::_1);
	std::future<void> ff = m_pool.commit(function, nIndex);
}

void RadarATPTestDlg::ThreadCheckWID(int nIndex)
{

	//int retrycount = TEST_TIMES;
	//BOOL bResult = FALSE;
	//CString strSN(this->m_strSerialNumber[nIndex]);
	//CString getSN, sOut;
	//CString* psWID = new CString();

	//do
	//{
	//	sOut.Format(_T("Send %s%s to ECU"), RADAR_SN_WRITE_CMD, strSN);
	//	this->PostMessageToUpdateHistory(nIndex, this, sOut);//Send to History
	//	this->m_bItemResult[nIndex][WID] = this->m_AtQuery[nIndex].ResponseMode(RADAR_SN_WRITE_CMD, RADAR_SN_WRITE_RESPONSE, this->m_stTestItem[nIndex].strRADARSNWrite, strSN, *psWID);
	//	retrycount--;
	//	if (!this->m_bItemResult[nIndex][WID])
	//	{
	//		sOut.Format(_T("Receive %s from ECU, WSN retry"), *psWID);
	//		this->PostMessageToUpdateHistory(nIndex, this, sOut);
	//	}
	//} while (!this->m_bItemResult[nIndex][WID] && retrycount > 0);

	//CString* pstrResult = new CString;
	//pstrResult->Format(L"Rcv %s From ECU", *psWID);// getSN);
	//this->PostMessageToUpdateHistory(nIndex, this, *pstrResult);
	////if (pMain->PostMessage(WM_UPDATE_UI, WM_WID_RST + nIndex, LPARAM(pstrResult)) != 1)
	//if (this->PostMessage(WM_UPDATE_UI, WM_WID_RST + nIndex, LPARAM(psWID)) != 1)
	//{
	//	delete pstrResult;
	//	pstrResult = NULL;
	//}



	int retrycount;
	retrycount = TEST_TIMES;
	BOOL bResult = FALSE;
	CString  sOut, strReturnValue;
	do
	{
		sOut.Format(_T("Send %s %s to ECU"), RADAR_SN_WRITE_CMD, this->m_strSerialNumber[nIndex]);
		this->PostMessageToUpdateHistory(nIndex, this, sOut);//Send to History
		sOut.Format(_T("%s %s"), RADAR_SN_WRITE_CMD, this->m_strSerialNumber[nIndex]);
		bResult = this->m_AtQuery[nIndex].CommandToECU(strReturnValue, sOut, RADAR_SN_WRITE_RESPONSE);
		if (bResult)
		{
			if (strReturnValue == this->m_strSerialNumber[nIndex]) {
				bResult = TRUE;
				break;
			}
			else {
				bResult = FALSE;
			}
		}
		this->PostMessageToUpdateHistory(nIndex, this, L"SerialNumber received is not correct.");
		retrycount--;
	} while (retrycount > 0);
	CString* pstrResult = new CString;
	//pstrResult->Format(L"%1d%s", bResult, ecuMode);// getSN);
	this->PostMessageToUpdateHistory(nIndex, this, *pstrResult);
	this->m_bItemResult[nIndex][WID] = bResult;
	DataToPass* pData = new DataToPass;
	pData->strValue = strReturnValue; // Assuming strLed is a CString
	pData->bValue = bResult;
	pData->strResult = this->m_strSerialNumber[nIndex];
	pData->testItemIndex = WID;
	pData->errorCode = RADAR_SN_WRITE_ERROR;
	// Assuming the bool value you want to pass
	if (PostMessage(WM_UPDATE_UI, nIndex, reinterpret_cast<LPARAM>(pData)) != 1)
	{
		delete pData; // Remember to delete the dynamically allocated object when done
		pData = nullptr;
	}

}

void RadarATPTestDlg::CheckReadRADARSNRst(int nIndex, RadarATPTestDlg* pMain)
{
	//pMain->m_tpWorkerThreadPool.Run(ThreadCheckRID, (LPVOID)pMain, nIndex, Low);
	auto function = std::bind(&RadarATPTestDlg::ThreadCheckRID, pMain, std::placeholders::_1);
	std::future<void> ff = m_pool.commit(function, nIndex);
}

void RadarATPTestDlg::ThreadCheckRID(int nIndex)
{

	/*int nCnt = 3;
	CString strSN;
	CString strError;
	BOOL bResult = FALSE;
	do
	{
		bResult = this->m_AtQuery[nIndex].GetRADARSN(RADAR_SN_READ_CMD, strSN);
		if (bResult)
		{
			strError.Format(L"(Ps)Read SN :%s", strSN);
			this->PostMessageToUpdateHistory(nIndex, this, strError);
			if ((strSN.CompareNoCase(this->m_strSerialNumber[nIndex]) == 0))
			{
				this->PostMessageToUpdateHistory(nIndex, this, L"(Ps)Check SN Pass!");
				break;
			}
		}
		nCnt--;
		this->PostMessageToUpdateHistory(nIndex, this, L"(Er)Read SN fail , Retry!");
	} while (nCnt > 0);
	CString* pstrRADARSN = new CString(strSN);
	if (this->PostMessage(WM_UPDATE_UI, WM_RID_RST + nIndex, LPARAM(pstrRADARSN)) != 1)
	{
		delete pstrRADARSN;
		pstrRADARSN = NULL;
	}*/


	int retrycount;
	retrycount = TEST_TIMES;
	BOOL bResult = FALSE;
	CString  sOut, strReturnValue;
	do
	{
		sOut.Format(_T("Send %s to ECU"), RADAR_SN_READ_CMD);
		this->PostMessageToUpdateHistory(nIndex, this, sOut);//Send to History
		bResult = this->m_AtQuery[nIndex].CommandToECU(strReturnValue, RADAR_SN_READ_CMD, RADAR_SN_READ_RESPONSE);
		if (bResult)
		{
			if (strReturnValue == this->m_strSerialNumber[nIndex]) {
				bResult = TRUE;
				break;
			}
			else {
				bResult = FALSE;
			}
		}
		this->PostMessageToUpdateHistory(nIndex, this, L"SerialNumber received is not correct.");
		retrycount--;
	} while (retrycount > 0);
	//CString* pstrResult = new CString;
	////pstrResult->Format(L"%1d%s", bResult, ecuMode);// getSN);
	//this->PostMessageToUpdateHistory(nIndex, this, *pstrResult);
	//this->m_bItemResult[nIndex][RID] = bResult;
	DataToPass* pData = new DataToPass;
	pData->strValue = strReturnValue; // Assuming strLed is a CString
	pData->bValue = bResult;
	pData->strResult = this->m_strSerialNumber[nIndex];
	pData->testItemIndex = RID;
	pData->errorCode = RADAR_SN_CHECK_ERROR;
	// Assuming the bool value you want to pass
	if (PostMessage(WM_UPDATE_UI, nIndex, reinterpret_cast<LPARAM>(pData)) != 1)
	{
		delete pData; // Remember to delete the dynamically allocated object when done
		pData = nullptr;
	}

}

void RadarATPTestDlg::CheckINDICATORActiveCurrentRst(int nIndex, RadarATPTestDlg* pMain)
{
	//auto function = std::bind(&RadarATPTestDlg::ThreadCheckIndicatorActiveCurrentRst, pMain, std::placeholders::_1);
	//std::future<void> ff = m_pool.commit(function, nIndex);
	pMain->m_tpWorkerThreadPool.Run(ThreadCheckIndicatorActiveCurrentRst, (LPVOID)pMain, nIndex, Low);
}
DWORD WINAPI ThreadCheckIndicatorActiveCurrentRst(LPVOID lParam)
//void RadarATPTestDlg::ThreadCheckIndicatorActiveCurrentRst(int nIndex)
{
	UserPoolData* poolData = (UserPoolData*)lParam;
	RadarATPTestDlg* pMain = (RadarATPTestDlg*)poolData->pData;
	int nIndex = poolData->nIndex;
	bool bResult;
	float average;
	for (int i = 0; i < 3; i++) {
		bResult = pMain->ReadActiveCurrent(nIndex, average);
		if(bResult&&average > 0) break;
	}
	pMain->m_PLC[nIndex].ArduinoCmd(REQ_FINISH_VOLTAGE, REQ_FINISH_VOLTAGE_OK);
	if (bResult) {
		if (average > pMain->m_stTestItem[nIndex].dAcive_current_min && average <= pMain->m_stTestItem[nIndex].dAcive_current_max) {
			bResult = true;
		}
		else bResult = false;
	}
	CString str_showOutput;
	str_showOutput.Format(L"%.2lf <= VALUE <= %.2lf", pMain->m_stTestItem[nIndex].dAcive_current_min, pMain->m_stTestItem[nIndex].dAcive_current_max);
	pMain->PostMessageToUpdateHistory(nIndex, pMain, str_showOutput);
	CString strCurrentAverage;
	strCurrentAverage.Format(L"%f", average);
	DataToPass* pData = new DataToPass;
	pData->bValue = bResult;      // Assuming the bool value you want to pass
	pData->strResult = str_showOutput; // the request firmware version.
	pData->strValue = strCurrentAverage;
	pData->testItemIndex = INDICATORACTIVECURRENT;
	pData->errorCode = ACTIVE_CURRENT_RST;
	if (pMain->PostMessage(WM_UPDATE_UI, nIndex, LPARAM(pData)) != 1)
	{
		delete pData;
		pData = nullptr;
	}
	return 0;
}



void RadarATPTestDlg::CheckActiveCurrentRst(int nIndex, RadarATPTestDlg* pMain)
{
	pMain->m_tpWorkerThreadPool.Run(ThreadCheckActiveCurrentRst, (LPVOID)pMain, nIndex, Low);
	/*auto function = std::bind(&RadarATPTestDlg::ThreadCheckActiveCurrentRst, pMain, std::placeholders::_1);
	std::future<void> ff = m_pool.commit(function, nIndex);*/
}
DWORD WINAPI ThreadCheckActiveCurrentRst(LPVOID lParam)
{
	UserPoolData* poolData = (UserPoolData*)lParam;
	RadarATPTestDlg* pMain = (RadarATPTestDlg*)poolData->pData;
	int nIndex = poolData->nIndex;
	bool bResult;
	float average;
	for (int i = 0; i < 3; i++) {
		bResult = pMain->ReadActiveCurrent(nIndex, average);
		if (bResult && average > 0) break;
	}
	pMain->m_PLC[nIndex].ArduinoCmd(REQ_FINISH_VOLTAGE, REQ_FINISH_VOLTAGE_OK);

	//bResult = pMain->ReadActiveCurrent(nIndex, average);
	if (bResult) {
		if (average > pMain->m_stTestItem[nIndex].dAcive_current_min && average <= pMain->m_stTestItem[nIndex].dAcive_current_max) {
			bResult = true;

		}
		else bResult = false;
	}
	CString str_showOutput;
	str_showOutput.Format(L"%.2lf <= VALUE <= %.2lf", pMain->m_stTestItem[nIndex].dAcive_current_min, pMain->m_stTestItem[nIndex].dAcive_current_max);
	pMain->PostMessageToUpdateHistory(nIndex, pMain, str_showOutput);
	CString strCurrentAverage;
	strCurrentAverage.Format(L"%f", average);
	DataToPass* pData = new DataToPass;
	pData->bValue = bResult;      // Assuming the bool value you want to pass
	pData->strResult = str_showOutput; // the request firmware version.
	pData->strValue = strCurrentAverage;
	pData->testItemIndex = ACTIVECURRENT;
	pData->errorCode = ACTIVE_CURRENT_RST;
	if (pMain->PostMessage(WM_UPDATE_UI, nIndex, LPARAM(pData)) != 1)
	{
		delete pData;
		pData = nullptr;
	}
	return 0;
}

void RadarATPTestDlg::CheckECUActiveCurrentRst(int nIndex, RadarATPTestDlg* pMain)
{
	pMain->m_tpWorkerThreadPool.Run(ThreadCheckECUActiveCurrentRst, (LPVOID)pMain, nIndex, Low);
}

BOOL RadarATPTestDlg::ReadActiveCurrent(int nIndex, float& fAverage)
{
	std::vector<float> myVector;
	CString str_CurrentVal;
	bool bResult;
	int retryCount = 3;
	CString sOut;
	for (int i = 0; i < 3; i++) {
		//bResult = m_PLC[nIndex].SendCmdDataToPLC(REQ_READ_VOLTAGE);
		bResult = m_PLC[nIndex].ArduinoCmd(REQ_READ_VOLTAGE, REQ_READ_VOLTAGE_OK, str_CurrentVal);
		if (bResult) {
			Sleep(5000);
			break;
		}
		else {
			sOut.Format(L"Can not command to ESP32 to read Active current,retry");
			PostMessageToUpdateHistory(nIndex, this, sOut);
		
		}
	}
	//Sleep(4000);
	do {
		bResult = m_PLC[nIndex].ReadDataFromPLC(str_CurrentVal);
		if (str_CurrentVal.Find(L"Rebooting") != -1) {
			sOut.Format(L"ESP32 is rebooting...");
			PostMessageToUpdateHistory(nIndex, this, sOut);
			Sleep(1000);
		}
		retryCount--;
	} while (retryCount>0);

	if (bResult) {
		int start = 0;
		CString token = str_CurrentVal.Tokenize(_T("\r\n"), start);
		while (!token.IsEmpty()) {
			// Check if the token is a valid float
			float value;
			int conversionResult = _stscanf_s(token, _T("%f"), &value);
			if (conversionResult == 1) {
				myVector.push_back(value);
			}
			else if (conversionResult == 0) {
				// Handle the case where the token is not a valid float
				TRACE(_T("Invalid numeric format: %s\n"), token.GetString());
			}
			// Update the start position for the next call to Tokenize
			//start = -1;
			// Get the next token
			token = str_CurrentVal.Tokenize(_T("\r\n"), start);
		}
	}
	if (myVector.size() > 10) {
		// Calculate the number of elements to keep from the middle
		size_t elementsToKeep = 10;
		size_t startIndex = (myVector.size() - elementsToKeep) / 2;

		// Sort the vector
		std::sort(myVector.begin(), myVector.end());

		// Keep only the middle 10 elements
		myVector.erase(myVector.begin(), myVector.begin() + startIndex);
		myVector.erase(myVector.begin() + elementsToKeep, myVector.end());
	}
	float sum = 0.0;
	for (float value : myVector) {
		sum += value;
	}
	fAverage = myVector.size() > 0 ? sum / static_cast<float>(myVector.size()) : 0;
	myVector.clear();
	myVector.shrink_to_fit();
	return true;
}

DWORD WINAPI ThreadCheckECUActiveCurrentRst(LPVOID lParam) {
	UserPoolData* poolData = (UserPoolData*)lParam;
	RadarATPTestDlg* pMain = (RadarATPTestDlg*)poolData->pData;
	int nIndex = poolData->nIndex;
	bool bResult;
	float average;
	for (int i = 0; i < 10; i++) {
		bResult = pMain->ReadActiveCurrent(nIndex, average);
		if (average > pMain->m_stTestItem[nIndex].dAcive_current_min && average <= pMain->m_stTestItem[nIndex].dAcive_current_max) {
			bResult = true;
			break;
		}
		else {
			CString str_showOutput;
			str_showOutput.Format(L"Read Active Current %0.2f Fail, Retry", average);
			pMain->PostMessageToUpdateHistory(nIndex, pMain, str_showOutput);
		}
	}
	pMain->m_PLC[nIndex].ArduinoCmd(REQ_FINISH_VOLTAGE, REQ_FINISH_VOLTAGE_OK);
	if (bResult) {
		if (average > pMain->m_stTestItem[nIndex].dAcive_current_min && average <= pMain->m_stTestItem[nIndex].dAcive_current_max) {
			bResult = true;
		}
		else bResult = false;
	}
	CString str_showOutput;
	str_showOutput.Format(L"%.2lf <= VALUE <= %.2lf", pMain->m_stTestItem[nIndex].dAcive_current_min, pMain->m_stTestItem[nIndex].dAcive_current_max);
	pMain->PostMessageToUpdateHistory(nIndex, pMain, str_showOutput);
	CString strCurrentAverage;
	strCurrentAverage.Format(L"%f", average);
	DataToPass* pData = new DataToPass;
	pData->bValue = bResult;      // Assuming the bool value you want to pass
	pData->strResult = str_showOutput; // the request firmware version.
	pData->strValue = strCurrentAverage;
	pData->testItemIndex = ECUACTIVECURRENT;
	pData->errorCode = ACTIVE_CURRENT_RST;
	if (pMain->PostMessage(WM_UPDATE_UI, nIndex, LPARAM(pData)) != 1)
	{
		delete pData;
		pData = nullptr;
	}
	return 0;
}




/*void RadarATPTestDlg::CheckMLEDRst(int nIndex, RadarATPTestDlg* pMain)
{
	m_OnPassButtonClicked = &RadarATPTestDlg::OnBnClickedLEDPass;
	m_OnFailButtonClicked = &RadarATPTestDlg::OnBnClickedLEDFail;
	EnablePassAndFailButtons();
	pMain->m_tpWorkerThreadPool.Run(ThreadCheck_MLED, (LPVOID)pMain, nIndex, Low);
}

DWORD WINAPI ThreadCheck_MLED(LPVOID lParam)
{
	UserPoolData* poolData = (UserPoolData*)lParam;
	RadarATPTestDlg* pMain = (RadarATPTestDlg*)poolData->pData;
	int nIndex = poolData->nIndex;

	pMain->PostMessageToUpdateOpTip(pMain, L"Please click \"Pass\" or \"Fail\" for LED checking");
	do
	{
		Sleep(5);
		MSG msg;
		if (::PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			::TranslateMessage(&msg);
			::DispatchMessage(&msg);
		}
		if (pMain->GetTimeOutFlag()) {
//			pMain->PostMessage(WM_COMMAND, MAKEWPARAM(IDC_BUTTON_FAIL + nIndex, BN_CLICKED), (LPARAM)pMain->m_butFail.m_hWnd);
		}

	} while (pMain->m_bfClick[V_LED] == I_INI);
	pMain->PostMessageToUpdateOpTip(pMain, L"");

	if (pMain->m_bfClick[V_LED] == I_FAIL) {
		BOOL bResult = FALSE;
		//pMain->m_AtQuery.GetStopVirbationLEDShock(FACTORY_CMD_MIX_STOP, bResult);
		//CString strAtCommandResult;
		//strAtCommandResult.Format(L"AT+MIX=0 MCU response[%d]", bResult);
		//pMain->PostMessageToUpdateHistory(nIndex, pMain, strAtCommandResult);
	}
	pMain->PostMessage(WM_UPDATE_UI, WM_LED_RST + nIndex, 0);
	return 0;
}

void RadarATPTestDlg::OnBnClickedLEDPass()
{
	m_bItemResult[0][MLED] = TRUE;
	m_bfClick[V_LED] = I_PASS;
	DisablePassAndFailButtons();
}

void RadarATPTestDlg::OnBnClickedLEDFail()
{
	m_bItemResult[0][MLED] = FALSE;
	m_bfClick[V_LED] = I_FAIL;
	DisablePassAndFailButtons();

}*/

/*void RadarATPTestDlg::CheckMSPEAKERTest(int nIndex, RadarATPTestDlg* pMain)
{
	m_OnPassButtonClicked = &RadarATPTestDlg::OnBnClickedSPEAKERPass;
	m_OnFailButtonClicked = &RadarATPTestDlg::OnBnClickedSPEAKERFail;
	EnablePassAndFailButtons();
	pMain->m_tpWorkerThreadPool.Run(ThreadCheck_MSPEAKER, (LPVOID)pMain, nIndex, Low);
}

DWORD WINAPI ThreadCheck_MSPEAKER(LPVOID lParam)
{
	UserPoolData* poolData = (UserPoolData*)lParam;
	RadarATPTestDlg* pMain = (RadarATPTestDlg*)poolData->pData;
	int nIndex = poolData->nIndex;

	pMain->PostMessageToUpdateOpTip(pMain, L"Please click \"Pass\" or \"Fail\" for SPEAKER checking");
	do
	{
		Sleep(5);
		MSG msg;
		if (::PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			::TranslateMessage(&msg);
			::DispatchMessage(&msg);
		}
		//if (pMain->GetTimeOutFlag()) {
			//pMain->PostMessage(WM_COMMAND, MAKEWPARAM(IDC_BUTTON_FAIL + nIndex, BN_CLICKED), (LPARAM)pMain->m_butFail.m_hWnd);
		//}

	} while (pMain->m_bfClick[V_SPEAKER] == I_INI);
	pMain->PostMessageToUpdateOpTip(pMain, L"");

	if (pMain->m_bfClick[V_SPEAKER] == I_FAIL) {
		BOOL bResult = FALSE;
		//pMain->m_AtQuery.GetStopVirbationLEDShock(FACTORY_CMD_MIX_STOP, bResult);
		//CString strAtCommandResult;
		//strAtCommandResult.Format(L"AT+MIX=0 MCU response[%d]", bResult);
		//pMain->PostMessageToUpdateHistory(nIndex, pMain, strAtCommandResult);
	}
	pMain->PostMessage(WM_UPDATE_UI, WM_SPEAKER_RST + nIndex, 0);
	return 0;
}

void RadarATPTestDlg::OnBnClickedSPEAKERPass()
{
	m_bItemResult[0][MSPEAKER] = TRUE;
	m_bfClick[V_SPEAKER] = I_PASS;
	DisablePassAndFailButtons();
}

void RadarATPTestDlg::OnBnClickedSPEAKERFail()
{
	m_bItemResult[0][MSPEAKER] = FALSE;
	m_bfClick[V_SPEAKER] = I_FAIL;
	DisablePassAndFailButtons();

}
*/
/*void RadarATPTestDlg::CheckGPIOARst(int nIndex, RadarATPTestDlg* pMain)
{
	pMain->m_tpWorkerThreadPool.Run(ThreadCheckGPIOA, (LPVOID)pMain, nIndex, Low);
}

DWORD WINAPI ThreadCheckGPIOA(LPVOID lParam)
{//AT+ASE=0;AT+ASE=1;
	UserPoolData* poolData = (UserPoolData*)lParam;
	RadarATPTestDlg* pMain = (RadarATPTestDlg*)poolData->pData;
	int nIndex = poolData->nIndex;
	BOOL bResult = FALSE;
	int iResult = 0;
	CString sss;
	for (int nRetryCount = 0; nRetryCount < TEST_TIMES; nRetryCount++)
	{//3.3V
		pMain->m_AtQuery[nIndex].SetGPIOARst(FACTORY_CMD_GET_GPIO_A_HI, bResult);
		if (bResult == TRUE)
			break;
		sss.Format(L"SetGPIOA_HI retry %d", nRetryCount);
		pMain->PostMessageToUpdateHistory(nIndex, pMain, sss);
	}
	if (bResult == TRUE) {
		bResult = FALSE;
		if (pMain->m_PLC[nIndex].ReqGpioStatus(FACTORY_PLC_CMD_GPIOA_HI, FACTORY_PLC_CMD_GPIOA_HI_OK) == FALSE)
		{
			CString strErrorMessage;
			strErrorMessage.Format(L"PLC Gpio A HI command fail, please check relay");
			pMain->PostMessageToUpdateHistory(nIndex, pMain, strErrorMessage);
		}
		for (int nRetryCount = 0; nRetryCount < TEST_TIMES; nRetryCount++)
		{
			pMain->m_AtQuery[nIndex].GetGPIOARst(FACTORY_CMD_GET_GPIO_A, iResult);
			sss.Format(L"GetGPIOA_HI %d", iResult);
			pMain->PostMessageToUpdateHistory(nIndex, pMain, sss);
			if (iResult < pMain->m_stTestItem[nIndex].gpioA_HI_MAX && iResult > pMain->m_stTestItem[nIndex].gpioA_HI_MIN) {
				bResult = TRUE;
				break;
			}
			sss.Format(L"GetGPIOA_HI retry %d", nRetryCount);
			pMain->PostMessageToUpdateHistory(nIndex, pMain, sss);
		}
	}
	if (bResult == TRUE) {
		bResult = FALSE;
		for (int nRetryCount = 0; nRetryCount < TEST_TIMES; nRetryCount++)
		{//24V
			pMain->m_AtQuery[nIndex].SetGPIOARst(FACTORY_CMD_GET_GPIO_A_LO, bResult);
			if (bResult == TRUE)
				break;
			sss.Format(L"SetGPIOA_LO retry %d", nRetryCount);
			pMain->PostMessageToUpdateHistory(nIndex, pMain, sss);
		}
		if (bResult == TRUE) {
			bResult = FALSE;
			if (pMain->m_PLC[nIndex].ReqGpioStatus(FACTORY_PLC_CMD_GPIOA_LO, FACTORY_PLC_CMD_GPIOA_LO_OK) == FALSE)
			{
				CString strErrorMessage;
				strErrorMessage.Format(L"PLC Gpio A LO command fail, please check relay");
				pMain->PostMessageToUpdateHistory(nIndex, pMain, strErrorMessage);
			}
			for (int nRetryCount = 0; nRetryCount < TEST_TIMES; nRetryCount++)
			{
				pMain->m_AtQuery[nIndex].GetGPIOARst(FACTORY_CMD_GET_GPIO_A, iResult);
				sss.Format(L"GetGPIOA_LO %d", iResult);
				pMain->PostMessageToUpdateHistory(nIndex, pMain, sss);
				if (iResult < pMain->m_stTestItem[nIndex].gpioA_LO_MAX && iResult > pMain->m_stTestItem[nIndex].gpioA_LO_MIN) {
					bResult = TRUE;
					break;
				}
				sss.Format(L"GetGPIOA_LO retry %d", nRetryCount);
				pMain->PostMessageToUpdateHistory(nIndex, pMain, sss);
			}
		}
	}
	pMain->PostMessage(WM_UPDATE_UI, WM_GPIOA_RST + nIndex, LPARAM(bResult));
	return 0;
}
*/




BOOL RadarATPTestDlg::CheckTotalResult(int nIndex)
{
	BOOL bTotalResult = TRUE;

	for (const auto& it : m_bItemResult[nIndex]) {
		bTotalResult &= it;
	}
	return bTotalResult;
}





void RadarATPTestDlg::GotoNextTestItem(int nIndex, int nTime/*=1000*/, BOOL bAddCnt/*=TRUE*/, BOOL bStop /*=FALSE*/)
{
	KillTimer(TIMER_COUNT);
	m_iTimeOut = DEFAULT_TIME;
	SetTimer(TIMER_COUNT, nTime, NULL);

	if (bStop)
	{
		m_bFinalResult[nIndex] = CheckTotalResult(nIndex);
		m_bTestEnd[nIndex] = TRUE;
		TestEnd(nIndex);
		return;
	}
	else
	{
		if (bAddCnt)
		{
			SetStatusIndex(nIndex, GetStatusIndex(nIndex) + 1);
		}
		if (static_cast<size_t>(GetStatusIndex(nIndex)) < m_stTestItem[nIndex].vTester.size())
		{
			this->PostMessageToUpdateCurrentTestItem(nIndex, this, m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].strItem);
			this->PostMessageToUpdateTestProgress(this, GetStatusIndex(nIndex), m_stTestItem[nIndex].vTester.size());
			(this->*CheckRadar[m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].nIndex])(nIndex, this);
		}
		else
		{
			this->PostMessageToUpdateTestProgress(this, GetStatusIndex(nIndex), m_stTestItem[nIndex].vTester.size());
			m_bFinalResult[nIndex] = CheckTotalResult(nIndex);
			m_bTestEnd[nIndex] = TRUE;
			TestEnd(nIndex);
		}
	}
}



void RadarATPTestDlg::ContinueTestFlow(int nIndex, BOOL bKeepGoing, int nTimerInterval)
{
	BOOL bStop = !bKeepGoing;
	BOOL bAddCount = bKeepGoing;

	//bStop = FALSE;
	//bAddCount = FALSE; 
	if (bStop)
	{
		SetStatusIndex(nIndex, m_stTestItem[nIndex].vTester.size());
	}
	GotoNextTestItem(nIndex, nTimerInterval, bAddCount, bStop);
}

void RadarATPTestDlg::StopTimeCounter()
{
	KillTimer(TIMER_COUNT);
	m_iTimeOut = 0;
}

void RadarATPTestDlg::StartCycleTimeCounter()
{
	StopCycleTimeCounter();
	m_iTimeCycle = 0;
	SetTimer(TIMER_CYCLE, 1000, NULL);
}

void RadarATPTestDlg::StopCycleTimeCounter()
{
	KillTimer(TIMER_CYCLE);
}

void RadarATPTestDlg::OnTimer(UINT_PTR nIDEvent)
{
	CString strTmp;
	switch (nIDEvent)
	{
	case TIMER_COUNT:
	{
		m_iTimeOut--;

		if (m_iTimeOut == 0)
		{
			KillTimer(TIMER_COUNT);
			SetTimeOutFlag(TRUE);
		}
		break;
	}
	case TIMER_CYCLE:
		m_iTimeCycle++;
		strTmp.Format(L"%d", m_iTimeCycle);
		m_stTimerCount.SetText(strTmp).SetFontSize(14).SetTextColor(LIGHTGREEN).SetFontBold(true);
		m_bGoToEnd = TRUE;
		for (int i = 0; i < 4; i++)
		{
			if (!m_strSerialNumber[i].IsEmpty()) {
				critical_section.Lock();
				m_bGoToEnd = m_bGoToEnd && m_bTestEnd[i];
				critical_section.Unlock();

			}
		}
		if (m_bGoToEnd)
		{
			critical_section.Lock();
			Upload2MesFinalResult();
			critical_section.Unlock();
			//PortReset();
		}
		break;
	case INDICATOR_TIMER1:
	case INDICATOR_TIMER2:
	case INDICATOR_TIMER3:
	case INDICATOR_TIMER4: {
		int n_index = nIDEvent - INDICATOR_TIMER1;
		led_indicator[n_index] = false;
		runningIndicatorTimer[n_index] = false;
		break;
	}
	}
	CDialog::OnTimer(nIDEvent);
}

void RadarATPTestDlg::Start(int nIndex)
{
	(this->*CheckRadar[m_stTestItem[nIndex].vTester[0].nIndex])(nIndex, this);
}

LRESULT RadarATPTestDlg::UpdateUI(WPARAM wParam, LPARAM lParam)
{
	switch (wParam)
	{
	case WM_ATP_MODE_RST:
	case WM_ATP_MODE_RST_1:
	case WM_ATP_MODE_RST_2:
	case WM_ATP_MODE_RST_3:
	{
		ATPModeTest((wParam - WM_ATP_MODE_RST), (BOOL)lParam);
	}
	break;
	case WM_FLASH_RADAR_RST:
	case WM_FLASH_RADAR_RST_1:
	case WM_FLASH_RADAR_RST_2:
	case WM_FLASH_RADAR_RST_3:
	{
		FlashRADARTest((wParam - WM_FLASH_RADAR_RST), (BOOL)lParam);
	}
	break;

	case WM_ACTIVE_CURRENT_RST:
	case WM_ACTIVE_CURRENT_RST_1:
	case WM_ACTIVE_CURRENT_RST_2:
	case WM_ACTIVE_CURRENT_RST_3:
	{
		CString* pstr = (CString*)lParam;
		ActiveCurrentTest((wParam - WM_ACTIVE_CURRENT_RST), *pstr);
		delete pstr;
		pstr = nullptr;
	}
	break;

	case WM_ECU_ACTIVE_CURRENT_RST:
	case WM_ECU_ACTIVE_CURRENT_RST_1:
	case WM_ECU_ACTIVE_CURRENT_RST_2:
	case WM_ECU_ACTIVE_CURRENT_RST_3:
	{
		CString* pstr = (CString*)lParam;
		ECUActiveCurrentTest((wParam - WM_ECU_ACTIVE_CURRENT_RST), *pstr);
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
		CString* pstr = (CString*)lParam;
		UpdateHistory((wParam - WM_REQ_FINISH_CURRENT_ERROR), *pstr);
		delete pstr;
		pstr = nullptr;
	}
	break;

	case WM_REQ_CLEAR_CURRENT_ERROR:
	{
		CString* pstr = (CString*)lParam;
		UpdateHistory(0, *pstr);
		delete pstr;
		pstr = nullptr;
	}
	break;


	case WM_MIX_TEST_RST:
	case WM_MIX_TEST_RST_1:
	case WM_MIX_TEST_RST_2:
	case WM_MIX_TEST_RST_3:
	{
		CString* pstr = (CString*)lParam;
		MIXTest((wParam - WM_MIX_TEST_RST), *pstr);
		delete pstr;
		pstr = nullptr;
	}
	break;

	case WM_ATP_EXIT_RST:
	case WM_ATP_EXIT_RST_1:
	case WM_ATP_EXIT_RST_2:
	case WM_ATP_EXIT_RST_3:
	{
		ATPExitTest((wParam - WM_ATP_EXIT_RST), (BOOL)lParam);
	}
	break;

	case WM_ST_DATACOLLECT_RST:
	case WM_ST_DATACOLLECT_RST_1:
	case WM_ST_DATACOLLECT_RST_2:
	case WM_ST_DATACOLLECT_RST_3:
	{//Signal collect Mode
		CString* pstr = (CString*)lParam;
		DataCollect((wParam - WM_ST_DATACOLLECT_RST), *pstr);
		delete pstr;
		pstr = nullptr;
	}
	break;

	case WM_ST_BANK0_RST:
	case WM_ST_BANK0_RST_1:
	case WM_ST_BANK0_RST_2:
	case WM_ST_BANK0_RST_3:
	{//Signal Test Mode
		Bank_0((wParam - WM_ST_BANK0_RST));
	}
	break;

	case WM_ST_BANK1_RST:
	case WM_ST_BANK1_RST_1:
	case WM_ST_BANK1_RST_2:
	case WM_ST_BANK1_RST_3:
	{//Signal Test Mode
		Bank_1((wParam - WM_ST_BANK1_RST));
	}
	break;

	case WM_ST_POS_0_0_RST:
	case WM_ST_POS_0_0_RST_1:
	case WM_ST_POS_0_0_RST_2:
	case WM_ST_POS_0_0_RST_3:
	{//Signal Test Mode
		STPOS_0_0Test((wParam - WM_ST_POS_0_0_RST), (BOOL)lParam);
	}
	break;

	case WM_ST_POS_0_1_RST:
	case WM_ST_POS_0_1_RST_1:
	case WM_ST_POS_0_1_RST_2:
	case WM_ST_POS_0_1_RST_3:
	{//Signal Test Mode
		STPOS_0_1Test((wParam - WM_ST_POS_0_1_RST), (BOOL)lParam);
	}
	break;

	case WM_ST_POS_0_2_RST:
	case WM_ST_POS_0_2_RST_1:
	case WM_ST_POS_0_2_RST_2:
	case WM_ST_POS_0_2_RST_3:
	{//Signal Test Mode
		STPOS_0_2Test((wParam - WM_ST_POS_0_2_RST), (BOOL)lParam);
	}
	break;

	case WM_ST_POS_0_3_RST:
	case WM_ST_POS_0_3_RST_1:
	case WM_ST_POS_0_3_RST_2:
	case WM_ST_POS_0_3_RST_3:
	{//Signal Test Mode
		STPOS_0_3Test((wParam - WM_ST_POS_0_3_RST), (BOOL)lParam);
	}
	break;

	case WM_ST_POS_1_0_RST:
	case WM_ST_POS_1_0_RST_1:
	case WM_ST_POS_1_0_RST_2:
	case WM_ST_POS_1_0_RST_3:
	{//Signal Test Mode
		STPOS_1_0Test((wParam - WM_ST_POS_1_0_RST), (BOOL)lParam);
	}
	break;

	case WM_ST_POS_1_1_RST:
	case WM_ST_POS_1_1_RST_1:
	case WM_ST_POS_1_1_RST_2:
	case WM_ST_POS_1_1_RST_3:
	{//Signal Test Mode
		STPOS_1_1Test((wParam - WM_ST_POS_1_1_RST), (BOOL)lParam);
	}
	break;

	case WM_ST_POS_1_2_RST:
	case WM_ST_POS_1_2_RST_1:
	case WM_ST_POS_1_2_RST_2:
	case WM_ST_POS_1_2_RST_3:
	{//Signal Test Mode
		STPOS_1_2Test((wParam - WM_ST_POS_1_2_RST), (BOOL)lParam);
	}
	break;

	case WM_ST_POS_1_3_RST:
	case WM_ST_POS_1_3_RST_1:
	case WM_ST_POS_1_3_RST_2:
	case WM_ST_POS_1_3_RST_3:
	{//Signal Test Mode
		STPOS_1_3Test((wParam - WM_ST_POS_1_3_RST), (BOOL)lParam);
	}
	break;

	case WM_ST_ANG_0_0_RST:
	case WM_ST_ANG_0_0_RST_1:
	case WM_ST_ANG_0_0_RST_2:
	case WM_ST_ANG_0_0_RST_3:
	{//Signal Test Mode
		STANG_0_0Test((wParam - WM_ST_ANG_0_0_RST), (BOOL)lParam);
	}
	break;

	case WM_ST_ANG_0_1_RST:
	case WM_ST_ANG_0_1_RST_1:
	case WM_ST_ANG_0_1_RST_2:
	case WM_ST_ANG_0_1_RST_3:
	{//Signal Test Mode
		STANG_0_1Test((wParam - WM_ST_ANG_0_1_RST), (BOOL)lParam);
	}
	break;

	case WM_ST_ANG_0_2_RST:
	case WM_ST_ANG_0_2_RST_1:
	case WM_ST_ANG_0_2_RST_2:
	case WM_ST_ANG_0_2_RST_3:
	{//Signal Test Mode
		STANG_0_2Test((wParam - WM_ST_ANG_0_2_RST), (BOOL)lParam);
	}
	break;

	case WM_ST_ANG_0_3_RST:
	case WM_ST_ANG_0_3_RST_1:
	case WM_ST_ANG_0_3_RST_2:
	case WM_ST_ANG_0_3_RST_3:
	{//Signal Test Mode
		STANG_0_3Test((wParam - WM_ST_ANG_0_3_RST), (BOOL)lParam);
	}
	break;

	case WM_ST_ANG_1_0_RST:
	case WM_ST_ANG_1_0_RST_1:
	case WM_ST_ANG_1_0_RST_2:
	case WM_ST_ANG_1_0_RST_3:
	{//Signal Test Mode
		STANG_1_0Test((wParam - WM_ST_ANG_1_0_RST), (BOOL)lParam);
	}
	break;

	case WM_ST_ANG_1_2_RST:
	case WM_ST_ANG_1_2_RST_1:
	case WM_ST_ANG_1_2_RST_2:
	case WM_ST_ANG_1_2_RST_3:
	{//Signal Test Mode
		STANG_1_2Test((wParam - WM_ST_ANG_1_2_RST), (BOOL)lParam);
	}
	break;

	case WM_ST_ANG_1_3_RST:
	case WM_ST_ANG_1_3_RST_1:
	case WM_ST_ANG_1_3_RST_2:
	case WM_ST_ANG_1_3_RST_3:
	{//Signal Test Mode
		STANG_1_3Test((wParam - WM_ST_ANG_1_3_RST), (BOOL)lParam);
	}
	break;

	case WM_ST_CNO_0_0_RST:
	case WM_ST_CNO_0_0_RST_1:
	case WM_ST_CNO_0_0_RST_2:
	case WM_ST_CNO_0_0_RST_3:
	{//Signal Test Mode
		STCNO_0_0Test((wParam - WM_ST_CNO_0_0_RST), (BOOL)lParam);
	}
	break;

	case WM_ST_CNO_0_1_RST:
	case WM_ST_CNO_0_1_RST_1:
	case WM_ST_CNO_0_1_RST_2:
	case WM_ST_CNO_0_1_RST_3:
	{//Signal Test Mode
		STCNO_0_1Test((wParam - WM_ST_CNO_0_1_RST), (BOOL)lParam);
	}
	break;

	case WM_ST_CNO_0_2_RST:
	case WM_ST_CNO_0_2_RST_1:
	case WM_ST_CNO_0_2_RST_2:
	case WM_ST_CNO_0_2_RST_3:
	{//Signal Test Mode
		STCNO_0_2Test((wParam - WM_ST_CNO_0_2_RST), (BOOL)lParam);
	}
	break;

	case WM_ST_CNO_0_3_RST:
	case WM_ST_CNO_0_3_RST_1:
	case WM_ST_CNO_0_3_RST_2:
	case WM_ST_CNO_0_3_RST_3:
	{//Signal Test Mode
		STCNO_0_3Test((wParam - WM_ST_CNO_0_3_RST), (BOOL)lParam);
	}
	break;

	case WM_ST_CNO_1_0_RST:
	case WM_ST_CNO_1_0_RST_1:
	case WM_ST_CNO_1_0_RST_2:
	case WM_ST_CNO_1_0_RST_3:
	{//Signal Test Mode
		STCNO_1_0Test((wParam - WM_ST_CNO_1_0_RST), (BOOL)lParam);
	}
	break;

	case WM_ST_CNO_1_1_RST:
	case WM_ST_CNO_1_1_RST_1:
	case WM_ST_CNO_1_1_RST_2:
	case WM_ST_CNO_1_1_RST_3:
	{//Signal Test Mode
		STCNO_1_1Test((wParam - WM_ST_CNO_1_1_RST), (BOOL)lParam);
	}
	break;

	case WM_ST_CNO_1_2_RST:
	case WM_ST_CNO_1_2_RST_1:
	case WM_ST_CNO_1_2_RST_2:
	case WM_ST_CNO_1_2_RST_3:
	{//Signal Test Mode
		STCNO_1_2Test((wParam - WM_ST_CNO_1_2_RST), (BOOL)lParam);
	}
	break;

	case WM_ST_CNO_1_3_RST:
	case WM_ST_CNO_1_3_RST_1:
	case WM_ST_CNO_1_3_RST_2:
	case WM_ST_CNO_1_3_RST_3:
	{//Signal Test Mode
		STCNO_1_3Test((wParam - WM_ST_CNO_1_3_RST), (BOOL)lParam);
	}
	break;

	/*	case WM_ST_EXIT_RST:
		case WM_ST_EXIT_RST_1:
		case WM_ST_EXIT_RST_2:
		case WM_ST_EXIT_RST_3:
		{//Signal Test Mode Exit
			//STModeTest((wParam - WM_ST_MODE_RST), (BOOL)lParam);
			STModeExit((wParam - WM_ST_EXIT_RST), (BOOL)lParam);
		}
		break;*/

		/*case WM_WSN_RST:
		case WM_WSN_RST_1:
		case WM_WSN_RST_2:
		case WM_WSN_RST_3:
		{
			CString* pstr = (CString*)lParam;
			WSNTest((wParam - WM_WSN_RST), *pstr);
			delete pstr;
			pstr = nullptr;
		}
		break;*/

		/*case WM_RSN_RST:
		case WM_RSN_RST_1:
		case WM_RSN_RST_2:
		case WM_RSN_RST_3:
		{
			CString* pstr = (CString*)lParam;
			RSNTest((wParam - WM_RSN_RST), *pstr);
			delete pstr;
			pstr = nullptr;
		}
		break;*/

		/*case WM_WID_RST:
		case WM_WID_RST_1:
		case WM_WID_RST_2:
		case WM_WID_RST_3:
		{
			CString* pstr = (CString*)lParam;
			WIDTest((wParam - WM_WID_RST), *pstr);
			delete pstr;
			pstr = nullptr;
		}
		break;*/

		/*case WM_RID_RST:
		case WM_RID_RST_1:
		case WM_RID_RST_2:
		case WM_RID_RST_3:
		{
			CString* pstr = (CString*)lParam;
			RIDTest((wParam - WM_RID_RST), *pstr);
			delete pstr;
			pstr = nullptr;
		}
		break;*/

	case WM_GENERAL_ERROR_HADLE:
	{
		CString* pstr = (CString*)lParam;
		GeneralErrorHandle(*pstr);
		delete pstr;
		pstr = nullptr;
	}
	break;

	case WM_UPDATE_HISTORY:
	case WM_UPDATE_HISTORY_1:
	case WM_UPDATE_HISTORY_2:
	case WM_UPDATE_HISTORY_3:
	{
		CString* pstrMessage = (CString*)lParam;
		UpdateHistory((wParam - WM_UPDATE_HISTORY), *pstrMessage);
		delete pstrMessage;
		pstrMessage = nullptr;
	}
	break;

	case WM_UPDATE_CURRENT_TEST_ITEM:
	{
		CString* pstrCurrentTestItem = (CString*)lParam;
		UpdateCurrentTestItem(*pstrCurrentTestItem);
		delete pstrCurrentTestItem;
		pstrCurrentTestItem = nullptr;
	}
	break;

	case WM_UPDATE_TEST_ITEM_PROGRESS:
	{
		TestProgress* pTestProgress = (TestProgress*)lParam;
		UpdateTestProgress(*pTestProgress);
		delete pTestProgress;
		pTestProgress = nullptr;
	}
	break;

	case WM_UPDATE_OP_TIP:
	{
		CString* pstrOpTip = (CString*)lParam;
		UpdateOpTip(*pstrOpTip);
		delete pstrOpTip;
		pstrOpTip = nullptr;
	}
	break;

	default:
	{
		DataToPass* pstr = reinterpret_cast<DataToPass*>(lParam);
		ShowUIandContinueTest((wParam), *pstr);
		delete pstr;
		pstr = nullptr;
	}
	break;
	}
	return 1;
}

void RadarATPTestDlg::TestEnd(int nIndex)
{
	//if (DoSuspendTestDone(nIndex) == FALSE)
	if (m_PLC[nIndex].ArduinoCmd(REQ_ECU_OFF, REQ_ECU_OFF_OK) == FALSE)  // need to check here 
	{
		PostMessageToUpdateHistory(nIndex, this, L"(Er)Arduino OFF fail");
	}
	else
	{
		PostMessageToUpdateHistory(nIndex, this, L"(Ps)Arduino OFF command OK");
	}

	if (m_PLC[nIndex].ArduinoCmd(REQ_ESP_INIT_MODE, REQ_ESP_INIT_OK) == FALSE)  // need to check here 
	{
		PostMessageToUpdateHistory(nIndex, this, L"(Er)ESP INIT FAILED");
	}
	else
	{
		PostMessageToUpdateHistory(nIndex, this, L"(Ps)ESP INIT OK");
	}
	m_PLC[nIndex].Exit();
	PostMessageToUpdateCurrentTestItem(nIndex, this, L"Complete");
	m_bCriticalZone = FALSE;
	SetStatusIndex(nIndex, -1);//m_nStatusIndex = -1;
	if (m_bTest)
	{
		static int iTestResult[4] = { 0, 0, 0, 0 };
		CString sOut;
		//static int iCount = 1;
		//static BOOL bOut = FALSE;//Flag for out of testing

		//m_fileSNLog[nIndex].Close();
		if (m_bFinalResult[nIndex] && m_bSequential)
		{
			iTestResult[nIndex]++;
			sOut.Format(L"%d Test statistic = %d/(%d)", nIndex + 1, iTestResult[nIndex], m_iTestCounter + 1);
			PostMessageToUpdateHistory(nIndex, this, sOut);
		}
		if (!m_bFinalResult[nIndex] || m_iTestCounter >= TEST_STOP_TIME)
		{
			m_bOut = TRUE;
			if (m_iTestCounter > TEST_STOP_TIME)
			{
				m_iTestCounter = 0;
			}
		}
	}
}

void RadarATPTestDlg::PortReset()
{
	for (int i = 0; i < 4; i++)
	{
		if (m_stTestItem[i].nATComPort != 0 || m_stTestItem[i].nPLCComPort != 0)
		{
			m_AtQuery[i].Exit();
			m_PLC[i].Exit();
		}
		if (m_stTestItem[i].nMeterComPort_1 != 0)
		{
			m_GDM360_1_ActiveCurrent[i].Exit();
		}
		/*if (m_stTestItem[i].nEspComPort != 0)
		{
			m_ESP32[i].Exit();
		}*/
	}
	//Sleep(2000);
	for (int i = 0; i < 4; i++)
	{
		if (m_stTestItem[i].nATComPort != 0 || m_stTestItem[i].nPLCComPort != 0)
		{
			//m_AtQuery[i].Init();
			m_PLC[i].Init();
		}
		if (m_stTestItem[i].nMeterComPort_1 != 0)
		{
			m_GDM360_1_ActiveCurrent[i].Init();
		}
		if (m_stTestItem[i].nEspComPort != 0)
		{
			m_ESP32[i].Init();
		}
	}
}
void RadarATPTestDlg::Upload2MesFinalResult()
{
	StopCycleTimeCounter();
	class FunctionResetHelper
	{
	public:
		FunctionResetHelper(RadarATPTestDlg* pDlg) : pRadarAtpTestDlg(pDlg)
		{
		}

		~FunctionResetHelper() {
			CString sOut;

			if (pRadarAtpTestDlg != nullptr)
			{
				for (int i = 0; i < 4; i++)
				{
					pRadarAtpTestDlg->m_AtQuery[i].Exit();
					pRadarAtpTestDlg->m_PLC[i].Exit();

					pRadarAtpTestDlg->m_PLC_Init_Port[i] = 0;
					//if (pRadarAtpTestDlg->m_stTestItem[i].nEspComPort != 0) pRadarAtpTestDlg->m_ESP32[i].Exit();

					////PLC�n���W�q�~��}�l�B�@
					//if (pRadarAtpTestDlg->m_stTestItem[i].nPLCComPort != 0)
					//{
					//	if (pRadarAtpTestDlg->m_PLC[i].Init(pRadarAtpTestDlg->m_stTestItem[i].nPLCComPort) == FALSE)
					//	{
					//		CString strErrorMessage;
					//		strErrorMessage.Format(L"Arduino COM%d error", pRadarAtpTestDlg->m_stTestItem[i].nPLCComPort);
					//		pRadarAtpTestDlg->UpdateHistory(i, strErrorMessage);
					//	}
					//}
					pRadarAtpTestDlg->m_EDSN[i].SetWindowText(L"");
					pRadarAtpTestDlg->m_cbAtComPort[i].EnableWindow(TRUE);
					pRadarAtpTestDlg->m_cbMeterComPort[i].EnableWindow(TRUE);
					pRadarAtpTestDlg->m_cbArduinoComPort[i].EnableWindow(TRUE);
					pRadarAtpTestDlg->m_cbRadarComPort[i].EnableWindow(TRUE);
					pRadarAtpTestDlg->m_EDSN[i].EnableWindow(TRUE);
				}
				pRadarAtpTestDlg->m_butStart.EnableWindow(TRUE);
				pRadarAtpTestDlg->m_chkGS.EnableWindow(TRUE);
				pRadarAtpTestDlg->m_EDStation.EnableWindow(TRUE);
				pRadarAtpTestDlg->m_EDTester.EnableWindow(TRUE);
				//pRadarAtpTestDlg->m_menuMain.EnableMenuItem(ID_FILE_OPENCONFIGFILE, MF_ENABLED);
				pRadarAtpTestDlg->m_EDSN[0].SetFocus();

				if (pRadarAtpTestDlg->m_bTest)
				{
					pRadarAtpTestDlg->m_iTestCounter++;
					sOut.Format(L"%d", pRadarAtpTestDlg->m_iTestCounter + 1);
					if (!pRadarAtpTestDlg->m_bOut)
					{
						for (int i = 0; i < 4; i++)
						{
							if (pRadarAtpTestDlg->m_stTestItem[i].nATComPort != 0 || pRadarAtpTestDlg->m_stTestItem[i].nPLCComPort != 0 || pRadarAtpTestDlg->m_stTestItem[i].nEspComPort != 0)
							{
								pRadarAtpTestDlg->m_AtQuery[i].Exit();
								pRadarAtpTestDlg->m_PLC[i].Exit();
								pRadarAtpTestDlg->m_ESP32[i].Exit();
							}
						}
						pRadarAtpTestDlg->OnBnClickedButtonStart();
					}
					else
					{
						pRadarAtpTestDlg->m_bOut = FALSE;
					}
				}

			}
		}
	private:
		RadarATPTestDlg* pRadarAtpTestDlg{ nullptr };
	};

	FunctionResetHelper function_reset_helper(this);
	CString strMES;
	CTime currentTime = CTime::GetCurrentTime();
	CString strLogLine;
	strLogLine.Format(L"%04d%02d%02d_%02d%02d%02d", currentTime.GetYear(), currentTime.GetMonth(), currentTime.GetDay(), currentTime.GetHour(), currentTime.GetMinute(), currentTime.GetSecond());
	// If G.S. checked, just show MES data in edit control
	if (m_chkGS.GetCheck() == BST_CHECKED)
	{
		for (int i = 0; i < 4; i++) {
			if (!m_strSerialNumber[i].IsEmpty()) {
				PostMessageToUpdateHistory(i, this, strAllMES[i]);
				if (m_bFinalResult[i]) {
					if (!m_strSerialNumber[i].IsEmpty()) {
						m_stTimerRst[i].SetText(L"PASS").SetFontSize(14).SetTextColor(LIGHTGREEN).SetFontBold(true);
						//WriteLogFile(i, L"test result:[PASS]");
						logFile[i].Log(L"test result:[PASS]");
					}
				}
				else {
					if (!m_strSerialNumber[i].IsEmpty()) {
						m_stTimerRst[i].SetText(L"FAIL").SetFontSize(14).SetTextColor(RED).SetFontBold(true);
						//WriteLogFile(i, L"test result:[FAIL]");
						logFile[i].Log(L"test result:[FAIL]");
					}
				}
				RepeatTestEnd(m_bFinalResult[i]);
				if (m_GDM360_1_Init_Port[i] != 0)
				{
					m_GDM360_1_ActiveCurrent[i].Exit();
					m_GDM360_1_Init_Port[i] = 0;
				}
				//m_fileSNLog[i].Close();
				logFile[i].CloseLogFile();
			}
		}
		for (int i = 0; i < 4; i++) {
			m_strSerialNumber[i].Empty();
		}
		return;
	}
	for (int i = 0; i < 4; i++) {
		if (!m_strSerialNumber[i].IsEmpty() && !m_bRepeatTest[i]) {

			bool bIsMesSuccess = true;
			TCHAR* wszAA = NULL;
			CString strNG;
			critical_section.Lock();
			// Check MES command2
			size_t newsizew = (m_strSerialNumber[i].GetLength() + 1) * 2;
			wcscpy_s(m_pwchSerialNumber.get(), newsizew, m_strSerialNumber[i]);

			//newsizew = (strPBSN.GetLength() + 1) * 2;
			//wcscpy_s(m_pwchPowerBoardSerialNumber.get(), newsizew, strPBSN);
			if (m_chkGS.GetCheck() == BST_UNCHECKED)
			{
				if (m_Mes.CheckSNNO(m_pwchSerialNumber.get(), &wszAA) == ACK_NG)
				{
					m_stTimerRst[i].SetText(L"FAIL").SetFontSize(14).SetTextColor(RED).SetFontBold(true);
					strNG.Format(L"%s", wszAA);
					PostMessageToUpdateHistory(i, this, strNG);
					//bIsMesSuccess = false;
					m_strSerialNumber[i].Empty();
				}
			}
			if (IsFA_UITest() == TRUE)
			{
				strMES.Format(L"%s:%s:PASS;%s:%s:PASS", MANUL_EMPLOYEE_RST, strEMP, MANUL_DATE_RST, strLogLine);
				if (strAllMES[i].GetLength() > 0)
				{
					strAllMES[i] = strAllMES[i] + L";" + strMES;
				}
				else
				{
					strAllMES[i] = strMES;
				}
			}
			else if (IsFA_AUTOTest() == TRUE)
			{
				strMES.Format(L"%s:%s:PASS;%s:%s:PASS", AUTO_EMPLOYEE_RST, strEMP, AUTO_DATE_RST, strLogLine);
				if (strAllMES[i].GetLength() > 0)
				{
					strAllMES[i] = strAllMES[i] + L";" + strMES;
				}
				else
				{
					strAllMES[i] = strMES;
				}
			}
			// Prepare ASCII MES message
			const size_t knMesBufferSize = 1024;
			char szMesBuffer[knMesBufferSize];
			size_t nNumOfConvertedChar = 0;
			memset(szMesBuffer, '\0', sizeof(szMesBuffer));
			errno_t errnoErrorNumber = wcstombs_s(&nNumOfConvertedChar, szMesBuffer, sizeof(szMesBuffer), strAllMES[i], _TRUNCATE);
			if (errnoErrorNumber != 0) {
				CString strErrorMessage;
				strErrorMessage.Format(L"wcstombs_s() returns [%d]", errnoErrorNumber);
				PostMessageToUpdateHistory(i, this, strErrorMessage);
			}

			WCHAR* wszMesAckMessage = nullptr;
			// Send command-5
			if (m_Mes.SendResultData(szMesBuffer, &wszMesAckMessage) == ACK_NG) {
				CString strErrorMessage;
				strErrorMessage.Format(L"MES command-5 ack message:[%s]", wszMesAckMessage);
				PostMessageToUpdateHistory(i, this, strErrorMessage);
				bIsMesSuccess = false;
			}

			// Send command-3
			if (m_Mes.SendResult(m_bFinalResult[i], &wszMesAckMessage) == ACK_NG) {
				CString strErrorMessage;
				strErrorMessage.Format(L"MES command-3 ack message:[%s]", wszMesAckMessage);
				PostMessageToUpdateHistory(i,this, strErrorMessage);
				bIsMesSuccess = false;
			}
			critical_section.Unlock();

			if (m_bFinalResult[i] && bIsMesSuccess) {
				m_stTimerRst[i].SetText(L"PASS").SetFontSize(14).SetTextColor(LIGHTGREEN).SetFontBold(true);
			}
			else {
				m_stTimerRst[i].SetText(L"FAIL").SetFontSize(14).SetTextColor(RED).SetFontBold(true);
			}
			RepeatTestEnd(m_bFinalResult[i] && bIsMesSuccess);
			CString strFinalResult = (m_bFinalResult[i]) ? L"PASS" : L"FAIL";
			//CString strIsMesSuccess = (bIsMesSuccess) ? L"SUCCESS" : L"FAIL";
			CString strIsMesSuccess;
			if (bIsMesSuccess) {
				strIsMesSuccess = L"SUCCESS";
			}
			else {
				strIsMesSuccess = L"FAIL";
			}
			CString strLogMessage;
			strLogMessage.Format(L"test result:[%s] MES transfer:[%s]", strFinalResult, strIsMesSuccess);
			//WriteLogFile(i, strLogMessage);
			logFile[i].Log(strLogMessage);
			if (m_GDM360_1_Init_Port[i] != 0)
			{
				m_GDM360_1_ActiveCurrent[i].Exit();
				m_GDM360_1_Init_Port[i] = 0;
			}
			logFile[i].CloseLogFile();
			//m_fileSNLog[i].Close();
		}
		else if (!m_strSerialNumber[i].IsEmpty() && m_bRepeatTest[i])
		{
			m_stTimerRst[i].SetText(L"RETEST").SetFontSize(14).SetTextColor(BLUE).SetFontBold(true);
			CString strLogMessage;
			strLogMessage.Format(L"test result:[RETEST]");
			PostMessageToUpdateHistory(i, this, strLogMessage);
			//m_fileSNLog[i].Close();
			logFile[i].CloseLogFile();
		}
	}
	for (int i = 0; i < 4; i++) {
		m_strSerialNumber[i].Empty();
	}
}



BOOL RadarATPTestDlg::Upload2MesMiddleResult(int nDutIndex, int nIndex, CString strItem, CString strGotValue)
{
	CString strValue = strGotValue;
	CString strMES;

	if (m_bItemResult[nDutIndex][nIndex])
	{
		strMES.Format(L"%s:%s:PASS", strItem, strValue);
	}
	else
	{
		strMES.Format(L"%s:%s:FAIL", strItem, strValue);
	}
	if (strAllMES[nDutIndex].GetLength() > 0)
	{
		strAllMES[nDutIndex] = strAllMES[nDutIndex] + L";" + strMES;
	}
	else
	{
		strAllMES[nDutIndex] = strMES;
	}
	m_stTestItem[nDutIndex].vTester[GetStatusIndex(nDutIndex)].str = strMES;
	//WriteLogFile(nDutIndex, _T("----Test Result: ") + strMES);
	logFile[nDutIndex].Log(_T("----Test Result: ") + strMES);

	return TRUE;
}



BOOL RadarATPTestDlg::Upload2MesMiddleResult(int nDutIndex, int nIndex, CString strItem)
{
	CString strMES;

	if (m_bItemResult[nDutIndex][nIndex])
	{
		strMES.Format(L"%s::PASS", strItem);
	}
	else
	{
		strMES.Format(L"%s::FAIL", strItem);
	}
	if (strAllMES[nDutIndex].GetLength() > 0)
	{
		strAllMES[nDutIndex] = strAllMES[nDutIndex] + L";" + strMES;
	}
	else
	{
		strAllMES[nDutIndex] = strMES;
	}
	m_stTestItem[nDutIndex].vTester[GetStatusIndex(nDutIndex)].str = strMES;
	//WriteLogFile(nDutIndex, _T("---Test Result: ") + strMES);
	logFile[nDutIndex].Log(_T("---Test Result: ") + strMES);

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


BOOL RadarATPTestDlg::FlashRADARTest(int nIndex, BOOL bResult)
{
	StopTimeCounter();

	m_bItemResult[nIndex][FLASHRADAR] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;
	CString updateResulst;
	if (bResult)
	{
		ShowTestResult(nIndex, knIndex, L"OK", L"OK", bResult);
		updateResulst = L"OK";//PASS";
	}
	else
	{
		ShowTestResult(nIndex, knIndex, L"OK", L"NG", bResult);
		updateResulst = L"NG";// FAIL";
	}
	m_stTestItem[nIndex].vTester[knIndex].bResult = bResult;//�x�s���G
	if (Upload2MesMiddleResult(nIndex, FLASHRADAR, FLASH_RADAR_MES, updateResulst))
	{
		ContinueTestFlow(nIndex, bResult);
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


//BOOL RadarATPTestDlg::McuVerTest(int nIndex, const CString& strMcuVersion)
//{
//	CString strRetestPath;
//	CString strRetestCount;
//	StopTimeCounter();
//	const BOOL bResult = (m_stTestItem[nIndex].strMCUVer.CompareNoCase(strMcuVersion) == 0) ? TRUE : FALSE;
//	ShowTestResult(nIndex, GetStatusIndex(nIndex), m_stTestItem[nIndex].strMCUVer, strMcuVersion, bResult);
//	m_bItemResult[nIndex][MCUVER] = bResult;
//	if (m_chkGS.GetCheck() == BST_UNCHECKED)
//	{
//		if (_ttoi(m_strRetestCount[nIndex]) < 2 && !bResult)
//		{
//			strRetestPath.Format(L".//Retest//%s.txt", m_strSerialNumber[nIndex]);
//			strRetestCount.Format(L"Retest:%d", _ttoi(m_strRetestCount[nIndex]) + 1);
//			WriteFileData(strRetestPath, strRetestCount);
//			m_bRepeatTest[nIndex] = TRUE;
//		}
//	}
//	//�x�s���G
//	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = m_bItemResult[nIndex][MCUVER];
//
//	if (Upload2MesMiddleResult(nIndex, MCUVER, MCU_VER_RST, strMcuVersion))
//	{
//		ContinueTestFlow(nIndex, m_bItemResult[nIndex][MCUVER]);
//	}
//	return TRUE;
//}

BOOL RadarATPTestDlg::CPUVerTest(int nIndex, const CString& strCpuVersion)
{
	StopTimeCounter();

	BOOL bResult = TRUE;
	if (m_stTestItem[nIndex].strCPUVer.CompareNoCase(strCpuVersion) == 0)
	{
		bResult = TRUE;
	}
	else
	{
		bResult = FALSE;
	}
	m_bItemResult[nIndex][CPUVER] = bResult;
	ShowTestResult(nIndex, GetStatusIndex(nIndex), m_stTestItem[nIndex].strCPUVer, strCpuVersion, bResult);

	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;
	if (Upload2MesMiddleResult(nIndex, CPUVER, CPU_VER_RST, strCpuVersion))
	{
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}



BOOL RadarATPTestDlg::CANTest(int nIndex, BOOL bRst)
{
	CString strError;
	StopTimeCounter();
	ShowTestResult(nIndex, GetStatusIndex(nIndex), L"N/A", L"N/A", bRst);
	if (bRst)
	{
		strError = L"PASS";
	}
	else
	{
		strError = L"Fail";
	}
	//�x�s���G
	m_bItemResult[nIndex][CANTEST] = bRst;
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bRst;
	if (Upload2MesMiddleResult(nIndex, CANTEST, CAN_TEST_RST, strError))
	{
		ContinueTestFlow(nIndex, bRst);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::MIXTest(int nIndex, const CString sMIXTest)
{
	CString strRetestPath;
	CString strRetestCount;
	StopTimeCounter();

	//const BOOL bResult = (m_stTestItem[nIndex].strMIXTest.CompareNoCase(sMIXTest) == 0) ? TRUE : FALSE;
	//m_bItemResult[nIndex][MIXTEST] = bResult;
	//ShowTestResult(nIndex, GetStatusIndex(nIndex), m_stTestItem[nIndex].strMIXTest, sMIXTest, bResult);
	ShowTestResult(nIndex, GetStatusIndex(nIndex), MIX_TEST_RESPONSE + m_stTestItem[nIndex].strMIXTest, sMIXTest, m_bItemResult[nIndex][MIXTEST]);
	if (m_chkGS.GetCheck() == BST_UNCHECKED)
	{
		if (_ttoi(m_strRetestCount[nIndex]) < 2 && !m_bItemResult[nIndex][MIXTEST])
		{
			strRetestPath.Format(L".//Retest//%s.txt", m_strSerialNumber[nIndex]);
			strRetestCount.Format(L"Retest:%d", _ttoi(m_strRetestCount[nIndex]) + 1);
			WriteFileData(strRetestPath, strRetestCount);
			m_bRepeatTest[nIndex] = TRUE;
		}
	}
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = m_bItemResult[nIndex][MIXTEST];

	if (Upload2MesMiddleResult(nIndex, MIXTEST, MIX_TEST_MES, sMIXTest))
	{
		ContinueTestFlow(nIndex, m_bItemResult[nIndex][MIXTEST]);
	}
	return TRUE;
}
BOOL RadarATPTestDlg::ATPModeTest(int nIndex, BOOL bRst)
{
	CString strError;
	StopTimeCounter();
	ShowTestResult(nIndex, GetStatusIndex(nIndex), L"N/A", L"N/A", m_bItemResult[nIndex][ATPMODE]);

	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = m_bItemResult[nIndex][ATPMODE];
	strError = m_bItemResult[nIndex][ATPMODE] ? L"PASS" : L"Fail";
	if (Upload2MesMiddleResult(nIndex, ATPMODE, ATP_MODE_MES, strError))
	{
		ContinueTestFlow(nIndex, m_bItemResult[nIndex][ATPMODE]);
	}
	return TRUE;
}
BOOL RadarATPTestDlg::ATPExitTest(int nIndex, BOOL bResult)
{
	StopTimeCounter();

	m_bItemResult[nIndex][ATPMODE] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	//ShowTestResult(nIndex, knIndex, L"N/A", L"N/A", bResult);//Show the test result at the test panel
	ShowTestResult(nIndex, knIndex, ATP_MODE_RESPONSE, ATP_MODE_RESPONSE, bResult);//Show the test result at the test panel

	m_stTestItem[nIndex].vTester[knIndex].bResult = bResult;//�x�s���G
//	if (Upload2MesMiddleResult(nIndex, ATPMODE, ATP_MODE_RST, sPos))//Send Position to MES
//	{
	ContinueTestFlow(nIndex, bResult);
	//	}
	return TRUE;
}

BOOL RadarATPTestDlg::Bank_0(int nIndex)
{
	StopTimeCounter();

	const int knIndex = GetStatusIndex(nIndex);
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = m_bItemResult[nIndex][BANK0];//�x�s���G

	if (m_bItemResult[nIndex][BANK0])
	{
		ShowTestResult(nIndex, GetStatusIndex(nIndex), L"DC0 OK", L"DC0 OK", m_bItemResult[nIndex][BANK1]);
	}
	else
	{
		ShowTestResult(nIndex, GetStatusIndex(nIndex), L"DC0 OK", L"DC0 NG", m_bItemResult[nIndex][BANK1]);
	}
	if (Upload2MesMiddleResult(nIndex, BANK0, STM_MODE0_RST, m_stTestItem[nIndex].m_sDCTerm[0]))//Send DCTerm to MES
	{
		BOOL bResult = m_bItemResult[nIndex][BANK0];
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::DataCollect(int nIndex, const CString& sRRFMode)
{
	StopTimeCounter();

	const int knIndex = GetStatusIndex(nIndex);
	//ShowTestResult(nIndex, knIndex, L"N/A", L"N/A", bResult);//Show the test result at the test panel
	ShowTestResult(nIndex, GetStatusIndex(nIndex), SIGNAL_TEST_START_RESPONSE + m_stTestItem[nIndex].strRRFMode, sRRFMode, m_bItemResult[nIndex][DATACOLLECT]);
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = m_bItemResult[nIndex][DATACOLLECT];//�x�s���G

	//if (Upload2MesMiddleResult(nIndex, BANK0, STM_MODE0_RST, m_stTestItem[nIndex].m_sDCTerm[0]))//Send DCTerm to MES
	//{
	BOOL bResult = m_bItemResult[nIndex][DATACOLLECT];
	ContinueTestFlow(nIndex, bResult);
	//}
	return TRUE;
}

BOOL RadarATPTestDlg::Bank_1(int nIndex)
{
	StopTimeCounter();

	const int knIndex = GetStatusIndex(nIndex);
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = m_bItemResult[nIndex][BANK1];//�x�s���G
	if (m_bItemResult[nIndex][BANK1])
	{
		ShowTestResult(nIndex, GetStatusIndex(nIndex), L"DC1 OK", L"DC1 OK", m_bItemResult[nIndex][BANK1]);
	}
	else
	{
		ShowTestResult(nIndex, GetStatusIndex(nIndex), L"DC1 OK", L"DC1 NG", m_bItemResult[nIndex][BANK1]);
	}

	if (Upload2MesMiddleResult(nIndex, BANK1, STM_MODE1_RST, m_stTestItem[nIndex].m_sDCTerm[1]))//Send DCTerm to MES
	{
		BOOL bResult = m_bItemResult[nIndex][BANK1];
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::STPOS_0_0Test(int nIndex, BOOL bResult)
{
	CString sOut, sOut1;

	StopTimeCounter();

	m_bItemResult[nIndex][STPOS_0_0] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	//sOut.Format(L"%f\n+-%f", m_fCriteria_Pos[0][0], m_fDelta_Pos[0][0]);
	sOut.Format(L"%.2f+-%.2f\n%.2f~%.2f", m_stTestItem[nIndex].m_fCriteria_Pos[0][0], m_stTestItem[nIndex].m_fDelta_Pos[0][0], m_stTestItem[nIndex].m_fCriteria_Pos[0][0] - m_stTestItem[nIndex].m_fDelta_Pos[0][0], m_stTestItem[nIndex].m_fCriteria_Pos[0][0] + m_stTestItem[nIndex].m_fDelta_Pos[0][0]);
	sOut1.Format(L"%.2f", m_stTestItem[nIndex].m_fObject_Pos[0][0]);
	ShowTestResult(nIndex, knIndex, sOut, sOut1, bResult);
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;
	if (!bResult)
	{
		if (m_iVisit[nIndex] <= NO_OF_RETRY)
		{
			PostMessageToUpdateHistory(nIndex, this, L"RADAR Retest");
			SetStatusIndex(nIndex, m_iRADAR_item_ID[nIndex]);
			m_iVisit[nIndex]++;
			ContinueTestFlow(nIndex, TRUE);
			return FALSE;
		}
	}
	if (Upload2MesMiddleResult(nIndex, STPOS_0_0, ST_POS_0_0_RST, sOut1))//Send Result to MES
	{
		//if (m_bKeep_Going)
		//{
		bResult = TRUE;
		//}
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::STPOS_0_1Test(int nIndex, BOOL bResult)
{
	CString sOut, sOut1;
	int iBank_no = 0, iObject_no = 1;

	StopTimeCounter();

	m_bItemResult[nIndex][STPOS_0_1] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	//sOut.Format(L"%f\n+-%f", m_fCriteria_Pos[0][0], m_fDelta_Pos[0][0]);
	sOut.Format(L"%.2f+-%.2f\n%.2f~%.2f", m_stTestItem[nIndex].m_fCriteria_Pos[iBank_no][iObject_no], m_stTestItem[nIndex].m_fDelta_Pos[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_Pos[iBank_no][iObject_no] - m_stTestItem[nIndex].m_fDelta_Pos[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_Pos[iBank_no][iObject_no] + m_stTestItem[nIndex].m_fDelta_Pos[iBank_no][iObject_no]);
	sOut1.Format(L"%.2f", m_stTestItem[nIndex].m_fObject_Pos[iBank_no][iObject_no]);
	ShowTestResult(nIndex, knIndex, sOut, sOut1, bResult);
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;
	if (!bResult)
	{
		if (m_iVisit[nIndex] <= NO_OF_RETRY)
		{
			PostMessageToUpdateHistory(nIndex, this, L"RADAR Retest");
			SetStatusIndex(nIndex, m_iRADAR_item_ID[nIndex]);
			m_iVisit[nIndex]++;
			ContinueTestFlow(nIndex, TRUE);
			return FALSE;
		}
	}
	if (Upload2MesMiddleResult(nIndex, STPOS_0_1, ST_POS_0_1_RST, sOut1))//Send Result to MES
	{
		//if (m_bKeep_Going)
		//{
		bResult = TRUE;
		//}
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::STPOS_0_2Test(int nIndex, BOOL bResult)
{
	CString sOut, sOut1;
	int iBank_no = 0, iObject_no = 2;

	StopTimeCounter();

	m_bItemResult[nIndex][STPOS_0_2] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	//sOut.Format(L"%f\n+-%f", m_fCriteria_Pos[0][0], m_fDelta_Pos[0][0]);
	sOut.Format(L"%.2f+-%.2f\n%.2f~%.2f", m_stTestItem[nIndex].m_fCriteria_Pos[iBank_no][iObject_no], m_stTestItem[nIndex].m_fDelta_Pos[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_Pos[iBank_no][iObject_no] - m_stTestItem[nIndex].m_fDelta_Pos[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_Pos[iBank_no][iObject_no] + m_stTestItem[nIndex].m_fDelta_Pos[iBank_no][iObject_no]);
	sOut1.Format(L"%.2f", m_stTestItem[nIndex].m_fObject_Pos[iBank_no][iObject_no]);
	ShowTestResult(nIndex, knIndex, sOut, sOut1, bResult);
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;
	if (!bResult)
	{
		if (m_iVisit[nIndex] <= NO_OF_RETRY)
		{
			PostMessageToUpdateHistory(nIndex, this, L"RADAR Retest");
			SetStatusIndex(nIndex, m_iRADAR_item_ID[nIndex]);
			m_iVisit[nIndex]++;
			ContinueTestFlow(nIndex, TRUE);
			return FALSE;
		}
	}
	if (Upload2MesMiddleResult(nIndex, STPOS_0_2, ST_POS_0_2_RST, sOut1))
	{
		//if (m_bKeep_Going)
		//{
		bResult = TRUE;
		//}
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::STPOS_0_3Test(int nIndex, BOOL bResult)
{
	CString sOut, sOut1;
	int iBank_no = 0, iObject_no = 3;

	StopTimeCounter();

	m_bItemResult[nIndex][STPOS_0_3] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	//sOut.Format(L"%f\n+-%f", m_fCriteria_Pos[0][0], m_fDelta_Pos[0][0]);
	sOut.Format(L"%.2f+-%.2f\n%.2f~%.2f", m_stTestItem[nIndex].m_fCriteria_Pos[iBank_no][iObject_no], m_stTestItem[nIndex].m_fDelta_Pos[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_Pos[iBank_no][iObject_no] - m_stTestItem[nIndex].m_fDelta_Pos[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_Pos[iBank_no][iObject_no] + m_stTestItem[nIndex].m_fDelta_Pos[iBank_no][iObject_no]);
	sOut1.Format(L"%.2f", m_stTestItem[nIndex].m_fObject_Pos[iBank_no][iObject_no]);
	ShowTestResult(nIndex, knIndex, sOut, sOut1, bResult);
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;
	if (!bResult)
	{
		if (m_iVisit[nIndex] <= NO_OF_RETRY)
		{
			PostMessageToUpdateHistory(nIndex, this, L"RADAR Retest");
			SetStatusIndex(nIndex, m_iRADAR_item_ID[nIndex]);
			m_iVisit[nIndex]++;
			ContinueTestFlow(nIndex, TRUE);
			return FALSE;
		}
	}
	if (Upload2MesMiddleResult(nIndex, STPOS_0_3, ST_POS_0_3_RST, sOut1))
	{
		//if (m_bKeep_Going)
		//{
		bResult = TRUE;
		//}
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::STPOS_1_0Test(int nIndex, BOOL bResult)
{
	CString sOut, sOut1;

	StopTimeCounter();

	m_bItemResult[nIndex][STPOS_1_0] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	//sOut.Format(L"%f\n+-%f", m_fCriteria_Pos[1][0], m_fDelta_Pos[1][0]);
	sOut.Format(L"%.2f+-%.2f\n%.2f~%.2f", m_stTestItem[nIndex].m_fCriteria_Pos[1][0], m_stTestItem[nIndex].m_fDelta_Pos[1][0], m_stTestItem[nIndex].m_fCriteria_Pos[1][0] - m_stTestItem[nIndex].m_fDelta_Pos[1][0], m_stTestItem[nIndex].m_fCriteria_Pos[1][0] + m_stTestItem[nIndex].m_fDelta_Pos[1][0]);
	sOut1.Format(L"%.2f", m_stTestItem[nIndex].m_fObject_Pos[1][0]);
	ShowTestResult(nIndex, knIndex, sOut, sOut1, bResult);
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;
	if (!bResult)
	{
		if (m_iVisit[nIndex] <= NO_OF_RETRY)
		{
			PostMessageToUpdateHistory(nIndex, this, L"RADAR Retest");
			SetStatusIndex(nIndex, m_iRADAR_item_ID[nIndex]);
			m_iVisit[nIndex]++;
			ContinueTestFlow(nIndex, TRUE);
			return FALSE;
		}
	}
	if (Upload2MesMiddleResult(nIndex, STPOS_1_0, ST_POS_1_0_RST, sOut1))
	{
		//if (m_bKeep_Going)
		//{
		bResult = TRUE;
		//}
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::STPOS_1_1Test(int nIndex, BOOL bResult)
{
	CString sOut, sOut1;
	int iBank_no = 1, iObject_no = 1;

	StopTimeCounter();

	m_bItemResult[nIndex][STPOS_1_1] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	//sOut.Format(L"%f\n+-%f", m_fCriteria_Pos[iBank_no][iObject_no], m_fDelta_Pos[iBank_no][iObject_no]);
	sOut.Format(L"%.2f+-%.2f\n%.2f~%.2f", m_stTestItem[nIndex].m_fCriteria_Pos[iBank_no][iObject_no], m_stTestItem[nIndex].m_fDelta_Pos[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_Pos[iBank_no][iObject_no] - m_stTestItem[nIndex].m_fDelta_Pos[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_Pos[iBank_no][iObject_no] + m_stTestItem[nIndex].m_fDelta_Pos[iBank_no][iObject_no]);
	sOut1.Format(L"%.2f", m_stTestItem[nIndex].m_fObject_Pos[iBank_no][iObject_no]);
	ShowTestResult(nIndex, knIndex, sOut, sOut1, bResult);
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;
	if (!bResult)
	{
		if (m_iVisit[nIndex] <= NO_OF_RETRY)
		{
			PostMessageToUpdateHistory(nIndex, this, L"RADAR Retest");
			SetStatusIndex(nIndex, m_iRADAR_item_ID[nIndex]);
			m_iVisit[nIndex]++;
			ContinueTestFlow(nIndex, TRUE);
			return FALSE;
		}
	}
	if (Upload2MesMiddleResult(nIndex, STPOS_1_1, ST_POS_1_1_RST, sOut1))
	{
		//if (m_bKeep_Going)
		//{
		bResult = TRUE;
		//}
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}


BOOL RadarATPTestDlg::STPOS_1_2Test(int nIndex, BOOL bResult)
{
	CString sOut, sOut1;
	int iBank_no = 1, iObject_no = 2;

	StopTimeCounter();

	m_bItemResult[nIndex][STPOS_1_2] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	//sOut.Format(L"%f\n+-%f", m_fCriteria_Pos[iBank_no][iObject_no], m_fDelta_Pos[iBank_no][iObject_no]);
	sOut.Format(L"%.2f+-%.2f\n%.2f~%.2f", m_stTestItem[nIndex].m_fCriteria_Pos[iBank_no][iObject_no], m_stTestItem[nIndex].m_fDelta_Pos[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_Pos[iBank_no][iObject_no] - m_stTestItem[nIndex].m_fDelta_Pos[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_Pos[iBank_no][iObject_no] + m_stTestItem[nIndex].m_fDelta_Pos[iBank_no][iObject_no]);
	sOut1.Format(L"%.2f", m_stTestItem[nIndex].m_fObject_Pos[iBank_no][iObject_no]);
	ShowTestResult(nIndex, knIndex, sOut, sOut1, bResult);
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;
	if (!bResult)
	{
		if (m_iVisit[nIndex] <= NO_OF_RETRY)
		{
			PostMessageToUpdateHistory(nIndex, this, L"RADAR Retest");
			SetStatusIndex(nIndex, m_iRADAR_item_ID[nIndex]);
			m_iVisit[nIndex]++;
			ContinueTestFlow(nIndex, TRUE);
			return FALSE;
		}
	}
	if (Upload2MesMiddleResult(nIndex, STPOS_1_2, ST_POS_1_2_RST, sOut1))
	{
		//if (m_bKeep_Going)
		//{
		bResult = TRUE;
		//}
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::STPOS_1_3Test(int nIndex, BOOL bResult)
{
	CString sOut, sOut1;
	int iBank_no = 1, iObject_no = 3;
	StopTimeCounter();

	m_bItemResult[nIndex][STPOS_1_3] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	//sOut.Format(L"%f\n+-%f", m_fCriteria_Pos[iBank_no][iObject_no], m_fDelta_Pos[iBank_no][iObject_no]);
	sOut.Format(L"%.2f+-%.2f\n%.2f~%.2f", m_stTestItem[nIndex].m_fCriteria_Pos[iBank_no][iObject_no], m_stTestItem[nIndex].m_fDelta_Pos[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_Pos[iBank_no][iObject_no] - m_stTestItem[nIndex].m_fDelta_Pos[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_Pos[iBank_no][iObject_no] + m_stTestItem[nIndex].m_fDelta_Pos[iBank_no][iObject_no]);
	sOut1.Format(L"%.2f", m_stTestItem[nIndex].m_fObject_Pos[iBank_no][iObject_no]);
	ShowTestResult(nIndex, knIndex, sOut, sOut1, bResult);
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;
	if (!bResult)
	{
		if (m_iVisit[nIndex] <= NO_OF_RETRY)
		{
			PostMessageToUpdateHistory(nIndex, this, L"RADAR Retest");
			SetStatusIndex(nIndex, m_iRADAR_item_ID[nIndex]);
			m_iVisit[nIndex]++;
			ContinueTestFlow(nIndex, TRUE);
			return FALSE;
		}
	}
	if (Upload2MesMiddleResult(nIndex, STPOS_1_3, ST_POS_1_3_RST, sOut1))
	{
		//if (m_bKeep_Going)
		//{
		bResult = TRUE;
		//}
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::STANG_0_0Test(int nIndex, BOOL bResult)
{
	CString sOut, sOut1;

	StopTimeCounter();

	//m_bItemResult[nIndex][STANG_0_0] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	//sOut.Format(L"%f\n+-%f", m_fCriteria_Pos[0][0], m_fDelta_Pos[0][0]);
	sOut.Format(L"%.2f+-%.2f\n%.2f~%.2f", m_stTestItem[nIndex].m_fCriteria_Ang[0][0], m_stTestItem[nIndex].m_fDelta_Ang[0][0], m_stTestItem[nIndex].m_fCriteria_Ang[0][0] - m_stTestItem[nIndex].m_fDelta_Ang[0][0], m_stTestItem[nIndex].m_fCriteria_Ang[0][0] + m_stTestItem[nIndex].m_fDelta_Ang[0][0]);
	sOut1.Format(L"%.2f", m_stTestItem[nIndex].m_fObject_Ang[0][0]);
	ShowTestResult(nIndex, knIndex, sOut, sOut1, bResult);
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;
	/*	if (!bResult)
		{
			if (m_iVisit[nIndex] <= NO_OF_RETRY)
			{
				PostMessageToUpdateHistory(nIndex, this, L"RADAR Retest");
				SetStatusIndex(nIndex, m_iRADAR_item_ID[nIndex]);
				m_iVisit[nIndex]++;
				ContinueTestFlow(nIndex, TRUE);
				return FALSE;
			}
		}*/
	m_bItemResult[nIndex][STANG_0_0] = bResult;
	if (Upload2MesMiddleResult(nIndex, STANG_0_0, ST_ANG_0_0_RST, sOut1))
	{
		//if (m_bKeep_Going)
		//{
		bResult = TRUE;
		//}
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::STANG_0_1Test(int nIndex, BOOL bResult)
{
	CString sOut, sOut1;
	int iBank_no = 0, iObject_no = 1;

	StopTimeCounter();

	m_bItemResult[nIndex][STANG_0_1] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	//sOut.Format(L"%f\n+-%f", m_fCriteria_Pos[0][0], m_fDelta_Pos[0][0]);
	sOut.Format(L"%.2f+-%.2f\n%.2f~%.2f", m_stTestItem[nIndex].m_fCriteria_Ang[iBank_no][iObject_no], m_stTestItem[nIndex].m_fDelta_Ang[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_Ang[iBank_no][iObject_no] - m_stTestItem[nIndex].m_fDelta_Ang[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_Ang[iBank_no][iObject_no] + m_stTestItem[nIndex].m_fDelta_Ang[iBank_no][iObject_no]);
	sOut1.Format(L"%.2f", m_stTestItem[nIndex].m_fObject_Ang[iBank_no][iObject_no]);
	ShowTestResult(nIndex, knIndex, sOut, sOut1, bResult);
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;
	CString updateResulst;
	if (bResult)
		updateResulst = L"PASS";
	else
		updateResulst = L"FAIL";
	if (Upload2MesMiddleResult(nIndex, STANG_0_1, ST_ANG_0_1_RST, sOut1))
	{
		//if (m_bKeep_Going)
		//{
		bResult = TRUE;
		//}
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::STANG_0_2Test(int nIndex, BOOL bResult)
{
	CString sOut, sOut1;
	int iBank_no = 0, iObject_no = 2;

	StopTimeCounter();

	m_bItemResult[nIndex][STANG_0_2] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	//sOut.Format(L"%f\n+-%f", m_fCriteria_Pos[0][0], m_fDelta_Pos[0][0]);
	sOut.Format(L"%.2f+-%.2f\n%.2f~%.2f", m_stTestItem[nIndex].m_fCriteria_Ang[iBank_no][iObject_no], m_stTestItem[nIndex].m_fDelta_Ang[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_Ang[iBank_no][iObject_no] - m_stTestItem[nIndex].m_fDelta_Ang[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_Ang[iBank_no][iObject_no] + m_stTestItem[nIndex].m_fDelta_Ang[iBank_no][iObject_no]);
	sOut1.Format(L"%.2f", m_stTestItem[nIndex].m_fObject_Ang[iBank_no][iObject_no]);
	ShowTestResult(nIndex, knIndex, sOut, sOut1, bResult);
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;
	CString updateResulst;
	if (bResult)
		updateResulst = L"PASS";
	else
		updateResulst = L"FAIL";
	if (Upload2MesMiddleResult(nIndex, STANG_0_2, ST_ANG_0_2_RST, sOut1))
	{
		//if (m_bKeep_Going)
		//{
		bResult = TRUE;
		//}
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::STANG_0_3Test(int nIndex, BOOL bResult)
{
	CString sOut, sOut1;
	int iBank_no = 0, iObject_no = 3;

	StopTimeCounter();

	m_bItemResult[nIndex][STANG_0_3] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	//sOut.Format(L"%f\n+-%f", m_fCriteria_Pos[0][0], m_fDelta_Pos[0][0]);
	sOut.Format(L"%.2f+-%.2f\n%.2f~%.2f", m_stTestItem[nIndex].m_fCriteria_Ang[iBank_no][iObject_no], m_stTestItem[nIndex].m_fDelta_Ang[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_Ang[iBank_no][iObject_no] - m_stTestItem[nIndex].m_fDelta_Ang[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_Ang[iBank_no][iObject_no] + m_stTestItem[nIndex].m_fDelta_Ang[iBank_no][iObject_no]);
	sOut1.Format(L"%.2f", m_stTestItem[nIndex].m_fObject_Ang[iBank_no][iObject_no]);
	ShowTestResult(nIndex, knIndex, sOut, sOut1, bResult);
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;
	CString updateResulst;
	if (bResult)
		updateResulst = L"PASS";
	else
		updateResulst = L"FAIL";
	if (Upload2MesMiddleResult(nIndex, STANG_0_3, ST_ANG_0_3_RST, sOut1))
	{
		//if (m_bKeep_Going)
		//{
		bResult = TRUE;
		//}
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::STANG_1_0Test(int nIndex, BOOL bResult)
{
	CString sOut, sOut1;
	int iBank_no = 1, iObject_no = 0;

	StopTimeCounter();

	m_bItemResult[nIndex][STANG_1_0] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	//sOut.Format(L"%f\n+-%f", m_fCriteria_Pos[0][0], m_fDelta_Pos[0][0]);
	sOut.Format(L"%.2f+-%.2f\n%.2f~%.2f", m_stTestItem[nIndex].m_fCriteria_Ang[iBank_no][iObject_no], m_stTestItem[nIndex].m_fDelta_Ang[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_Ang[iBank_no][iObject_no] - m_stTestItem[nIndex].m_fDelta_Ang[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_Ang[iBank_no][iObject_no] + m_stTestItem[nIndex].m_fDelta_Ang[iBank_no][iObject_no]);
	sOut1.Format(L"%.2f", m_stTestItem[nIndex].m_fObject_Ang[iBank_no][iObject_no]);
	ShowTestResult(nIndex, knIndex, sOut, sOut1, bResult);
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;
	CString updateResulst;
	if (bResult)
		updateResulst = L"PASS";
	else
		updateResulst = L"FAIL";
	if (Upload2MesMiddleResult(nIndex, STANG_1_0, ST_ANG_1_0_RST, sOut1))
	{
		//if (m_bKeep_Going)
		//{
		bResult = TRUE;
		//}
		ContinueTestFlow(nIndex, bResult);
	}

	return TRUE;
}

BOOL RadarATPTestDlg::STANG_1_1Test(int nIndex, BOOL bResult)
{
	CString sOut, sOut1;
	int iBank_no = 1, iObject_no = 1;

	StopTimeCounter();

	m_bItemResult[nIndex][STANG_1_1] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	sOut.Format(L"%.2f+-%.2f\n%.2f~%.2f", m_stTestItem[nIndex].m_fCriteria_Ang[iBank_no][iObject_no], m_stTestItem[nIndex].m_fDelta_Ang[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_Ang[iBank_no][iObject_no] - m_stTestItem[nIndex].m_fDelta_Ang[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_Ang[iBank_no][iObject_no] + m_stTestItem[nIndex].m_fDelta_Ang[iBank_no][iObject_no]);
	sOut1.Format(L"%.2f", m_stTestItem[nIndex].m_fObject_Ang[iBank_no][iObject_no]);
	ShowTestResult(nIndex, knIndex, sOut, sOut1, bResult);
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;
	CString updateResulst;
	if (bResult)
		updateResulst = L"PASS";
	else
		updateResulst = L"FAIL";
	if (Upload2MesMiddleResult(nIndex, STANG_1_1, ST_ANG_1_1_RST, sOut1))
	{
		//if (m_bKeep_Going)
		//{
		bResult = TRUE;
		//}
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::STANG_1_2Test(int nIndex, BOOL bResult)
{
	CString sOut, sOut1;
	int iBank_no = 1, iObject_no = 2;

	StopTimeCounter();

	m_bItemResult[nIndex][STANG_1_2] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	sOut.Format(L"%.2f+-%.2f\n%.2f~%.2f", m_stTestItem[nIndex].m_fCriteria_Ang[iBank_no][iObject_no], m_stTestItem[nIndex].m_fDelta_Ang[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_Ang[iBank_no][iObject_no] - m_stTestItem[nIndex].m_fDelta_Ang[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_Ang[iBank_no][iObject_no] + m_stTestItem[nIndex].m_fDelta_Ang[iBank_no][iObject_no]);
	sOut1.Format(L"%.2f", m_stTestItem[nIndex].m_fObject_Ang[iBank_no][iObject_no]);
	ShowTestResult(nIndex, knIndex, sOut, sOut1, bResult);
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;
	CString updateResulst;
	if (bResult)
		updateResulst = L"PASS";
	else
		updateResulst = L"FAIL";
	if (Upload2MesMiddleResult(nIndex, STANG_1_2, ST_ANG_1_2_RST, sOut1))
	{
		//if (m_bKeep_Going)
		//{
		bResult = TRUE;
		//}
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::STANG_1_3Test(int nIndex, BOOL bResult)
{
	CString sOut, sOut1;
	int iBank_no = 1, iObject_no = 3;

	StopTimeCounter();
	m_bItemResult[nIndex][STANG_1_3] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	sOut.Format(L"%.2f+-%.2f\n%.2f~%.2f", m_stTestItem[nIndex].m_fCriteria_Ang[iBank_no][iObject_no], m_stTestItem[nIndex].m_fDelta_Ang[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_Ang[iBank_no][iObject_no] - m_stTestItem[nIndex].m_fDelta_Ang[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_Ang[iBank_no][iObject_no] + m_stTestItem[nIndex].m_fDelta_Ang[iBank_no][iObject_no]);
	sOut1.Format(L"%.2f", m_stTestItem[nIndex].m_fObject_Ang[iBank_no][iObject_no]);
	ShowTestResult(nIndex, knIndex, sOut, sOut1, bResult);
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;
	CString updateResulst;
	if (bResult)
		updateResulst = L"PASS";
	else
		updateResulst = L"FAIL";
	if (Upload2MesMiddleResult(nIndex, STANG_1_3, ST_ANG_1_3_RST, sOut1))
	{
		//if (m_bKeep_Going)
		//{
		bResult = TRUE;
		//}
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::STCNO_0_0Test(int nIndex, BOOL bResult)
{
	CString sOut, sOut1;
	int iBank_no = 0, iObject_no = 0;

	StopTimeCounter();

	m_bItemResult[nIndex][STCNO_0_0] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	//sOut.Format(L"%f\n+-%f", m_fCriteria_CNO[0][0], m_fDelta_CNO[0][0]);
	sOut.Format(L"%.2f+-%.2f\n%.2f~%.2f", m_stTestItem[nIndex].m_fCriteria_CNO[iBank_no][iObject_no], m_stTestItem[nIndex].m_fDelta_CNO[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_CNO[iBank_no][iObject_no] - m_stTestItem[nIndex].m_fDelta_CNO[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_CNO[iBank_no][iObject_no] + m_stTestItem[nIndex].m_fDelta_CNO[iBank_no][iObject_no]);
	sOut1.Format(L"%.2f", m_stTestItem[nIndex].m_fObject_CNO[iBank_no][iObject_no]);
	ShowTestResult(nIndex, knIndex, sOut, sOut1, bResult);
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;
	CString updateResulst;
	if (bResult)
		updateResulst = L"PASS";
	else
		updateResulst = L"FAIL";
	if (Upload2MesMiddleResult(nIndex, STCNO_0_0, ST_CNO_0_0_RST, sOut1))
	{
		//if (m_bKeep_Going)
		//{
		bResult = TRUE;
		//}
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::STCNO_0_1Test(int nIndex, BOOL bResult)
{
	CString sOut, sOut1;
	int iBank_no = 0, iObject_no = 1;

	StopTimeCounter();

	m_bItemResult[nIndex][STCNO_0_1] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	//sOut.Format(L"%f\n+-%f", m_fCriteria_CNO[0][0], m_fDelta_CNO[0][0]);
	sOut.Format(L"%.2f+-%.2f\n%.2f~%.2f", m_stTestItem[nIndex].m_fCriteria_CNO[iBank_no][iObject_no], m_stTestItem[nIndex].m_fDelta_CNO[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_CNO[iBank_no][iObject_no] - m_stTestItem[nIndex].m_fDelta_CNO[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_CNO[iBank_no][iObject_no] + m_stTestItem[nIndex].m_fDelta_CNO[iBank_no][iObject_no]);
	sOut1.Format(L"%.2f", m_stTestItem[nIndex].m_fObject_CNO[iBank_no][iObject_no]);
	ShowTestResult(nIndex, knIndex, sOut, sOut1, bResult);
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;
	CString updateResulst;
	if (bResult)
		updateResulst = L"PASS";
	else
		updateResulst = L"FAIL";
	if (Upload2MesMiddleResult(nIndex, STCNO_0_1, ST_CNO_0_1_RST, sOut1))
	{
		//if (m_bKeep_Going)
		//{
		bResult = TRUE;
		//}
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::STCNO_0_2Test(int nIndex, BOOL bResult)
{
	CString sOut, sOut1;
	int iBank_no = 0, iObject_no = 2;

	StopTimeCounter();

	m_bItemResult[nIndex][STCNO_0_2] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	sOut.Format(L"%.2f+-%.2f\n%.2f~%.2f", m_stTestItem[nIndex].m_fCriteria_CNO[iBank_no][iObject_no], m_stTestItem[nIndex].m_fDelta_CNO[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_CNO[iBank_no][iObject_no] - m_stTestItem[nIndex].m_fDelta_CNO[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_CNO[iBank_no][iObject_no] + m_stTestItem[nIndex].m_fDelta_CNO[iBank_no][iObject_no]);
	sOut1.Format(L"%.2f", m_stTestItem[nIndex].m_fObject_CNO[iBank_no][iObject_no]);
	ShowTestResult(nIndex, knIndex, sOut, sOut1, bResult);
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;
	CString updateResulst;
	if (bResult)
		updateResulst = L"PASS";
	else
		updateResulst = L"FAIL";
	if (Upload2MesMiddleResult(nIndex, STCNO_0_2, ST_CNO_0_2_RST, sOut1))
	{
		//if (m_bKeep_Going)
		//{
		bResult = TRUE;
		//}
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::STCNO_0_3Test(int nIndex, BOOL bResult)
{
	CString sOut, sOut1;
	int iBank_no = 0, iObject_no = 3;

	StopTimeCounter();

	m_bItemResult[nIndex][STCNO_0_3] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	sOut.Format(L"%.2f+-%.2f\n%.2f~%.2f", m_stTestItem[nIndex].m_fCriteria_CNO[iBank_no][iObject_no], m_stTestItem[nIndex].m_fDelta_CNO[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_CNO[iBank_no][iObject_no] - m_stTestItem[nIndex].m_fDelta_CNO[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_CNO[iBank_no][iObject_no] + m_stTestItem[nIndex].m_fDelta_CNO[iBank_no][iObject_no]);
	sOut1.Format(L"%.2f", m_stTestItem[nIndex].m_fObject_CNO[iBank_no][iObject_no]);
	ShowTestResult(nIndex, knIndex, sOut, sOut1, bResult);
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;
	CString updateResulst;
	if (bResult)
		updateResulst = L"PASS";
	else
		updateResulst = L"FAIL";
	if (Upload2MesMiddleResult(nIndex, STCNO_0_3, ST_CNO_0_3_RST, sOut1))
	{
		//if (m_bKeep_Going)
		//{
		bResult = TRUE;
		//}
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::STCNO_1_0Test(int nIndex, BOOL bResult)
{
	CString sOut, sOut1;
	int iBank_no = 1, iObject_no = 0;

	StopTimeCounter();

	m_bItemResult[nIndex][STCNO_1_0] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	//sOut.Format(L"%f\n+-%f", m_fCriteria_CNO[0][0], m_fDelta_CNO[0][0]);
	sOut.Format(L"%.2f+-%.2f\n%.2f~%.2f", m_stTestItem[nIndex].m_fCriteria_CNO[iBank_no][iObject_no], m_stTestItem[nIndex].m_fDelta_CNO[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_CNO[iBank_no][iObject_no] - m_stTestItem[nIndex].m_fDelta_CNO[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_CNO[iBank_no][iObject_no] + m_stTestItem[nIndex].m_fDelta_CNO[iBank_no][iObject_no]);
	sOut1.Format(L"%.2f", m_stTestItem[nIndex].m_fObject_CNO[iBank_no][iObject_no]);
	ShowTestResult(nIndex, knIndex, sOut, sOut1, bResult);
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;
	CString updateResulst;
	if (bResult)
		updateResulst = L"PASS";
	else
		updateResulst = L"FAIL";
	if (Upload2MesMiddleResult(nIndex, STCNO_1_0, ST_CNO_1_0_RST, sOut1))
	{
		//if (m_bKeep_Going)
		//{
		bResult = TRUE;
		//}
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::STCNO_1_1Test(int nIndex, BOOL bResult)
{
	CString sOut, sOut1;
	int iBank_no = 1, iObject_no = 1;

	StopTimeCounter();

	m_bItemResult[nIndex][STCNO_1_1] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	//sOut.Format(L"%f\n+-%f", m_fCriteria_CNO[0][0], m_fDelta_CNO[0][0]);
	sOut.Format(L"%.2f+-%.2f\n%.2f~%.2f", m_stTestItem[nIndex].m_fCriteria_CNO[iBank_no][iObject_no], m_stTestItem[nIndex].m_fDelta_CNO[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_CNO[iBank_no][iObject_no] - m_stTestItem[nIndex].m_fDelta_CNO[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_CNO[iBank_no][iObject_no] + m_stTestItem[nIndex].m_fDelta_CNO[iBank_no][iObject_no]);
	sOut1.Format(L"%.2f", m_stTestItem[nIndex].m_fObject_CNO[iBank_no][iObject_no]);
	ShowTestResult(nIndex, knIndex, sOut, sOut1, bResult);
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;
	CString updateResulst;
	if (bResult)
		updateResulst = L"PASS";
	else
		updateResulst = L"FAIL";
	if (Upload2MesMiddleResult(nIndex, STCNO_1_1, ST_CNO_1_1_RST, sOut1))
	{
		//if (m_bKeep_Going)
		//{
		bResult = TRUE;
		//}
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::STCNO_1_2Test(int nIndex, BOOL bResult)
{
	CString sOut, sOut1;
	int iBank_no = 1, iObject_no = 2;

	StopTimeCounter();

	m_bItemResult[nIndex][STCNO_1_2] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	//sOut.Format(L"%f\n+-%f", m_fCriteria_CNO[0][0], m_fDelta_CNO[0][0]);
	sOut.Format(L"%.2f+-%.2f\n%.2f~%.2f", m_stTestItem[nIndex].m_fCriteria_CNO[iBank_no][iObject_no], m_stTestItem[nIndex].m_fDelta_CNO[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_CNO[iBank_no][iObject_no] - m_stTestItem[nIndex].m_fDelta_CNO[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_CNO[iBank_no][iObject_no] + m_stTestItem[nIndex].m_fDelta_CNO[iBank_no][iObject_no]);
	sOut1.Format(L"%.2f", m_stTestItem[nIndex].m_fObject_CNO[iBank_no][iObject_no]);
	ShowTestResult(nIndex, knIndex, sOut, sOut1, bResult);
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;
	CString updateResulst;
	if (bResult)
		updateResulst = L"PASS";
	else
		updateResulst = L"FAIL";
	if (Upload2MesMiddleResult(nIndex, STCNO_1_2, ST_CNO_1_2_RST, sOut1))
	{
		//if (m_bKeep_Going)
		//{
		bResult = TRUE;
		//}
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::STCNO_1_3Test(int nIndex, BOOL bResult)
{
	CString sOut, sOut1;
	int iBank_no = 1, iObject_no = 3;
	StopTimeCounter();
	m_bItemResult[nIndex][STCNO_1_3] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	//sOut.Format(L"%f\n+-%f", m_fCriteria_CNO[0][0], m_fDelta_CNO[0][0]);
	sOut.Format(L"%.2f+-%.2f\n%.2f~%.2f", m_stTestItem[nIndex].m_fCriteria_CNO[iBank_no][iObject_no], m_stTestItem[nIndex].m_fDelta_CNO[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_CNO[iBank_no][iObject_no] - m_stTestItem[nIndex].m_fDelta_CNO[iBank_no][iObject_no], m_stTestItem[nIndex].m_fCriteria_CNO[iBank_no][iObject_no] + m_stTestItem[nIndex].m_fDelta_CNO[iBank_no][iObject_no]);
	sOut1.Format(L"%.2f", m_stTestItem[nIndex].m_fObject_CNO[iBank_no][iObject_no]);
	ShowTestResult(nIndex, knIndex, sOut, sOut1, bResult);
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;
	CString updateResulst;
	if (bResult)
		updateResulst = L"PASS";
	else
		updateResulst = L"FAIL";
	if (Upload2MesMiddleResult(nIndex, STCNO_1_3, ST_CNO_1_3_RST, sOut1))
	{
		//if (m_bKeep_Going)
		//{
		bResult = TRUE;
		//}
		ContinueTestFlow(nIndex, bResult);
	}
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
BOOL RadarATPTestDlg::WSNTest(int nIndex, CString strRst)
{
	StopTimeCounter();
	//BOOL bResult = (BOOL)_ttoi(strRst.Left(1));
	CString strID = strRst.Right(strRst.GetLength() - 1);

	//m_bItemResult[nIndex][WSN] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	ShowTestResult(nIndex, knIndex, ECU_SN_WRITE_RESPONSE + m_stTestItem[nIndex].strECUSNWrite, strID, m_bItemResult[nIndex][WSN]);//display the test result m_strSerialNumber[nIndex] display at the value column,ECU_WRITE_DEVICE_ID_RESPONSE display at the value column,  bResult the test result

	//�x�s���G
	m_stTestItem[nIndex].vTester[knIndex].bResult = m_bItemResult[nIndex][WSN];
	if (Upload2MesMiddleResult(nIndex, WSN, WSN_RST, strID))
	{
		ContinueTestFlow(nIndex, m_bItemResult[nIndex][WSN]);
	}
	return TRUE;
}



BOOL RadarATPTestDlg::ShowUIandContinueTest(int nIndex, DataToPass& strRst) {
	StopTimeCounter();
	CString strValue = strRst.strValue;
	bool bValue = strRst.bValue;
	CString  strResult = strRst.strResult;
	int testItemIndex = strRst.testItemIndex;
	CString  errorCode = strRst.errorCode;
	m_bItemResult[nIndex][testItemIndex] = bValue;
	const int knIndex = GetStatusIndex(nIndex); // the current Test Items.
	if (m_chkGS.GetCheck() == BST_UNCHECKED)
	{
		if (_ttoi(m_strRetestCount[nIndex]) < 2 && !m_bItemResult[nIndex][testItemIndex])
		{
			CString strRetestPath, strRetestCount;
			strRetestPath.Format(L".//Retest//%s.txt", m_strSerialNumber[nIndex]);
			strRetestCount.Format(L"Retest:%d", _ttoi(m_strRetestCount[nIndex]) + 1);
			WriteFileData(strRetestPath, strRetestCount);
			m_bRepeatTest[nIndex] = TRUE;
		}
	}

	ShowTestResult(nIndex, knIndex, strResult, strValue, bValue);//display the test result m_strSerialNumber[nIndex] display at the value column,ECU_WRITE_DEVICE_ID_RESPONSE display at the value column,  bResult the test result
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = m_bItemResult[nIndex][testItemIndex];
	if (Upload2MesMiddleResult(nIndex, testItemIndex, errorCode, strValue))
	{
		ContinueTestFlow(nIndex, m_bItemResult[nIndex][testItemIndex]);
	}
	return TRUE;
}


BOOL RadarATPTestDlg::RSNTest(int nIndex, CString strSN)
{
	StopTimeCounter();

	/*	BOOL bResult = (BOOL)_ttoi(strSN.Left(1));
		CString strID = strSN.Right(strSN.GetLength() - 1);

		m_bItemResult[nIndex][RSN] = bResult;
		const int knIndex = GetStatusIndex(nIndex);
		ShowTestResult(nIndex, knIndex, m_strSerialNumber[nIndex], m_strSerialNumber[nIndex], bResult);//display the test result strID display at the value column,  bResult the test result
	*/
	ShowTestResult(nIndex, GetStatusIndex(nIndex), m_strSerialNumber[nIndex], strSN, m_bItemResult[nIndex][RSN]);
	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = m_bItemResult[nIndex][RSN];
	if (Upload2MesMiddleResult(nIndex, RSN, RSN_RST, strSN))
	{
		ContinueTestFlow(nIndex, m_bItemResult[nIndex][RSN]);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::WIDTest(int nIndex, CString strRst)
{
	StopTimeCounter();

	//CString strID = strRst.Right(strRst.GetLength() - 1);
	CString strID = strRst;

	const int knIndex = GetStatusIndex(nIndex);
	ShowTestResult(nIndex, knIndex, RADAR_SN_WRITE_RESPONSE + m_stTestItem[nIndex].strRADARSNWrite, strID, m_bItemResult[nIndex][WID]);//display the test result m_strSerialNumber[nIndex] display at the value column,ECU_WRITE_DEVICE_ID_RESPONSE display at the value column,  bResult the test result
	m_stTestItem[nIndex].vTester[knIndex].bResult = m_bItemResult[nIndex][WID];
	if (Upload2MesMiddleResult(nIndex, WID, WID_RST, strID))
	{
		ContinueTestFlow(nIndex, m_bItemResult[nIndex][WID]);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::RIDTest(int nIndex, CString strSN)
{
	StopTimeCounter();

	//const BOOL bResult = (m_stTestItem[nIndex].strMCUVer.CompareNoCase(strMcuVersion) == 0) ? TRUE : FALSE;
	const BOOL bResult = (strSN.CompareNoCase(m_strSerialNumber[nIndex]) == 0) ? TRUE : FALSE;
	m_bItemResult[nIndex][RID] = bResult;
	ShowTestResult(nIndex, GetStatusIndex(nIndex), m_strSerialNumber[nIndex], strSN, bResult);

	//�x�s���G
	m_stTestItem[nIndex].vTester[GetStatusIndex(nIndex)].bResult = bResult;

	if (Upload2MesMiddleResult(nIndex, RID, RID_RST, strSN))
	{
		ContinueTestFlow(nIndex, bResult);
	}

	return TRUE;
}

/*BOOL RadarATPTestDlg::RIDTest(int nIndex, CString strRst)
{
	StopTimeCounter();

	BOOL bResult = (BOOL)_ttoi(strRst.Left(1));
	CString strID = strRst.Right(strRst.GetLength() - 1);

	m_bItemResult[nIndex][RID] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	ShowTestResult(nIndex, knIndex, m_strSerialNumber[nIndex], strID, bResult);//display the test result strID display at the value column,  bResult the test result
	//ShowTestResult(nIndex, knIndex, m_strSerialNumber[nIndex], m_strSerialNumber[nIndex], bResult);//display the test result strID display at the value column,  bResult the test result

																								   //�x�s���G
	m_stTestItem[nIndex].vTester[knIndex].bResult = bResult;
	if (Upload2MesMiddleResult(nIndex, RID, RID_RST, strID))
	{
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::GPIOATest(int nIndex, BOOL bResult)
{
	StopTimeCounter();

	m_bItemResult[nIndex][GPIOA] = bResult;
	const int knIndex = GetStatusIndex(nIndex);
	ShowTestResult(nIndex, knIndex, L"N/A", L"N/A", bResult);

	//�x�s���G
	m_stTestItem[nIndex].vTester[knIndex].bResult = bResult;
	CString updateResulst;
	if (bResult)
		updateResulst = L"PASS";
	else
		updateResulst = L"FAIL";
	if (Upload2MesMiddleResult(nIndex, GPIOA, GPIOA_RST, updateResulst))
	{
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::LEDVerify(int nIndex)
{
	StopTimeCounter();
	//�x�s���G
	BOOL bResult = m_bItemResult[nIndex][MLED];
	const int knIndex = GetStatusIndex(nIndex);
	m_stTestItem[nIndex].vTester[knIndex].bResult = bResult;
	ShowTestResult(nIndex, knIndex, L"N/A", L"N/A", bResult);
	CString updateResulst;
	if (bResult)
		updateResulst = L"PASS";
	else
		updateResulst = L"FAIL";
	if (Upload2MesMiddleResult(nIndex, MLED, LED_RST, updateResulst))
	{
		ContinueTestFlow(nIndex, bResult);
	}

	return TRUE;
}

BOOL RadarATPTestDlg::SPEAKERVerify(int nIndex)
{
	StopTimeCounter();
	//�x�s���G
	BOOL bResult = m_bItemResult[nIndex][MSPEAKER];
	const int knIndex = GetStatusIndex(nIndex);
	m_stTestItem[nIndex].vTester[knIndex].bResult = bResult;
	ShowTestResult(nIndex, knIndex, L"N/A", L"N/A", bResult);
	CString updateResulst;
	if (bResult)
		updateResulst = L"PASS";
	else
		updateResulst = L"FAIL";
	if (Upload2MesMiddleResult(nIndex, MSPEAKER, SPEAKER_RST, updateResulst))
	{
		ContinueTestFlow(nIndex, bResult);
	}

	return TRUE;
}*/
//Process to handle activecurrentTest result,strValue is the test result value
BOOL RadarATPTestDlg::ActiveCurrentTest(int nIndex, CString strValue)
{
	StopTimeCounter();
	const double kdValue = _wtof(strValue);
	const int knIndex = GetStatusIndex(nIndex);
	BOOL bResult = TRUE;
	if (strValue == "")
	{
		bResult = FALSE;
	}
	else
	{
		if (m_stTestItem[nIndex].dAcive_current_min < kdValue || m_stTestItem[nIndex].dAcive_current_max > kdValue)
		{
			bResult = FALSE;
		}
		else
		{
			bResult = TRUE;
		}
	}
	m_bItemResult[nIndex][ACTIVECURRENT] = bResult;
	CString strCriteria;
	strCriteria.Format(L"%.2lf <= VALUE <= %.2lf", m_stTestItem[nIndex].dAcive_current_min, m_stTestItem[nIndex].dAcive_current_max);
	ShowTestResult(nIndex, knIndex, strCriteria, strValue, bResult);

	//�x�s���G
	m_stTestItem[nIndex].vTester[knIndex].dValue = kdValue;
	m_stTestItem[nIndex].vTester[knIndex].bResult = bResult;
	if (Upload2MesMiddleResult(nIndex, ACTIVECURRENT, ACTIVE_CURRENT_RST, strValue))
	{
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}

BOOL RadarATPTestDlg::CheckCurrentTest(int nIndex, CString strValue) // LADAR.
{
	const double kdValue = _wtof(strValue);
	const int knIndex = GetStatusIndex(nIndex);
	BOOL bResult = TRUE;
	CString sOut;


	if ((m_stTestItem[nIndex].vTester[knIndex].dMin > kdValue || m_stTestItem[nIndex].vTester[knIndex].dMax < kdValue))
	{
		bResult = FALSE;
	}
	else
	{
		bResult = TRUE;
	}
	return bResult;
}

BOOL RadarATPTestDlg::ECUActiveCurrentTest(int nIndex, CString strValue)
{
	StopTimeCounter();
	CString sOut;
	CString strCriteria;

	const double kdValue = _wtof(strValue);
	const int knIndex = GetStatusIndex(nIndex);
	BOOL bResult;

	if (strValue == "")
	{
		bResult = FALSE;
	}
	else
	{
		if (m_stTestItem[nIndex].dECU_Acive_current_min > kdValue || m_stTestItem[nIndex].dECU_Acive_current_max < kdValue)
		{
			bResult = FALSE;
		}
		else
		{
			bResult = TRUE;
		}
	}
	m_bItemResult[nIndex][ECUACTIVECURRENT] = bResult;
	strCriteria.Format(L"%.2lf <= VALUE <= %.2lf", m_stTestItem[nIndex].dECU_Acive_current_min, m_stTestItem[nIndex].dECU_Acive_current_max);
	ShowTestResult(nIndex, knIndex, strCriteria, strValue, bResult);

	//�x�s���G
	m_stTestItem[nIndex].vTester[knIndex].dValue = kdValue;
	m_stTestItem[nIndex].vTester[knIndex].bResult = bResult;
	if (Upload2MesMiddleResult(nIndex, ECUACTIVECURRENT, ECU_ACTIVE_CURRENT_RST, strValue))
	{
		ContinueTestFlow(nIndex, bResult);
	}
	return TRUE;
}



BOOL RadarATPTestDlg::ReqFinishCurrentError(CString str)
{
	StopTimeCounter();
	PostMessageToUpdateHistory(0, this, str);
	return TRUE;
}

BOOL RadarATPTestDlg::ReqClearCurrentError(CString str)
{
	StopTimeCounter();
	PostMessageToUpdateHistory(0, this, str);
	return TRUE;
}

BOOL RadarATPTestDlg::IsFA_AUTOTest(void)
{
	if (m_stTestItem[0].strLine.CompareNoCase(L"FAAUTO") == 0) {
		return TRUE;
	}
	else {
		return FALSE;
	}
}

BOOL RadarATPTestDlg::IsFA_UITest(void)
{
	if (m_stTestItem[0].strLine.CompareNoCase(L"FAUI") == 0) {
		return TRUE;
	}
	else {
		return FALSE;
	}
}

BOOL RadarATPTestDlg::IsRADARTest(void)
{
	MessageBox(m_stTestItem[0].strLine);
	if (m_stTestItem[0].strLine.CompareNoCase(L"RADAR") == 0)
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}

BOOL RadarATPTestDlg::IsOSDLTest(void)
{
	if (m_stTestItem[0].strLine.CompareNoCase(L"OSDL") == 0) {
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}

BOOL RadarATPTestDlg::IsSATest(void)
{
	if (m_stTestItem[0].strLine.CompareNoCase(L"SA") == 0) {
		return TRUE;
	}
	else {
		return FALSE;
	}
}

static const unsigned int vCRC16[256] =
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

unsigned int RadarATPTestDlg::CRC16(void* pData, unsigned int len, unsigned int uCRC)
{
	unsigned char* pbyte = (unsigned char*)pData;
	uCRC = uCRC & 0xffff;
	while (len--)
	{
		unsigned char uIndex = uCRC ^ *pbyte++;
		uCRC = (uCRC >> 8) ^ vCRC16[uIndex];
	}
	return uCRC;
}

BOOL RadarATPTestDlg::FileCRC16(LPCTSTR lpszFileName, unsigned int* p_uCRC)
{
	CFile oFile;
	if (!oFile.Open(lpszFileName, CFile::modeRead)) {
		return FALSE;
	}
	unsigned int uCRC;
	CByteArray fileData;
	fileData.SetSize((INT_PTR)oFile.GetLength());
	UINT bytesRead = oFile.Read(fileData.GetData(), fileData.GetSize());
	uCRC = CRC16(fileData.GetData(), bytesRead, -1);
	*p_uCRC = uCRC;
	oFile.Close();
	return TRUE;
}

/*BOOL RadarATPTestDlg::MCUDownload(CString& strVal)
{
	BOOL bRet;
	bRet = FALSE;
	system("del MCU_DOWNLOAD\\download.txt");
	if (PathFileExistsA("MCU_DOWNLOAD\\download.txt"))
	{
		strVal = L"can not delete download.txt";
		return FALSE;
	}
	system("mcudownload.bat");
	int nburn;
	int nFindToken;
	int nLength = 0;
	CString strTmp;
	nburn = 0;
	CString strLine;
	TRY
	{
		CStdioFile file(L"MCU_DOWNLOAD\\download.txt", CFile::modeRead);
		while (file.ReadString(strLine))
		{
			nLength = strLine.GetLength();
			nFindToken = strLine.Find(L"success");
			if (nFindToken != -1)
			{
				nburn++;
			}
		}
	}
		CATCH_ALL(e)
	{
		e->ReportError();
	}
	END_CATCH_ALL
		if (nburn >= 1)
		{
			bRet = TRUE;
		}
	return bRet;
}
*/
/*BOOL RadarATPTestDlg::SendEnter2CPU(int nIndex)
{
	CString strTmp;
	//int nLength;
	do
	{
		m_AtQuery[nIndex].SendCmdDataToSOC(L"\r\n");
		Sleep(50);
	} while (m_bSendEnter2CPU);

	return m_bSendEnter2CPU;
}*/

BOOL RadarATPTestDlg::FlashECU(int nIndex)
{

	FILE* file;
	int nFindToken;
	char cmd[4096] = { 0 };
	CString strECUCmd;
	CString strLog;
	CString fw;
	CString strResult;
	CString strFWPath;
	BOOL bResult;
	bResult = FALSE;
	strFWPath = m_stTestItem[nIndex].strMCUFilePath;
	PostMessageToUpdateHistory(nIndex, this, L"Start FW D/L!");
	fw.Format(L"MCU_FW%d", nIndex + 1);
	strFWPath.Replace(L"FW", fw);
	strECUCmd.Format(L"\"C:\\Program Files\\STMicroelectronics\\STM32Cube\\STM32CubeProgrammer\\bin\\STM32_Programmer_CLI.exe\" -c port=SWD sn=%s -w %s -rst", m_sSTSN[nIndex], strFWPath); // for testing , need to know the sn.
	//strECUCmd.Format(L"\"C:\\Program Files\\STMicroelectronics\\STM32Cube\\STM32CubeProgrammer\\bin\\STM32_Programmer_CLI.exe\" -c port=SWD -rst -e all -w %s", strFWPath);//
	//strECUCmd.Format(L"\"C:\\Program Files\\STMicroelectronics\\STM32Cube\\STM32CubeProgrammer\\bin\\STM32_Programmer_CLI.exe\" -c port=SWD -rst  -w %s", strFWPath);//
	strLog.Format(L"MCU FW D/L CMD:%s", strECUCmd);
	//WriteLogFile(nIndex, strLog);
	logFile[nIndex].Log(strLog);
	if ((file = _wpopen(strECUCmd, _T("r"))) != NULL)
	{
		while (fgets(cmd, sizeof(cmd) - 1, file) != NULL)
		{
			strResult += cmd;
		}
		_pclose(file);
	}
	
	nFindToken = strResult.Find(L"File download complete");
	if (nFindToken != -1)
	{
		PostMessageToUpdateHistory(nIndex, this, L"(Ps) FW D/L success!");
		bResult = TRUE;
	}
	strLog.Format(L"GPS D/L Result:%s", strResult);
	//WriteLogFile(nIndex, strLog);
	logFile[nIndex].Log(strLog);
	return bResult;
}


BOOL RadarATPTestDlg::FlashRADAR(int nIndex)
{

	FILE* file;
	int nFindToken;
	int n = 0;
	char cmd[4096] = { 0 };
	CString strRADARCmd;
	CString strLog;
	CString fw;
	CString strResult;
	CString strFWPath;
	CString strUniflashPackageRoot = L".\\FW\\uniflash_windows_64\\ccs_base\\DebugServer\\bin\\DSlite1.exe flash ";
	CString strConfigsFile = L"-c .\\FW\\awr1642.ccxml ";
	CString	strSettings;
	BOOL bResult;
	bResult = FALSE;
	n = nIndex + 1;
	strFWPath = m_stTestItem[nIndex].strRADARFilePath;
	strSettings.Format(L"-l .\\FW\\TI_COM%d.txt ", m_stTestItem[nIndex].nRadarComPort);
	fw.Format(L"RADAR_FW%d", nIndex + 1);
	strFWPath.Replace(L"FW", fw);
	strUniflashPackageRoot.Replace(L"FW", fw);
	strConfigsFile.Replace(L"FW", fw);
	strSettings.Replace(L"FW", fw);
	PostMessageToUpdateHistory(nIndex, this, L"Start RADAR FW D/L!");
	strRADARCmd.Format(L"%s%s%s-t 150 -s VerifyAfterProgramLoad=2 -n 1 -e -f %s,1", strUniflashPackageRoot, strConfigsFile, strSettings, strFWPath);
	strLog.Format(L"RADAR FW D/L CMD:%s", strRADARCmd);
	//WriteLogFile(nIndex, strLog);
	logFile[nIndex].Log(strLog);
	if ((file = _wpopen(strRADARCmd, _T("r"))) != NULL)
	{
		while (fgets(cmd, sizeof(cmd) - 1, file) != NULL)
		{
			strResult += cmd;
		}
		_pclose(file);
	}
	//_pclose(file);
	nFindToken = strResult.Find(L"Success");
	if (nFindToken != -1)
	{
		PostMessageToUpdateHistory(nIndex, this, L"(Ps) RADAR FW D/L success!");
		bResult = TRUE;
	}
	else
	{
		PostMessageToUpdateHistory(nIndex, this, L"(Er) RADAR FW D/L Fail!");
	}
	strLog.Format(L"RADAR D/L Result:%s", strResult);
	//WriteLogFile(nIndex, strLog);
	logFile[nIndex].Log(strLog);
	return bResult;
}

BOOL RadarATPTestDlg::FlashINDICATOR(int nIndex)
{
	FILE* file;
	int nFindToken;
	char cmd[4096] = { 0 };
	CString strECUCmd;
	CString strLog;
	CString fw;
	CString strResult;
	CString strFWPath;
	BOOL bResult;
	bResult = FALSE;
	strFWPath = m_stTestItem[nIndex].strMCUFilePath;
	PostMessageToUpdateHistory(nIndex, this, L"Start ECU FW D/L!");
	fw.Format(L"MCU_FW%d", nIndex + 1);
	strFWPath.Replace(L"FW", fw);
	strECUCmd.Format(L"\"C:\\Program Files\\STMicroelectronics\\STM32Cube\\STM32CubeProgrammer\\bin\\STM32_Programmer_CLI.exe\" -c port=SWD sn=%s -w %s -rst", m_sSTSN[nIndex], strFWPath);
	strLog.Format(L"MCU FW D/L CMD:%s", strECUCmd);
	//WriteLogFile(nIndex, strLog);
	logFile[nIndex].Log(strLog);
	if ((file = _wpopen(strECUCmd, _T("r"))) != NULL)
	{
		while (fgets(cmd, sizeof(cmd) - 1, file) != NULL)
		{
			strResult += cmd;
		}
		_pclose(file);
	}
	
	nFindToken = strResult.Find(L"File download complete");
	if (nFindToken != -1)
	{
		PostMessageToUpdateHistory(nIndex, this, L"(Ps)  ECU FW D/L success!");
		bResult = TRUE;
	}
	strLog.Format(L"GPS D/L Result:%s", strResult);
	//WriteLogFile(nIndex, strLog);
	logFile[nIndex].Log(strLog);
	return bResult;
}

BOOL RadarATPTestDlg::CompareChecksum(LPCTSTR lpszFileName1, LPCTSTR lpszFileName2)
{
	unsigned int uFileCRCOriginal = 0;
	if (!FileCRC16(lpszFileName1, &uFileCRCOriginal)) {
		return FALSE;
	}
	unsigned int uFileCRCCopied = 0;
	if (!FileCRC16(lpszFileName2, &uFileCRCCopied)) {
		return FALSE;
	}
	if (uFileCRCOriginal != uFileCRCCopied) {
		return FALSE;
	}
	return TRUE;
}

void RadarATPTestDlg::GeneralErrorHandle(CString str)
{
	StopTimeCounter();
	m_EDInfo.SetWindowText(str);
}

void RadarATPTestDlg::OnCancel()
{
	m_tpWorkerThreadPool.Destroy();
	SaveUISettings();
	for (int i = 0; i < 4; i++)
	{
		SavePortSettings(i);
	}
	CDialog::OnCancel();
}

BOOL RadarATPTestDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_RETURN)
	{
		return TRUE;
	}
	return CDialog::PreTranslateMessage(pMsg);
}

void RadarATPTestDlg::OnBnClickedButtonAutoFillData()
{
	m_EDStation.SetWindowText(L"1234");
	m_EDTester.SetWindowText(L"1234567");
	m_EDSN[0].SetWindowText(L"19H1529999RT");
}

BOOL RadarATPTestDlg::UpdateHistory(int nIndex, const CString& strMessage)
{
	//WriteLogFile(nIndex, strMessage);
	logFile[nIndex].Log(strMessage);
	CString logstr;
	if (strMessage.GetLength() > 0)
	{
		logstr.Format(L"%d. " + strMessage, nIndex + 1);
		m_strHistory += logstr;
		m_strHistory += ("\r\n");
		m_EDInfo.SetWindowText(m_strHistory);
		m_EDInfo.LineScroll(m_EDInfo.GetLineCount(), 0);
	}
	return TRUE;
}



void RadarATPTestDlg::UpdateCurrentTestItem(const CString& strCurrentTestItem)
{
	m_stCurrentTestItem.SetTextColor(static_cast<COLORREF>(0x00960A96));
	m_stCurrentTestItem.SetText(strCurrentTestItem);
}

void RadarATPTestDlg::UpdateTestProgress(const TestProgress& tpTestProgress)
{
	CString strTestProgress;
	if ((tpTestProgress.nFinishedItemCount == 0) && (tpTestProgress.nTotalItemCount == 0)) {
		m_pcTestProgress.SetPos(0);
	}
	else {
		m_pcTestProgress.SetRange32(0, tpTestProgress.nTotalItemCount);
		m_pcTestProgress.SetPos(tpTestProgress.nFinishedItemCount);
		strTestProgress.Format(L"%d/%d", tpTestProgress.nFinishedItemCount, tpTestProgress.nTotalItemCount);
	}

	m_stTestProgress.SetTextColor(static_cast<COLORREF>(0x00960A96));
	m_stTestProgress.SetText(strTestProgress);
}

void RadarATPTestDlg::UpdateOpTip(const CString& strOpTip)
{
	m_stOpTip.SetTextColor(LIGHTBLUE).SetFontSize(14).SetText(strOpTip);
}

BOOL RadarATPTestDlg::PostMessageToUpdateCurrentTestItem(int nIndex, RadarATPTestDlg* pMain, const CString& strCurrentTestItem)
{
	CString sOut;
	CString* pstrCurrentTestItem = new CString(strCurrentTestItem);

	sOut.Format(_T("%1d."), nIndex + 1);
	//pMain->WriteLogFile(nIndex, strCurrentTestItem);
	pMain->logFile[nIndex].Log(strCurrentTestItem);
	if (m_bSequential == TRUE)
	{
		*pstrCurrentTestItem = sOut + *pstrCurrentTestItem;
	}

	if (pMain->PostMessage(WM_UPDATE_UI, WM_UPDATE_CURRENT_TEST_ITEM, (LPARAM)pstrCurrentTestItem) != 1)
	{
		delete pstrCurrentTestItem;
		pstrCurrentTestItem = nullptr;
		return FALSE;
	}

	return TRUE;
}

BOOL RadarATPTestDlg::PostMessageToUpdateTestProgress(RadarATPTestDlg* pMain, int nFinishedItemCount, int nTotalItemCount)
{
	TestProgress* ptpTestProgress = new TestProgress();
	ptpTestProgress->nFinishedItemCount = nFinishedItemCount;
	ptpTestProgress->nTotalItemCount = nTotalItemCount;
	if (pMain->PostMessage(WM_UPDATE_UI, WM_UPDATE_TEST_ITEM_PROGRESS, (LPARAM)ptpTestProgress) != 1)
	{
		delete ptpTestProgress;
		ptpTestProgress = nullptr;
		return FALSE;
	}

	return TRUE;
}

BOOL RadarATPTestDlg::PostMessageToClearTestProgress(RadarATPTestDlg* pMain)
{
	TestProgress* ptpTestProgress = new TestProgress();
	ptpTestProgress->nFinishedItemCount = 0;
	ptpTestProgress->nTotalItemCount = 0;
	if (pMain->PostMessage(WM_UPDATE_UI, WM_UPDATE_TEST_ITEM_PROGRESS, (LPARAM)ptpTestProgress) != 1)
	{
		delete ptpTestProgress;
		ptpTestProgress = nullptr;
		return FALSE;
	}

	return TRUE;
}

BOOL RadarATPTestDlg::PostMessageToUpdateOpTip(RadarATPTestDlg* pMain, const CString& strOpTip)
{
	CString* pstrOpTip = new CString(strOpTip);
	if (pMain->PostMessage(WM_UPDATE_UI, WM_UPDATE_OP_TIP, (LPARAM)pstrOpTip) != 1)
	{
		delete pstrOpTip;
		pstrOpTip = nullptr;
		return FALSE;
	}

	return TRUE;
}

BOOL RadarATPTestDlg::PostMessageToUpdateHistory(int nIndex, RadarATPTestDlg* pMain, const CString& strMessage)
{
	CString* pstrMessage = new CString(strMessage);
	if (pMain->PostMessage(WM_UPDATE_UI, WM_UPDATE_HISTORY + nIndex, (LPARAM)pstrMessage) != 1)
	{
		delete pstrMessage;
		pstrMessage = nullptr;
		return FALSE;
	}

	return TRUE;
	//return TRUE;
}

void RadarATPTestDlg::ClearConfig(int nIndex)
{
	m_stTestItem[nIndex].nATComPort = 0;
	//m_stTestItem[nIndex].nRadarComPort = 0;
	m_stTestItem[nIndex].nMeterComPort_1 = 0;
	m_stTestItem[nIndex].nNum = 0;
	m_stTestItem[nIndex].nPLCComPort = 0;
	m_stTestItem[nIndex].nSerialNumberLength = 14;
	m_stTestItem[nIndex].strConfigVer.Empty();
	m_stTestItem[nIndex].strDriveName.Empty();
	m_stTestItem[nIndex].strCANTest.Empty();
	m_stTestItem[nIndex].strConfigfileVer.Empty();
	m_stTestItem[nIndex].g_strfwVer.Empty();
	m_stTestItem[nIndex].strLine.Empty();
	//m_stTestItem[nIndex].strFactory_Line.Empty();
	//m_stTestItem[nIndex].bTestResult = FALSE;
	m_stTestItem[nIndex].strMCUFilePath.Empty();
	m_stTestItem[nIndex].strRADARFilePath.Empty();
	m_stTestItem[nIndex].strMCUVer.Empty();
	m_stTestItem[nIndex].strModelName.Empty();
	m_stTestItem[nIndex].vTester.clear();

	m_AtQuery[nIndex].nResponseTest = 0;
	m_AtQuery[nIndex].nSVnum = 0;
}

BOOL RadarATPTestDlg::CheckTestConnection(int nIndex)
{
	return TRUE;
}

BOOL RadarATPTestDlg::DoSuspendTestDone(int nIndex)
{
	CString strErrorMessage;

	if (g_iSuspendTestDone > 0)
	{
		//if (m_PLC[nIndex].ReqPowerOFF(FACTORY_PLC_CMD_POWER_OFF) == FALSE)
		if (m_PLC[nIndex].ArduinoCmd(REQ_ECU_OFF, REQ_ECU_OFF_OK) == FALSE)
		{
			strErrorMessage.Format(L"Arduino OFF command FAIL, please check relay");
			PostMessageToUpdateHistory(nIndex, this, strErrorMessage);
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
BOOL RadarATPTestDlg::DoTestInitJob(int nIndex) // tomorrow need to add here.
{
#define NO_CHECK_CONNECT 3
	//Open ECU port
	//OpenSNLogFile(nIndex, m_strSerialNumber[nIndex]);
	// Minh changed Using Logger class to easy can modify the directory and file name 
	//logFile[nIndex];
	//CString logFolder = _T("C:\\Logs");
	logFile[nIndex].SetLogFolder(LOG_DIRECTORY);
	CString strLogFileName;
	CTime timeCurrentTime = CTime::GetCurrentTime();
	strLogFileName.Format(L"RADAR-%04d%02d%02d-%s.log", timeCurrentTime.GetYear(), timeCurrentTime.GetMonth(), timeCurrentTime.GetDay(), m_strSerialNumber[nIndex]);
	logFile[nIndex].SetLogFileName(strLogFileName);
	logFile[nIndex].OpenLogFile();
	// add for failed Log  file 
	// End Minh add 
	if (m_AtQuery[nIndex].Init(m_stTestItem[nIndex].nATComPort) == FALSE)//Initial ECU port
	{
		CString sOut;

		//Fail--> Show the open fail result to History column
		//UpdateHistory(nIndex, L"Init AT COM port fail.");
		sOut.Format(L"%d.ECU port COM%d Open fail.Please Check", nIndex + 1, m_stTestItem[nIndex].nATComPort);
		MessageBox(sOut);
		return FALSE;
	}
	//Open NodeMCU-32S port Minh added here.
	//1. let user select the port. 
	//2. initialize the port 
	//end Minh added for  NodeMCU-32S
	//Open Arduino port
	//int selectedESP = m_cbESPComPort[nIndex].GetCurSel();
	//if (selectedESP != 0) {
	//	m_ESP32[nIndex].Exit();
	//}
	//if (m_stTestItem[nIndex].nEspComPort != 0) {
	//	if (m_ESP32[nIndex].Init(m_stTestItem[nIndex].nEspComPort) == FALSE)//Initial ECU port
	//	{
	//		CString sOut;
	//		//Fail--> Show the open fail result to History column
	//		//UpdateHistory(nIndex, L"Init AT COM port fail.");
	//		sOut.Format(L"%d.ESP port COM%d Open fail.Please Check", nIndex + 1, m_stTestItem[nIndex].nEspComPort);
	//		MessageBox(sOut);
	//		return FALSE;
	//	}
	//}
	// end Minh add for ESP.
	if (m_PLC_Init_Port[nIndex] != 0)
	{
		m_PLC[nIndex].Exit();
		m_PLC_Init_Port[nIndex] = 0;
	}

	//if (m_stTestItem[nIndex].nPLCComPort != 0) {

	//	if (m_ESP32[nIndex].Init(m_stTestItem[nIndex].nEspComPort) == FALSE)
	//	{
	//		//PostMessageToUpdateCurrentTestItem(nIndex, this, L"Arduino Action");
	//		Sleep(4000);
	//		CString sOut;
	//		sOut.Format(L"%d.ESP COM%d port open fail!! Please Check", (nIndex + 1), m_stTestItem[nIndex].nEspComPort);
	//		MessageBox(sOut);
	//		return FALSE;
	//	}

	//}
	if (m_stTestItem[nIndex].nPLCComPort != 0 && m_PLC_Init_Port[nIndex] != m_stTestItem[nIndex].nPLCComPort)
	{
		if (InitPLC(nIndex) == FALSE)
		{
			CString sOut;

			//UpdateHistory(nIndex, L"PLC COM port fail.");
			sOut.Format(L"%d.Arduino COM%d port open fail!! Please Check", (nIndex + 1), m_stTestItem[nIndex].nPLCComPort);
			MessageBox(sOut);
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
	if (g_iCheckConnect != NO_CHECK_CONNECT) {   //for mcu download
		//Do the Active current Port operation
		if (m_stTestItem[nIndex].nMeterComPort_1 != 0 && m_GDM360_1_Init_Port[nIndex] != m_stTestItem[nIndex].nMeterComPort_1)
		{
			if (m_GDM360_1_Init_Port[nIndex] != 0)
			{
				m_GDM360_1_ActiveCurrent[nIndex].Exit();
				m_GDM360_1_Init_Port[nIndex] = 0;
			}
			if (InitGDM360_1(nIndex) == FALSE)//Open Meter and set the Meter Range
			{
				CString sOut;

				sOut.Format(L"Open GDM360 COM%d port fail! Please Check", m_stTestItem[nIndex].nMeterComPort_1);
				MessageBox(sOut);
				return FALSE;
			}
			else
			{
				m_GDM360_1_Init_Port[nIndex] = m_stTestItem[nIndex].nMeterComPort_1;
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

	m_bFinalResult[nIndex] = FALSE;
	m_bTestEnd[nIndex] = FALSE;
	m_iTimeOut = DEFAULT_TIME;
	CString strEMP;
	CString strStation;
	//CString strSN;
	//CString strPBSN;
	CString strNG;
	CString strTmp;
	m_stTimerRst[nIndex].SetText(L"");
	//m_EDInfo.SetWindowText(L"");
	//m_EDSN[nIndex].GetWindowText(strSN);
	m_EDTester.GetWindowText(strEMP);
	m_EDStation.GetWindowText(strStation);
	if (strStation.IsEmpty())
	{
		m_EDStation.SetFocus();
		PostMessageToUpdateHistory(nIndex, this, L"Station IsEmpty fail!");
		return FALSE;
	}
	if (strEMP.IsEmpty())
	{
		m_EDTester.SetFocus();
		PostMessageToUpdateHistory(nIndex, this, L"Emp IsEmpty fail!");
		return FALSE;
	}
	if (m_strSerialNumber[nIndex].IsEmpty())
	{
		AfxMessageBox(_T("�п�J�Ǹ�"));
		m_EDSN[nIndex].SetFocus();
		return FALSE;
	}
	if (m_strSerialNumber[nIndex].GetLength() < BAR_CODE_LENGTH_MIN)
	{
		CString sOut;

		sOut.Format(_T("%d.�Ǹ�����%d�����T"), nIndex, m_strSerialNumber[nIndex].GetLength());
		AfxMessageBox(sOut);
		m_EDSN[nIndex].SetSel(m_strSerialNumber[nIndex].GetLength());
		return FALSE;
	}

	strAllMES[nIndex].Empty();

	// Check MES command2
	TCHAR* wszAA = NULL;
	BOOL bResult = TRUE;
	size_t newsizew = (m_strSerialNumber[nIndex].GetLength() + 1) * 2;
	wcscpy_s(m_pwchSerialNumber.get(), newsizew, L"");
	wcscpy_s(m_pwchSerialNumber.get(), newsizew, m_strSerialNumber[nIndex]);

	//newsizew = (strPBSN.GetLength() + 1) * 2;
	//wcscpy_s(m_pwchPowerBoardSerialNumber.get(), newsizew, strPBSN);
	if (m_chkGS.GetCheck() == BST_UNCHECKED)
	{
		critical_section.Lock();
		bResult = (m_Mes.CheckSNNO(m_pwchSerialNumber.get(), &wszAA) == ACK_NG);
		critical_section.Unlock();
		if (bResult)
		{
			m_stTimerRst[nIndex].SetText(L"FAIL").SetFontSize(14).SetTextColor(RED).SetFontBold(true);
			strNG.Format(L"%s", wszAA);
			PostMessageToUpdateHistory(nIndex, this, strNG);
			return FALSE;
		}
	}

	//m_strSerialNumber[nIndex] = strSN;
	ClearAllData(nIndex);
	m_EDSN[nIndex].SetWindowText(m_strSerialNumber[nIndex]);
	m_cbAtComPort[nIndex].EnableWindow(FALSE);
	m_cbMeterComPort[nIndex].EnableWindow(FALSE);
	//m_cbMeterComPort[0].EnableWindow(FALSE);
	//m_cbMeterComPort[1].EnableWindow(FALSE);
	m_cbArduinoComPort[nIndex].EnableWindow(FALSE);
	m_cbRadarComPort[nIndex].EnableWindow(FALSE);
	m_EDSN[nIndex].EnableWindow(FALSE);
	//m_butSetCom.EnableWindow(FALSE);
	//m_butAutoDetectComPort.EnableWindow(FALSE);
	m_chkGS.EnableWindow(FALSE);
	m_EDStation.EnableWindow(FALSE);
	m_EDTester.EnableWindow(FALSE);
	//m_menuMain.EnablezMenuItem(ID_FILE_OPENCONFIGFILE, MF_DISABLED);
	//WriteLogFile(nIndex, strStation);
	//WriteLogFile(nIndex, strEMP);
	//WriteLogFile(nIndex, m_strSerialNumber[nIndex]);
	//CheckATPort(this);
	logFile[nIndex].Log(strStation);
	logFile[nIndex].Log(strEMP);
	logFile[nIndex].Log(m_strSerialNumber[nIndex]);

	bResult = SwitchPLC(nIndex); //  need to check here. 
	return bResult;
}

void RadarATPTestDlg::EnablePassAndFailButtons()
{
	//	m_butPass.EnableWindow(TRUE);
	//	m_butPass.SetFocus();
	//	m_butFail.EnableWindow(TRUE);
}

void RadarATPTestDlg::DisablePassAndFailButtons()
{
	//	m_butPass.EnableWindow(FALSE);
	//	m_butFail.EnableWindow(FALSE);
}

void RadarATPTestDlg::EnablePassButtons()
{
	//	m_butPass.EnableWindow(TRUE);
	//	m_butPass.SetFocus();
}

void RadarATPTestDlg::DisablePassButtons()
{
	//	m_butPass.EnableWindow(FALSE);
}

bool RadarATPTestDlg::PrepareImageListForPassAndFail()
{
	bool is_success = true;

	DeleteObject(m_bitmapFail.Detach());
	if (m_bitmapFail.LoadBitmap(IDB_BITMAP_FAIL) == FALSE) {
		is_success = false;
		AfxMessageBox(L"Load \"FAIL\" bitmap fail."); // TODO: using LOG to replace
	}
	DeleteObject(m_bitmapPass.Detach());
	if (m_bitmapPass.LoadBitmap(IDB_BITMAP_PASS) == FALSE) {
		is_success = false;
		AfxMessageBox(L"Load \"PASS\" bitmap fail."); // TODO: using LOG to replace
	}
	if (m_imagelistPassFail.Create(32, 32, ILC_COLOR24, 2, 2) == FALSE) {
		is_success = false;
		AfxMessageBox(L"Create image list fail."); // TODO: using LOG to replace
	}
	if (m_imagelistPassFail.Add(&m_bitmapFail, RGB(0, 0, 0)) == -1) {
		is_success = false;
		AfxMessageBox(L"Add \"FAIL bitmap\" to image list fail."); // TODO: using LOG to replace
	}
	if (m_imagelistPassFail.Add(&m_bitmapPass, RGB(0, 0, 0)) == -1) {
		is_success = false;
		AfxMessageBox(L"Add \"PASS bitmap\" to image list fail."); // TODO: using LOG to replace
	}

	return is_success;
}

void RadarATPTestDlg::PrepareTestItemsListCtrl()//��l��Test Result panel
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
	for (int i = 0; i < 4; i++)
	{
		m_listctrlTestItems[i].SetExtendedStyle(m_listctrlTestItems[0].GetExtendedStyle() | LVS_EX_SUBITEMIMAGES | LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT);
		m_listctrlTestItems[i].InsertColumn(0, L"Item", 0, column_width.iItem);
		m_listctrlTestItems[i].InsertColumn(1, L"Criteria", 0, column_width.iCriteria);
		m_listctrlTestItems[i].InsertColumn(2, L"Value", 0, column_width.iValue);
		m_listctrlTestItems[i].InsertColumn(3, L"Res", 0, column_width.iResult);
		m_listctrlTestItems[i].SetImageList(&m_imagelistPassFail, LVSIL_SMALL);
	}
}
//��ܴ��ն��ة�test panel
bool RadarATPTestDlg::ShowTestItems(int nIndex)
{
	LVITEMW item;
	item.mask = LVIF_TEXT | LVIF_IMAGE;

	if (m_listctrlTestItems[nIndex].DeleteAllItems() == FALSE) {
		return false;
	}

	for (size_t index = 0; index < m_stTestItem[nIndex].vTester.size(); ++index) {
		item.iItem = static_cast<int>(index);
		item.iSubItem = 0;
		item.pszText = m_stTestItem[nIndex].vTester[index].strItem.GetBuffer();
		item.iImage = -1;
		m_listctrlTestItems[nIndex].InsertItem(&item);
	}

	return true;
}

void RadarATPTestDlg::ShowTestResult(int nDutIndex, int nIndex, CString strCriteria, CString strValue, BOOL bResult)
{
	LVITEMW item;
	item.mask = LVIF_TEXT | LVIF_IMAGE;
	item.iImage = -1;
	item.iItem = nIndex;
	item.pszText = nullptr;

	item.iSubItem = 1;
	item.pszText = strCriteria.GetBuffer();
	m_listctrlTestItems[nDutIndex].SetItem(&item);

	item.iSubItem = 2;
	item.pszText = strValue.GetBuffer();
	m_listctrlTestItems[nDutIndex].SetItem(&item);

	item.iSubItem = 3;
	item.iImage = (bResult) ? 1 : 0;
	item.pszText = (bResult) ? L"PASS" : L"FAIL";
	m_listctrlTestItems[nDutIndex].SetItem(&item);
	int nItem = m_listctrlTestItems[nDutIndex].GetTopIndex() + 6;
	CRect rc;
	m_listctrlTestItems[nDutIndex].GetItemRect(nItem, rc, LVIR_BOUNDS);
	CSize sz(0, (nIndex - nItem) * rc.Height());
	m_listctrlTestItems[nDutIndex].Scroll(sz);
}

bool RadarATPTestDlg::InitComPortComboBoxes()
{
	std::vector<CString> com_port_numbers;
	if (!ListAllComPort::GetOnlyPortNumber(com_port_numbers)) {
		return false;
	}
	for (int j = 0; j < 4; j++) {
		// Delete all items 
		for (int i = m_cbAtComPort[j].GetCount() - 1; i >= 0; i--)
		{
			m_cbAtComPort[j].DeleteString(i);
		}
		for (int i = m_cbMeterComPort[j].GetCount() - 1; i >= 0; i--)
		{
			m_cbMeterComPort[j].DeleteString(i);
		}
		for (int i = m_cbArduinoComPort[j].GetCount() - 1; i >= 0; i--)
		{
			m_cbArduinoComPort[j].DeleteString(i);
		}
		for (int i = m_cbRadarComPort[j].GetCount() - 1; i >= 0; i--)
		{
			m_cbRadarComPort[j].DeleteString(i);
		}

		/*for (int i = m_cbESPComPort[j].GetCount() - 1; i >= 0; i--)
		{
			m_cbESPComPort[j].DeleteString(i);
		}*/

		// Fill combo boxes
		m_cbAtComPort[j].AddString(L"0");
		m_cbMeterComPort[j].AddString(L"0");
		m_cbArduinoComPort[j].AddString(L"0");
		m_cbRadarComPort[j].AddString(L"0");
		//m_cbESPComPort[j].AddString(L"0");
		for (const auto& it : com_port_numbers) {
			m_cbAtComPort[j].AddString(it);
			m_cbMeterComPort[j].AddString(it);
			m_cbArduinoComPort[j].AddString(it);
			m_cbRadarComPort[j].AddString(it);
			//m_cbESPComPort[j].AddString(it);
		}
	}
	return true;
}

bool RadarATPTestDlg::InitXMLComboBoxes()
{
	m_cbXML.AddString(L"SA_RADAR");
	m_cbXML.AddString(L"SA_ECU");
	m_cbXML.AddString(L"FA_RADAR");
	m_cbXML.AddString(L"FA_ECU");
	m_cbXML.AddString(L"RADAR_ALL");
	return true;
}

//��combobox���o�Ucomport���Ʀr
void RadarATPTestDlg::SettingComPort(int& nComPort, CComboBox& cbComPort)
{
	CString strComPort;
	strComPort.Format(L"%d", nComPort);
	int nIndex = cbComPort.FindString(-1, strComPort);
	if (nIndex != CB_ERR) {
		cbComPort.SetCurSel(nIndex);
	}
	else {
		nComPort = 0;
		cbComPort.SetCurSel(0);
	}
}

void RadarATPTestDlg::SetXMLCombo(CString strXML, CComboBox& cbXML)
{
	CString strName;
	strName = strXML;
	CString strFileFullPath;
	TCHAR NPath[MAX_PATH + 10] = L"";
	int length1, length2;
	GetCurrentDirectory(MAX_PATH, NPath);
	strFileFullPath.Format(L"%s\\XML", NPath);
	strFileFullPath = strFileFullPath + L"\\";
	int nFindToken = strName.Find(strFileFullPath);
	if (nFindToken == 0)
	{
		length1 = strFileFullPath.GetLength();
		length2 = strName.GetLength();
		//strName = strName.TrimLeft(strFileFullPath);
		strName = strName.Right(length2 - length1);
		//UpdateHistory(L"******" + strName);
		if (strName.Right(4).CompareNoCase(L".xml") == 0)
			strName = strName.TrimRight(L".xml");
	}
	int nIndex = cbXML.FindString(-1, strName);
	if (nIndex != CB_ERR) {
		cbXML.SetCurSel(nIndex);
	}
	else {
		cbXML.SetCurSel(-1);
	}
}

bool RadarATPTestDlg::GetComPortCurrentSelectionString(const CComboBox& cbComboBox, CString* pstrCurrentSeletionString)
{
	const int knCurrentSeletion = cbComboBox.GetCurSel();
	if (knCurrentSeletion == CB_ERR) {
		return false;
	}

	cbComboBox.GetLBText(knCurrentSeletion, *pstrCurrentSeletionString);
	return true;
}

bool RadarATPTestDlg::EnterATPMode(int nIndex)
{
	bool bResult;
	CString command, sOut, atpMode;
	// need to enter ATP testMode first. 
	for (int i = 0; i < TEST_TIMES; i++) {// command to ECU first
		sOut.Format(L"Enter ATP mode %s", m_stTestItem[nIndex].testMode);
		PostMessageToUpdateHistory(nIndex, this, sOut);
		command.Format(L"%s%s", ENTER_ATP_MODE, atpTestingModes[m_stTestItem[nIndex].testMode]);
		//bResult = m_AtQuery[nIndex].GetLedTestPattern(sOut, strLed);
		bResult = m_AtQuery[nIndex].CommandToECU(atpMode, command, ENTER_ATP_MODE_RESPONSE);
		if (bResult) {
			if (atpMode == atpTestingModes[m_stTestItem[nIndex].testMode]) break;
		}
		else {
			sOut.Format(L"ENTER ATP MODE FAILED");
			PostMessageToUpdateHistory(nIndex, this, sOut);
		}
	}
	return  bResult;
}

BOOL RadarATPTestDlg::CheckECUPowerOn(int nIndex)
{
		CString strResult;
		for (int i = 0; i < 3; i++) {
			bool bResult = m_AtQuery[nIndex].CommandToECU(strResult, ECU_FW_CHECK_CMD, ECU_FW_CHECK_RESPONSE);
			if (strResult) return true;
			else {
				Sleep(1000);
				for (int j = 0; j < 3;j++) {
					if (m_PLC[nIndex].ArduinoCmd(REQ_ECU_ON, REQ_ECU_ON_OK)) {
						break;
					}
				}
			}
		}
		return false;
}

BOOL RadarATPTestDlg::CheckTIFlashCOMBATFile(int nIndex, int iCOM_No, CString csFWDirectory)
{
	int iReturn_Value = 0;
	CString CsFileName;

	CFileException file_exception;
	CsFileName = csFWDirectory + L"TI_Flash.bat";
	if (!m_file_TI_Com.Open(CsFileName, CFile::modeRead | CFile::shareExclusive | CFile::modeNoTruncate, &file_exception))
	{
		CString strErrorMessage;
		strErrorMessage.Format(L"TI_Flash.bat file Not exist", CsFileName, file_exception.m_cause);
		AfxMessageBox(strErrorMessage);
		m_file_TI_Com.Close();
		return FALSE;
	}
	m_file_TI_Com.Close();
	CsFileName.Format(L"flash_COM%d.bat", iCOM_No);
	CsFileName = csFWDirectory + CsFileName;
	if (!m_file_TI_Com.Open(CsFileName, CFile::modeRead | CFile::shareExclusive | CFile::modeNoTruncate, &file_exception))
	{
		CString strErrorMessage;
		strErrorMessage.Format(L"Open TI Flash file [%s] fail: [%d]", CsFileName, file_exception.m_cause);
		AfxMessageBox(strErrorMessage);
		m_file_TI_Com.Close();
		return FALSE;
	}
	m_file_TI_Com.Close();
	CsFileName.Format(L"TI_COM%d.txt", iCOM_No);
	CsFileName = csFWDirectory + CsFileName;
	if (!m_file_TI_Com.Open(CsFileName, CFile::modeRead | CFile::shareExclusive | CFile::modeNoTruncate, &file_exception))
	{
		CString strErrorMessage;
		strErrorMessage.Format(L"Open TI Flash file [%s] fail: [%d]", CsFileName, file_exception.m_cause);
		AfxMessageBox(strErrorMessage);
		m_file_TI_Com.Close();
		return FALSE;
	}
	m_file_TI_Com.Close();
	return TRUE;
}


void RadarATPTestDlg::OnEnChangeEdSerialNumber()
{
	CString strSerialNumber;
	m_EDSN[0].GetWindowText(strSerialNumber);

	if (m_EDSN[0].GetWindowTextLength() == m_stTestItem[0].nSerialNumberLength &&
		strSerialNumber != m_strSerialNumber[0])
	{
		if (IsFA_UITest() == TRUE || IsOSDLTest() == TRUE)
		{
			m_butStart.SetFocus();
		}
		else // IsFA_AUTOTest() 
		{
			m_EDSN[1].SetFocus();
			CString strSerialNumber1;
			m_EDSN[1].GetWindowText(strSerialNumber1);
			m_EDSN[1].SetSel(0, strSerialNumber1.GetLength());
		}
		return;
	}
}

void RadarATPTestDlg::OnEnChangeEdSerialNumber2()
{
	CString strSerialNumber;
	m_EDSN[1].GetWindowText(strSerialNumber);

	if (m_EDSN[1].GetWindowTextLength() == m_stTestItem[1].nSerialNumberLength &&
		strSerialNumber != m_strSerialNumber[1]) {
		m_EDSN[2].SetFocus();
		CString strSerialNumber2;
		m_EDSN[2].GetWindowText(strSerialNumber2);
		m_EDSN[2].SetSel(0, strSerialNumber2.GetLength());
		return;
	}
}
void RadarATPTestDlg::OnEnChangeEdSerialNumber3()
{

	CString strSerialNumber;
	m_EDSN[2].GetWindowText(strSerialNumber);

	if (m_EDSN[2].GetWindowTextLength() == m_stTestItem[2].nSerialNumberLength &&
		strSerialNumber != m_strSerialNumber[2]) {
		m_EDSN[3].SetFocus();
		CString strSerialNumber3;
		m_EDSN[3].GetWindowText(strSerialNumber3);
		m_EDSN[3].SetSel(0, strSerialNumber3.GetLength());
		return;
	}
}

void RadarATPTestDlg::OnEnChangeEdSerialNumber4()
{
	CString strSerialNumber;
	m_EDSN[3].GetWindowText(strSerialNumber);

	if (m_EDSN[3].GetWindowTextLength() == m_stTestItem[3].nSerialNumberLength &&
		strSerialNumber != m_strSerialNumber[3]) {
		m_butStart.SetFocus();
		return;
	}
}
/*
void RadarATPTestDlg::OnBnClickedButtonAutoDetectComPort()
{
	UpdateHistory(0, L"Auto setting COM port start.");

	InitComPortComboBoxes();

	std::vector<CString> com_port_numbers;
	if (!ListAllComPort::GetOnlyPortNumber(com_port_numbers)) {
		return;
	}

	RadarAtComPortDetector at_com_port_detector;
	RadarGdm360ComPortDetector gdm360_com_port_detector;
	RadarPlcComPortDetector plc_com_port_detector;

	for (const auto& com_port : com_port_numbers) {
		if (at_com_port_detector.IsComPortMatched(com_port)) {
			m_stTestItem[0].nATComPort = _ttoi(com_port);
			SettingComPort(m_stTestItem[0].nATComPort, m_cbAtComPort[0]);
		}
#define GDM360_AUTO_DETECT 0
#if GDM360_AUTO_DETECT
		else if (gdm360_com_port_detector.IsComPortMatched(com_port)) {
			m_stTestItem.nMeterComPort_1 = _ttoi(com_port);
			SettingComPort(m_stTestItem.nMeterComPort_1, m_cbMeterComPort);
			m_GDM360_1_ActiveCurrent.Exit();
			if (m_GDM360_1_ActiveCurrent.Init(m_stTestItem.nMeterComPort_1) == FALSE) {
				AfxMessageBox(L"Open GDM360 1 fail!");
			}
		}
#endif
		else if (plc_com_port_detector.IsComPortMatched(com_port)) {
			m_stTestItem[0].nPLCComPort = _ttoi(com_port);
			SettingComPort(m_stTestItem[0].nPLCComPort, m_cbArduinoComPort[0]);
			m_PLC[0].Exit();
			if (m_PLC[0].Init(m_stTestItem[0].nPLCComPort) == FALSE)
			{
				//UpdateHistory(0, L"PLC COM port fail.");
				UpdateHistory(0, L"Arduino COM port fail.");
			}
		}
	}

	UpdateHistory(0, L"Auto setting COM port finish.");
}
*/
/*void RadarATPTestDlg::OnBnClickedButtonPass()
{
	(this->*m_OnPassButtonClicked)();
}

void RadarATPTestDlg::OnBnClickedButtonFail()
{
	(this->*m_OnFailButtonClicked)();
}*/


void RadarATPTestDlg::LoadUISettings()
{
	TCHAR   szWModelText[MAX_PATH] = { 0 };
	CString strTmp;

	GetPrivateProfileString(_T("COMMON"), _T("Station"), _T(""), szWModelText, MAX_PATH, strSettingIniPath);
	if (0 != wcscmp(_T(""), szWModelText))
	{
		strTmp.Format(_T("%s"), szWModelText);
		m_EDStation.SetWindowText(strTmp);
	}
	else
	{
		m_EDStation.SetFocus();
		return;
	}
	GetPrivateProfileString(_T("COMMON"), _T("Tester"), _T(""), szWModelText, MAX_PATH, strSettingIniPath);
	if (0 != wcscmp(_T(""), szWModelText))
	{
		strTmp.Format(_T("%s"), szWModelText);
		m_EDTester.SetWindowText(strTmp);
	}
	else
	{
		m_EDTester.SetFocus();
		return;
	}
	m_EDTester.SetFocus();
}

void RadarATPTestDlg::SaveUISettings()
{
	CString strTmp;

	m_EDStation.GetWindowText(strTmp);
	if (!strTmp.IsEmpty())
	{
		WritePrivateProfileString(_T("COMMON"), _T("Station"), strTmp, strSettingIniPath);
	}
	m_EDTester.GetWindowText(strTmp);
	if (!strTmp.IsEmpty())
	{
		//WritePrivateProfileString(_T("COMMON"), _T("Tester"), _T(""), strSettingIniPath);
		WritePrivateProfileString(_T("COMMON"), _T("Tester"), strTmp, strSettingIniPath);
	}
}

void RadarATPTestDlg::LoadPortSettings(int nIndex)
{
	TCHAR   szWModelText[MAX_PATH] = { 0 };
	CString strTmp, strAT, strMeter, strPlc, sRadar, strESP;
	strAT.Format(L"AT_COM_PORT_%d", nIndex);
	strMeter.Format(L"METER_1_COM_PORT_%d", nIndex);
	strPlc.Format(L"PLC_COM_PORT_%d", nIndex);
	sRadar.Format(L"RADAR_COM_PORT_%d", nIndex);
	//strESP.Format(L"ESP_COM_PORT_%d", nIndex);

	GetPrivateProfileString(_T("COMMON"), strAT, _T(""), szWModelText, MAX_PATH, strSettingIniPath);
	if (0 != wcscmp(_T(""), szWModelText))
	{
		strTmp.Format(_T("%s"), szWModelText);
		m_stTestItem[nIndex].nATComPort = _ttoi(strTmp);
	}
	GetPrivateProfileString(_T("COMMON"), strMeter, _T(""), szWModelText, MAX_PATH, strSettingIniPath);
	if (0 != wcscmp(_T(""), szWModelText))
	{
		strTmp.Format(_T("%s"), szWModelText);
		m_stTestItem[nIndex].nMeterComPort_1 = _ttoi(strTmp);
	}
	GetPrivateProfileString(_T("COMMON"), strPlc, _T(""), szWModelText, MAX_PATH, strSettingIniPath);
	if (0 != wcscmp(_T(""), szWModelText))
	{
		strTmp.Format(_T("%s"), szWModelText);
		m_stTestItem[nIndex].nPLCComPort = _ttoi(strTmp);
	}
	GetPrivateProfileString(_T("COMMON"), sRadar, _T(""), szWModelText, MAX_PATH, strSettingIniPath);
	if (0 != wcscmp(_T(""), szWModelText))
	{
		strTmp.Format(_T("%s"), szWModelText);
		m_stTestItem[nIndex].nRadarComPort = _ttoi(strTmp);
	}


	/*GetPrivateProfileString(_T("COMMON"), strESP, _T(""), szWModelText, MAX_PATH, strSettingIniPath);
	if (0 != wcscmp(_T(""), szWModelText))
	{
		strTmp.Format(_T("%s"), szWModelText);
		m_stTestItem[nIndex].nEspComPort = _ttoi(strTmp);
	}*/
}



void RadarATPTestDlg::SavePortSettings(int nIndex)
{
	//�ssetting.ini
	/*[COMMON]
	Station = 11_SA_FT01
		Tester = 0520
		AT_COM_PORT_0 = 0
		AT_COM_PORT_1 = 0
		AT_COM_PORT_2 = 0
		AT_COM_PORT_3 = 0
		METER_1_COM_PORT_0 = 0
		METER_1_COM_PORT_1 = 0
		METER_1_COM_PORT_2 = 0
		METER_1_COM_PORT_3 = 0
		PLC_COM_PORT_0 = 0
		PLC_COM_PORT_1 = 0
		PLC_COM_PORT_2 = 0
		PLC_COM_PORT_3 = 0
		XML = .\XML\RADAR_ALL.xml
		[REPEAT_SYSTEM]
	Repeat = 0
		Reboot = 0*/

	CString strTmp, strAT, strMeter, strPlc, sRadar, strESP32;
	strAT.Format(L"AT_COM_PORT_%d", nIndex);//��ECU port AT_COM_PORT_nIndex��strAT
	strMeter.Format(L"METER_1_COM_PORT_%d", nIndex);//��q�y�p port METER_1_COM_PORT_nIndex��strMeter
	strPlc.Format(L"PLC_COM_PORT_%d", nIndex); // ��ARduino port PLC_COM_PORT_nIndex��strPlc
	sRadar.Format(L"RADAR_COM_PORT_%d", nIndex); // ��ARduino port PLC_COM_PORT_nIndex��strPlc
	strESP32.Format(L"ESP_COM_PORT_%d", nIndex); // ��ARduino port PLC_COM_PORT_nIndex��strPlc

	strTmp.Format(_T("%d"), m_stTestItem[nIndex].nATComPort);//��ECU port m_stTestItem[nIndex].nATComPort ��strTmp
	WritePrivateProfileString(_T("COMMON"), strAT, strTmp, strSettingIniPath);//Write AT_COM_PORT_nIndex = m_stTestItem[nIndex].nATComPort��setting.ini[COMMON]�B
	strTmp.Format(_T("%d"), m_stTestItem[nIndex].nMeterComPort_1); //��q�y�p m_stTestItem[nIndex].nMeterComPort_1 ��strTmp
	WritePrivateProfileString(_T("COMMON"), strMeter, strTmp, strSettingIniPath);//Write METER_1_COM_PORT_nIndex = m_stTestItem[nIndex].nMeterComport_1 ��setting.ini[COMMON]�B
	strTmp.Format(_T("%d"), m_stTestItem[nIndex].nPLCComPort);//��Arduino port m_stTestItem[nIndex].nPLCComPort ��strTmp
	WritePrivateProfileString(_T("COMMON"), strPlc, strTmp, strSettingIniPath);//Write PLC_COM_PORT_nIndex = m_stTestItem[nIndex].nPLCComPort ��setting.ini[COMMON]�B
	strTmp.Format(_T("%d"), m_stTestItem[nIndex].nRadarComPort);//��Radar port m_stTestItem[nIndex].nRadarComPort ��strTmp
	WritePrivateProfileString(_T("COMMON"), sRadar, strTmp, strSettingIniPath);//Write RADAR_COM_PORT_nIndex = m_stTestItem[nIndex].nRadarComPort ��setting.ini[COMMON]�B
	//strTmp.Format(_T("%d"), m_stTestItem[nIndex].nEspComPort);//��Radar port m_stTestItem[nIndex].nRadarComPort ��strTmp
	//WritePrivateProfileString(_T("COMMON"), strESP32, strTmp, strSettingIniPath);//Write RADAR_COM_PORT_nIndex = m_stTestItem[nIndex].nRadarComPort ��setting.ini[COMMON]�B

}

void RadarATPTestDlg::ShowXMLPath(void)
{
	m_strAtpTitle.Format(L"%s  %s config set:[%s] config file path:[%s]", ATP_NAME, ATP_VER, m_stTestItem[0].strLine, g_strXMLFilePath);
	SetWindowText(m_strAtpTitle);
}

void RadarATPTestDlg::OnCbnSelchangeComboAtCom()
{
	CString strCurrentSeletion;
	m_stTestItem[0].nATComPort = (GetComPortCurrentSelectionString(m_cbAtComPort[0], &strCurrentSeletion)) ? _ttoi(strCurrentSeletion) : 0;
	SettingComPort(m_stTestItem[0].nATComPort, m_cbAtComPort[0]);
}

void RadarATPTestDlg::OnCbnSelchangeComboAtCom2()
{
	CString strCurrentSeletion;
	m_stTestItem[1].nATComPort = (GetComPortCurrentSelectionString(m_cbAtComPort[1], &strCurrentSeletion)) ? _ttoi(strCurrentSeletion) : 0;
	SettingComPort(m_stTestItem[1].nATComPort, m_cbAtComPort[1]);
}

void RadarATPTestDlg::OnCbnSelchangeComboAtCom3()
{
	CString strCurrentSeletion;
	m_stTestItem[2].nATComPort = (GetComPortCurrentSelectionString(m_cbAtComPort[2], &strCurrentSeletion)) ? _ttoi(strCurrentSeletion) : 0;
	SettingComPort(m_stTestItem[2].nATComPort, m_cbAtComPort[2]);
}

void RadarATPTestDlg::OnCbnSelchangeComboAtCom4()
{
	CString strCurrentSeletion;
	m_stTestItem[3].nATComPort = (GetComPortCurrentSelectionString(m_cbAtComPort[3], &strCurrentSeletion)) ? _ttoi(strCurrentSeletion) : 0;
	SettingComPort(m_stTestItem[3].nATComPort, m_cbAtComPort[3]);
}

void RadarATPTestDlg::OnCbnSelchangeComboXML()
{
	CString strCurrentSeletion;
	if (GetComPortCurrentSelectionString(m_cbXML, &strCurrentSeletion))
	{
		TRACE(L"GetComPortCurrentSelectionString(m_cbXML, &strCurrentSeletion) fail!");
	}
	CString strFileFullPath;
	TCHAR NPath[MAX_PATH + 10] = L"";
	GetCurrentDirectory(MAX_PATH, NPath);
	strFileFullPath.Format(L"%s\\XML", NPath);
	strFileFullPath = strFileFullPath + L"\\" + strCurrentSeletion + L".xml";
	DoOpenConfig(strFileFullPath);
}

void RadarATPTestDlg::OnCbnSelchangeComboMeterCom()
{
	CString strCurrentSeletion;
	m_stTestItem[0].nMeterComPort_1 = (GetComPortCurrentSelectionString(m_cbMeterComPort[0], &strCurrentSeletion)) ? _ttoi(strCurrentSeletion) : 0;
	SettingComPort(m_stTestItem[0].nMeterComPort_1, m_cbMeterComPort[0]);
}

void RadarATPTestDlg::OnCbnSelchangeComboMeterCom2()
{
	CString strCurrentSeletion;
	m_stTestItem[1].nMeterComPort_1 = (GetComPortCurrentSelectionString(m_cbMeterComPort[1], &strCurrentSeletion)) ? _ttoi(strCurrentSeletion) : 0;
	SettingComPort(m_stTestItem[1].nMeterComPort_1, m_cbMeterComPort[1]);
}

void RadarATPTestDlg::OnCbnSelchangeComboMeterCom3()
{
	CString strCurrentSeletion;
	m_stTestItem[2].nMeterComPort_1 = (GetComPortCurrentSelectionString(m_cbMeterComPort[2], &strCurrentSeletion)) ? _ttoi(strCurrentSeletion) : 0;
	SettingComPort(m_stTestItem[2].nMeterComPort_1, m_cbMeterComPort[2]);
}

void RadarATPTestDlg::OnCbnSelchangeComboMeterCom4()
{
	CString strCurrentSeletion;
	m_stTestItem[3].nMeterComPort_1 = (GetComPortCurrentSelectionString(m_cbMeterComPort[3], &strCurrentSeletion)) ? _ttoi(strCurrentSeletion) : 0;
	SettingComPort(m_stTestItem[3].nMeterComPort_1, m_cbMeterComPort[3]);
}

void RadarATPTestDlg::OnCbnSelchangeComboRadarCom1()
{
	CString strCurrentSeletion;
	m_stTestItem[0].nRadarComPort = (GetComPortCurrentSelectionString(m_cbRadarComPort[0], &strCurrentSeletion)) ? _ttoi(strCurrentSeletion) : 0;
	SettingComPort(m_stTestItem[0].nRadarComPort, m_cbRadarComPort[0]);
}

void RadarATPTestDlg::OnCbnSelchangeComboRadarCom2()
{
	CString strCurrentSeletion;
	m_stTestItem[1].nRadarComPort = (GetComPortCurrentSelectionString(m_cbRadarComPort[1], &strCurrentSeletion)) ? _ttoi(strCurrentSeletion) : 0;
	SettingComPort(m_stTestItem[1].nRadarComPort, m_cbRadarComPort[1]);
}

void RadarATPTestDlg::OnCbnSelchangeComboRadarCom3()
{
	CString strCurrentSeletion;
	m_stTestItem[2].nRadarComPort = (GetComPortCurrentSelectionString(m_cbRadarComPort[2], &strCurrentSeletion)) ? _ttoi(strCurrentSeletion) : 0;
	SettingComPort(m_stTestItem[2].nRadarComPort, m_cbRadarComPort[2]);
}

void RadarATPTestDlg::OnCbnSelchangeComboRadarCom4()
{
	CString strCurrentSeletion;
	m_stTestItem[3].nRadarComPort = (GetComPortCurrentSelectionString(m_cbRadarComPort[3], &strCurrentSeletion)) ? _ttoi(strCurrentSeletion) : 0;
	SettingComPort(m_stTestItem[3].nRadarComPort, m_cbRadarComPort[3]);
}

void RadarATPTestDlg::OnCbnSelchangeComboArduinoCom()
{
	CString strCurrentSeletion;
	m_stTestItem[0].nPLCComPort = (GetComPortCurrentSelectionString(m_cbArduinoComPort[0], &strCurrentSeletion)) ? _ttoi(strCurrentSeletion) : 0;
	SettingComPort(m_stTestItem[0].nPLCComPort, m_cbArduinoComPort[0]);
}

void RadarATPTestDlg::OnCbnSelchangeComboArduinoCom2()
{
	CString strCurrentSeletion;
	m_stTestItem[1].nPLCComPort = (GetComPortCurrentSelectionString(m_cbArduinoComPort[1], &strCurrentSeletion)) ? _ttoi(strCurrentSeletion) : 0;
	SettingComPort(m_stTestItem[1].nPLCComPort, m_cbArduinoComPort[1]);
}

void RadarATPTestDlg::OnCbnSelchangeComboArduinoCom3()
{
	CString strCurrentSeletion;
	m_stTestItem[2].nPLCComPort = (GetComPortCurrentSelectionString(m_cbArduinoComPort[2], &strCurrentSeletion)) ? _ttoi(strCurrentSeletion) : 0;
	SettingComPort(m_stTestItem[2].nPLCComPort, m_cbArduinoComPort[2]);
}

void RadarATPTestDlg::OnCbnSelchangeComboArduinoCom4()
{
	CString strCurrentSeletion;
	m_stTestItem[3].nPLCComPort = (GetComPortCurrentSelectionString(m_cbArduinoComPort[3], &strCurrentSeletion)) ? _ttoi(strCurrentSeletion) : 0;
	SettingComPort(m_stTestItem[3].nPLCComPort, m_cbArduinoComPort[3]);
}



void RadarATPTestDlg::OnBnClickedButtonSetCom()
{
	auto GetCurrentSeletionString = [](const CComboBox& cbComboBox, CString* pstrCurrentSeletionString) -> bool {
		const int knCurrentSeletion = cbComboBox.GetCurSel();
		if (knCurrentSeletion == CB_ERR) {
			return false;
		}

		cbComboBox.GetLBText(knCurrentSeletion, *pstrCurrentSeletionString);

		return true;
	};

	CString strCurrentSeletion;
	for (int i = 0; i < 4; i++)
	{
		m_stTestItem[i].nATComPort = (GetCurrentSeletionString(m_cbAtComPort[i], &strCurrentSeletion)) ? _ttoi(strCurrentSeletion) : 0;
		SettingComPort(m_stTestItem[i].nATComPort, m_cbAtComPort[i]);

		m_stTestItem[i].nMeterComPort_1 = (GetCurrentSeletionString(m_cbMeterComPort[i], &strCurrentSeletion)) ? _ttoi(strCurrentSeletion) : 0;
		SettingComPort(m_stTestItem[i].nMeterComPort_1, m_cbMeterComPort[i]);

		m_stTestItem[i].nPLCComPort = (GetCurrentSeletionString(m_cbArduinoComPort[i], &strCurrentSeletion)) ? _ttoi(strCurrentSeletion) : 0;
		SettingComPort(m_stTestItem[i].nPLCComPort, m_cbArduinoComPort[i]);

		//m_stTestItem[i].nEspComPort = (GetCurrentSeletionString(m_cbESPComPort[i], &strCurrentSeletion)) ? _ttoi(strCurrentSeletion) : 0;
		//SettingComPort(m_stTestItem[i].nEspComPort, m_cbESPComPort[i]);
	}
}



void RadarATPTestDlg::OnMenuClickedOpenConfig()
{
	CFileDialog fdFilePicker(TRUE, L"xml");
	if (fdFilePicker.DoModal() == IDCANCEL) {
		return;
	}

	CString strFileFullPath = fdFilePicker.GetPathName();
	DoOpenConfig(strFileFullPath);
}

void RadarATPTestDlg::DoOpenConfig(CString strFileFullPath)
{
	if (!ReadConfigFile(strFileFullPath)) {
		AfxMessageBox(L"Read config file fail.");
		return;
	}

	g_strXMLFilePath = strFileFullPath;
	WritePrivateProfileString(_T("COMMON"), _T("XML"), g_strXMLFilePath, strSettingIniPath);
	SetXMLCombo(g_strXMLFilePath, m_cbXML);
	ShowXMLPath();
	for (int i = 0; i < 4; i++)
	{
		ShowTestItems(i);
	}
	if (IsFA_UITest() == TRUE || IsOSDLTest() == TRUE)
	{
		m_EDSN[1].ShowWindow(SW_HIDE);
		m_EDSN[2].ShowWindow(SW_HIDE);
		m_EDSN[3].ShowWindow(SW_HIDE);
		m_stSN[1].ShowWindow(SW_HIDE);
		m_stSN[2].ShowWindow(SW_HIDE);
		m_stSN[3].ShowWindow(SW_HIDE);
		m_cbMeterComPort[0].ShowWindow(SW_SHOW);
		m_cbMeterComPort[1].ShowWindow(SW_SHOW);
	}
	else // IsFA_AUTOTest() 
	{
		m_EDSN[1].ShowWindow(SW_SHOW);
		m_EDSN[2].ShowWindow(SW_SHOW);
		m_EDSN[3].ShowWindow(SW_SHOW);
		m_stSN[1].ShowWindow(SW_SHOW);
		m_stSN[2].ShowWindow(SW_SHOW);
		m_stSN[3].ShowWindow(SW_SHOW);
		//m_cbMeterComPort[0].ShowWindow(SW_HIDE);
		//m_cbMeterComPort[1].ShowWindow(SW_HIDE);
		m_stTestItem[0].nMeterComPort_1 = 0;
		m_stTestItem[1].nMeterComPort_1 = 0;
	}

	if (!InitComPortComboBoxes()) {
		AfxMessageBox(L"Scan and list all COM port fail. Please check this PC.");
		return;
	}

	for (int i = 0; i < 4; i++)
	{
		LoadPortSettings(i);
		SettingComPort(m_stTestItem[i].nATComPort, m_cbAtComPort[i]);
		SettingComPort(m_stTestItem[i].nMeterComPort_1, m_cbMeterComPort[i]);
		SettingComPort(m_stTestItem[i].nPLCComPort, m_cbArduinoComPort[i]);
		SettingComPort(m_stTestItem[i].nRadarComPort, m_cbRadarComPort[i]);
		//SettingComPort(m_stTestItem[i].nEspComPort, m_cbESPComPort[i]);
	}
}

void RadarATPTestDlg::OnMenuClickedExit()
{
	OnCancel();
}

UINT ThreadDoRepeatTest(LPVOID lParam)
{
	CString sss;
	int iii = 1;
	RadarATPTestDlg* pMain = (RadarATPTestDlg*)lParam;
	while (g_iRepeatCounter > 0)
	{
		if (g_iTestingFlag == 0)
		{
			pMain->m_EDSN[0].SetWindowText(L"11111111111111");
			pMain->m_EDSN[1].SetWindowText(L"22222222222222");
			pMain->m_EDSN[2].SetWindowText(L"33333333333333");
			pMain->m_EDSN[3].SetWindowText(L"44444444444444");
			if (g_iRepeatReboot > 0)
			{
				//pMain->m_AtQuery[0].SystemReset();
			}

			pMain->OnBnClickedButtonStart();
			g_iRepeatCounter--;
			iii++;
			sss.Format(L"Repeat Test [%d] pass:%d", iii, g_iPassTimes);
			pMain->PostMessageToUpdateOpTip(pMain, sss);
		}
		Sleep(1000);
	}
	while (g_iTestingFlag != 0)
	{
		Sleep(1000);
	}
	g_iRepeatStart = 0;
	g_iRepeatCounter = g_iRepeatTimes;
	sss.Empty();
	pMain->PostMessageToUpdateOpTip(pMain, sss);
	sss.Format(L"Repeat Test  is done!\ntotal test = %d\ntotal pass = %d\ntotal fail = %d", iii, g_iPassTimes, iii - g_iPassTimes);
	g_iPassTimes = 0;
	AfxMessageBox(sss);
	return 0;
}

void RadarATPTestDlg::RepeatTestInit(void)
{
	g_iRepeatTimes = GetPrivateProfileInt(_T("REPEAT_SYSTEM"), _T("Repeat"), 0, strSettingIniPath);
	g_iRepeatReboot = GetPrivateProfileInt(_T("REPEAT_SYSTEM"), _T("Reboot"), 0, strSettingIniPath);
	g_iRepeatCounter = g_iRepeatTimes;
	g_iRepeatStart = 0;
	g_iPassTimes = 0;
	if (g_iRepeatTimes > 0)
	{
		CString sss;
		sss.Format(L"Repeat Test [total=%d]", g_iRepeatTimes);
		PostMessageToUpdateOpTip(this, sss);
	}
}

/*void RadarATPTestDlg::RepeatTestStart(void)
{
	g_iTestingFlag = 1;
	if (g_iRepeatCounter > 0 && g_iRepeatStart == 0)
	{
		g_iRepeatCounter--;
		g_iRepeatStart = 1;
		m_chkGS.SetCheck(BST_CHECKED);
		m_EDSN[0].SetWindowText(L"11111111111111");
		m_EDSN[1].SetWindowText(L"22222222222222");
		m_EDSN[2].SetWindowText(L"33333333333333");
		m_EDSN[3].SetWindowText(L"44444444444444");
		CString sss;
		sss.Format(L"Repeat Test [1]");
		PostMessageToUpdateOpTip(this, sss);
		AfxBeginThread(ThreadDoRepeatTest, this);
	}
}*/

void RadarATPTestDlg::RepeatTestEnd(BOOL p_result)
{
	g_iTestingFlag = 0;
	if (p_result)
	{
		g_iPassTimes++;
	}
}

void RadarATPTestDlg::RepeatTestBreak(void)
{
	g_iTestingFlag = 0;
	g_iRepeatCounter = 0;
}



void RadarATPTestDlg::OnBnClickedButton2()
{
	// TODO: Add your control notification handler code here
	//m_butCheck.EnableWindow(FALSE);
	g_bCheckDone = TRUE;
	m_butCheck.EnableWindow(FALSE);
}

LRESULT RadarATPTestDlg::OnDeviceChange(WPARAM wparam, LPARAM lparam)
{
	CString logstr;
	if (DBT_DEVICEARRIVAL == wparam || DBT_DEVICEREMOVECOMPLETE == wparam)
	{
		PDEV_BROADCAST_HDR pHdr = (PDEV_BROADCAST_HDR)lparam;
		PDEV_BROADCAST_DEVICEINTERFACE pDevInf;
		PDEV_BROADCAST_HANDLE pDevHnd;
		PDEV_BROADCAST_OEM pDevOem;
		PDEV_BROADCAST_PORT pDevPort;

		switch (pHdr->dbch_devicetype)
		{
		case DBT_DEVTYP_DEVICEINTERFACE:
			pDevInf = (PDEV_BROADCAST_DEVICEINTERFACE)pHdr;
			//UpdateDevice(pDevInf, wparam);
			break;

		case DBT_DEVTYP_HANDLE:
			pDevHnd = (PDEV_BROADCAST_HANDLE)pHdr;
			break;

		case DBT_DEVTYP_OEM:
			pDevOem = (PDEV_BROADCAST_OEM)pHdr;
			break;

		case DBT_DEVTYP_PORT:
			pDevPort = (PDEV_BROADCAST_PORT)pHdr;
			break;
		}
	}
	return 0;
}
/*
BOOL RadarATPTestDlg::FindDeviceDriverName(int nIndex)
{
#define DELETE_DIR_NUM 4
	BOOL bResult = FALSE;
	CString strCommand;
	CString logstr;
	char cCommand[1024];
	for (int nFileIndex = 0; nFileIndex < DELETE_DIR_NUM; ++nFileIndex)
	{
		strCommand.Format(L"dir %s%s", m_strRegDriverName[nFileIndex], m_strSerialNumber[nIndex]);//vFilePathDest[nFileIndex]
		memset(cCommand, '\0', 1024);
		sprintf(cCommand, "%ws", strCommand.GetBuffer());
		if (system(cCommand) != 0)
		{
			continue;
		}
		else
		{
			m_stTestItem[nIndex].strDriveName = m_strRegDriverName[nFileIndex];
			logstr.Format(L"strDriveName %s", m_strRegDriverName[nFileIndex]);
			UpdateHistory(nIndex, logstr);
			bResult = TRUE;
			break;
		}
	}
	return bResult;
}
*/
BOOL RadarATPTestDlg::ResetArduino(int nIndex)
{
	CString sOut;
	BOOL bResult = TRUE;
	/*if (m_PLC[nIndex].ArduinoCmd(REQ_RESET, REQ_RESET_OK) == FALSE)
	{
		sOut.Format(L"(Er)Arduino JIG OFF fail, please check relay");
		UpdateHistory(nIndex, sOut);
		bResult = FALSE;
	}
	if (m_PLC[nIndex].ArduinoCmd(REQ_JIG_OFF, REQ_JIG_OFF_OK) == FALSE)
	{
		sOut.Format(L"(Er)Arduino JIG OFF fail, please check relay");
		UpdateHistory(nIndex, sOut);
		bResult = FALSE;
	}
	else
	{
		sOut.Format(L"(Ps)Arduino JIG OFF OK");
		UpdateHistory(nIndex, sOut);
	}
	Sleep(1000);*/
	if (m_PLC[nIndex].ArduinoCmd(REQ_ECU_OFF, REQ_ECU_OFF_OK) == FALSE)//Set Arduino Reset Mode
		//if (pMain->m_PLC[nIndex].ArduinoCmd(FACTORY_PLC_CMD_POWER_OFF, FACTORY_PLC_CMD_POWER_OFF_OK) == FALSE)//Set Arduino Reset Mode
	{
		sOut.Format(L"(Er)Arduino ECU_OFF fail, please check relay");
		PostMessageToUpdateHistory(nIndex, this, sOut);
		bResult = FALSE;
	}
	else
	{
		sOut.Format(L"(Ps)Arduino ECU_OFF OK");
		PostMessageToUpdateHistory(nIndex, this, sOut);
	}
	Sleep(1000);

	//if (m_PLC[nIndex].ArduinoCmd(REQ_JIG_ON, REQ_JIG_ON_OK) == FALSE)//Set Arduino JIG ON Mode
	//{
	//	sOut.Format(L"(Er)Arduino JIG_ON fail, please check relay");
	//	UpdateHistory(nIndex, sOut);
	//	bResult = FALSE;
	//}
	//else
	//{
	//	sOut.Format(L"(Ps)Arduino JIG_ON OK");
	//	UpdateHistory(nIndex, sOut);
	//}
	Sleep(1000);
	if (m_PLC[nIndex].ArduinoCmd(REQ_ECU_ON, REQ_ECU_ON_OK) == FALSE)//Set Arduino ECU ON Mode
	{
		sOut.Format(L"(Er)Arduino ECU_ON fail, please check relay");
		PostMessageToUpdateHistory(nIndex, this, sOut);
		bResult = FALSE;
	}
	else
	{
		bResult = CheckECUPowerOn(nIndex);
		if (bResult) {
			sOut.Format(L"(Ps)Arduino ECU_ON OK");
			PostMessageToUpdateHistory(nIndex, this, sOut);
		}
		else {
			sOut.Format(L"(Er)Arduino ECU_ON fail, please check relay");
			PostMessageToUpdateHistory(nIndex, this, sOut);
		}
	}
	EnterATPMode(nIndex);
	return bResult;
}

BOOL RadarATPTestDlg::SwitchPLC(int nIndex)
{
	CString strErrorMessage;
	BOOL bResult = TRUE;


	//Do Arduino process first
	/*if (m_PLC[nIndex].ArduinoCmd(REQ_JIG_ON, REQ_JIG_ON_OK) == FALSE)
	{
		strErrorMessage.Format(L"(Er)Arduino JIG ON command fail, please check relay");
		UpdateHistory(nIndex, strErrorMessage);
		bResult = FALSE;
	}
	else
	{
		strErrorMessage.Format(L"(Ps)Arduino JIG ON command OK");
		UpdateHistory(nIndex, strErrorMessage);
	}
	Sleep(1000);*/
	if (m_PLC[nIndex].ArduinoCmd(REQ_ECU_ON, REQ_ECU_ON_OK) == FALSE)
	{
		
		strErrorMessage.Format(L"(Er)Arduino ECU ON command fail, please check relay");
		PostMessageToUpdateHistory(nIndex,this, strErrorMessage);
		bResult = FALSE;
	}
	else
	{
		bResult = CheckECUPowerOn(nIndex);
		if (bResult) {
			strErrorMessage.Format(L"(Ps)Arduino ECU ON command OK");
			PostMessageToUpdateHistory(nIndex, this, strErrorMessage);
		}
		else {
			strErrorMessage.Format(L"(Er)Arduino ECU ON command fail, please check relay");
			PostMessageToUpdateHistory(nIndex, this, strErrorMessage);
		}
		//EnterATPMode(nIndex);
	}
	
	return bResult;
}

BOOL RadarATPTestDlg::CheckPowerON(int nIndex)
{
	int retrycount = TEST_TIMES;
	BOOL bResult = FALSE;
	string str;
	CString strResult;
	CString sOut;
	Sleep(3000);
	do
	{
		if (!m_AtQuery[nIndex].ReadDataFromSOC(strResult))
		{
			TRACE(L"ReadDataFromSOC fail !");
		}
		sOut.Format(_T("Send %s to ECU"), ATP_MODE_CMD);
		PostMessageToUpdateHistory(nIndex, this, sOut);//Send to History
		bResult = m_AtQuery[nIndex].CheckATPMode();
		if (!bResult)
		{
			PostMessageToUpdateHistory(nIndex, this, L"(Er)Check ATPMode Fail,Retry!");
		}
		else
		{
			PostMessageToUpdateHistory(nIndex, this, L"(Ps)Check ATPMode Pass!");
			bResult = m_AtQuery[nIndex].CheckCANTest();
			if (bResult)
			{
				PostMessageToUpdateHistory(nIndex, this, L"(Ps)Check CANTest Pass!");
				break;
			}
			else
			{
				PostMessageToUpdateHistory(nIndex, this, L"(Er)Check CANTest Fail,Retry!");
			}
		}
		retrycount--;
	} while (retrycount > 0);
	return bResult;
}


BOOL RadarATPTestDlg::ResetRAR(int nIndex)
{
	BOOL bResult = TRUE;
	if (ResetArduino(nIndex))
	{
		PostMessageToUpdateHistory(nIndex, this, L"(Ps)Reset Arduino Pass!");
		if (CheckECUPowerOn(nIndex))
		{
			PostMessageToUpdateHistory(nIndex, this, L"(Ps)Check connect Pass!");
		}
		else
		{
			PostMessageToUpdateHistory(nIndex, this, L"(Er)Check connect Fail,Retry!");
			bResult = FALSE;
		}
	}
	else
	{
		PostMessageToUpdateHistory(nIndex, this, L"(Er)Reset Arduino Fail,Retry!");
		bResult = FALSE;
	}
	return bResult;
}


BOOL RadarATPTestDlg::GetFileData(LPCTSTR lpszFileName, CString& strResult)
{
	CFile OpenFile;
	if (!OpenFile.Open(lpszFileName, CFile::modeRead))
	{
		return FALSE;
	}
	CByteArray fileData;
	fileData.SetSize((INT_PTR)OpenFile.GetLength());
	UINT bytesRead = OpenFile.Read(fileData.GetData(), fileData.GetSize());
	CString sss(fileData.GetData());
	strResult = sss.Left(bytesRead);
	OpenFile.Close();
	return TRUE;
}

BOOL RadarATPTestDlg::WriteFileData(LPCTSTR lpszFileName, CString strResult)
{
	CStdioFile file;
	file.Open(lpszFileName, CFile::modeCreate | CFile::modeWrite);
	file.Seek(0, CFile::end);
	file.WriteString(strResult);
	file.Close();
	return TRUE;
}

void RadarATPTestDlg::HandleButtonClick(int nIndex, bool result)
{
	if (runningIndicatorTimer[nIndex]) {
		KillTimer(INDICATOR_TIMER1 + nIndex);
		runningIndicatorTimer[nIndex] = false;
		led_indicator[nIndex] = result;
	}
}

void RadarATPTestDlg::OnBnClickedP1()
{
	HandleButtonClick(0, TRUE);
	// TODO: Add your control notification handler code here
}


void RadarATPTestDlg::OnBnClickedF1()
{
	HandleButtonClick(0, FALSE);
	// TODO: Add your control notification handler code here
}


void RadarATPTestDlg::OnBnClickedP2()
{
	HandleButtonClick(1, true);
	// TODO: Add your control notification handler code here
	// TODO: Add your control notification handler code here
}


void RadarATPTestDlg::OnBnClickedF2()
{
	HandleButtonClick(1, false);
	// TODO: Add your control notification handler code here
}


void RadarATPTestDlg::OnBnClickedP3()
{
	HandleButtonClick(2, true);
	// TODO: Add your control notification handler code here
}


void RadarATPTestDlg::OnBnClickedF3()
{
	HandleButtonClick(2, false);
	// TODO: Add your control notification handler code here
}


void RadarATPTestDlg::OnBnClickedP4()
{
	HandleButtonClick(3, true);
	// TODO: Add your control notification handler code here
}


void RadarATPTestDlg::OnBnClickedF4()
{
	HandleButtonClick(3, false);
	// TODO: Add your control notification handler code here
}
