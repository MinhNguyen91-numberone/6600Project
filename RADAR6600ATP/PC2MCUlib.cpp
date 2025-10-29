// PC2MCUlib.cpp : implementation file
//

#include "stdafx.h"
#include "PC2MCUlib.h"

#include <regex>
#include <fstream>
#include "RadarATPTestDlg.h"

#include "byte_order_reverser.h"
#include "Global.h"
#include <numeric>



//#define LOG_ALL_DATA_FROM_MCU
// PC2MCUlib

PC2MCUlib::PC2MCUlib( )
{
  CString strBTMac [ 4 ] = { L"" };
  int nWifiKbits = 0;
  int nWifiKbits2 = 0;
  int nSVnum = 0;
  int nResponseTest = 0;
  int index = 0;
  int nWIFIdBM = 0;
  BOOL m_bExitRxThread = FALSE;
  BYTE m_bBuffer [ PARSE_BUF_SIZE ];
  ZeroMemory( m_bBuffer, sizeof( m_bBuffer ) );
}

PC2MCUlib::~PC2MCUlib( )
{

}


void PC2MCUlib::SetRadarATPTestDlgPtr( RadarATPTestDlg * pRadarTestDlg )
{
  m_pRadarAtpTestDlg = pRadarTestDlg;
}

void PC2MCUlib::WriteLogFile( const CString & strLogMessage )
{
  if ( m_pRadarAtpTestDlg == nullptr ) {
    return;
  }

  //m_pRadarAtpTestDlg->WriteLogFile(index, strLogMessage);
  m_pRadarAtpTestDlg->logFile [ index ].Log( strLogMessage );
}

void PC2MCUlib::WriteBufferToFile( char * szBuffer, const size_t nBufferSize )
{
  static size_t nFileCount = 0;
  std::string file_name( std::to_string( nFileCount++ ) );
  ofstream out_file( file_name, std::ios::out | std::ios::binary );
  out_file.write( szBuffer, nBufferSize );
  out_file.close( );
}

BOOL PC2MCUlib::Init( int nCOMport )
{
  CString strComport;
  strComport.Format( L"\\\\.\\COM%d", nCOMport );
  if ( m_COMPort.Open( strComport.GetBuffer( ), 115200 ) != CSP_OK )
  {
    CString strErrorMessage;
    strErrorMessage.Format( L"ECU COM port %d fail!", nCOMport );
    return FALSE;
  }
  m_bExitRxThread = FALSE;
  m_strValue = L"";
  return TRUE;
}

void PC2MCUlib::Exit( )
{
  m_bExitRxThread = TRUE;
  Sleep( 100 );
  m_COMPort.Close( );
  Sleep( 100 );
}

//bool PC2MCUlib::SendCmdDataToSOC( CString strCmd )
//{
//  m_COMPort.PurgeRxBuffer( );
//  //20210714-Richard: Add for Radar ATP command (Seems need \r\n).
//  strCmd.Append( MCU_ENTER_CMDMODE );
//
//  DWORD dwBytes = 0;
//  char cData [ MY_BUFFER_LEN ];
//  int nLen = strCmd.GetLength( );
//  if ( nLen < MY_BUFFER_LEN )
//  {
//    memset( cData, 0, sizeof( cData ) );
//    WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK | WC_DEFAULTCHAR, strCmd.GetBuffer( nLen ), nLen + 1, cData, nLen, 0, 0 );
//    if ( m_COMPort.Write( ( BYTE * ) cData, nLen + 1, &dwBytes ) == CSP_OK )
//    {
//      if ( strCmd == ATP_EXIT_CMD )
//      {
//        AfxMessageBox( strCmd );
//
//      }
//      WriteLogFile( L"SendCmdDataToSOC: " + strCmd );
//      return true;
//    }
//  }
//  return false;
//}


//bool PC2MCUlib::SendCmdDataToSOC( CString strCmd )
//{
//  m_COMPort.PurgeRxBuffer( );
//
//  // Append \r\n
//  strCmd.Append( MCU_ENTER_CMDMODE );
//
//  // Get length AFTER appending
//  int nLen = strCmd.GetLength( );
//
//  if ( nLen < MY_BUFFER_LEN )
//  {
//    char cData [ MY_BUFFER_LEN ];
//    memset( cData, 0, sizeof( cData ) );
//
//    WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK | WC_DEFAULTCHAR,
//                         strCmd.GetBuffer( ), -1,
//                         cData, sizeof( cData ), 0, 0 );
//
//    DWORD dwBytes = 0;
//    // Write the full string including \r\n (but NOT the null terminator)
//    if ( m_COMPort.Write( ( BYTE * ) cData, nLen, &dwBytes ) == CSP_OK )
//    {
//      if ( strCmd == ATP_EXIT_CMD )
//      {
//        AfxMessageBox( strCmd );
//      }
//      WriteLogFile( L"SendCmdDataToSOC: " + strCmd );
//      return true;
//    }
//  }
//  return false;
//}
bool PC2MCUlib::SendCmdDataToSOC( CString strCmd )
{
  m_COMPort.PurgeRxBuffer( );

  // Append \r\n
  strCmd.Append( MCU_ENTER_CMDMODE );

  char cData [ MY_BUFFER_LEN ];
  memset( cData, 0, sizeof( cData ) );

  // Convert to multibyte - returns number of bytes written (including null terminator)
  int nBytesWritten = WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK | WC_DEFAULTCHAR,
                                           strCmd.GetBuffer( ), -1,
                                           cData, sizeof( cData ), 0, 0 );

  if ( nBytesWritten > 0 && nBytesWritten < MY_BUFFER_LEN )
  {
    // Send nBytesWritten - 1 to exclude the null terminator
    DWORD dwBytes = 0;
    if ( m_COMPort.Write( ( BYTE * ) cData, nBytesWritten - 1, &dwBytes ) == CSP_OK )
    {
      if ( strCmd == ATP_EXIT_CMD )
      {
        AfxMessageBox( strCmd );
      }
      WriteLogFile( L"SendCmdDataToSOC: " + strCmd );
      return true;
    }
  }
  return false;
}


BOOL PC2MCUlib::ReadDataFromSOC( CString & strData, int nReadCnt /*= 4096*/, int nRepeat/*=5*/ )
{
  nReadCnt = PARSE_BUF_SIZE;
  int nRxDataCount = 0;
  int nCount = 0;
  int nCnt = nRepeat;
  DWORD dwBytes;
  strData.Empty( );
  memset( m_bBuffer, 0, sizeof( m_bBuffer ) );
  BYTE m_bBuffer2 [ PARSE_BUF_SIZE + 1 ];
  memset( m_bBuffer2, 0, sizeof( m_bBuffer2 ) );
  do
  {
    //if (m_COMPort.Read((BYTE*)&m_bBuffer_Half, nReadCnt, &dwBytes) == CSP_OK)

    if ( m_COMPort.Read( ( BYTE * ) &m_bBuffer, nReadCnt, &dwBytes ) == CSP_OK )
    {
      nRxDataCount = ( int ) dwBytes;
      std::string str;
      if ( nRxDataCount > 0 )
      {
        //20221005Richard: Transfer All Bytes to CString to prevent cut string.
        for ( int i = 0; i < nRxDataCount && i < PARSE_BUF_SIZE; i++ )
        {
          /*if (m_bBuffer[i] == 0x00 || m_bBuffer[i] == 0x0A || m_bBuffer[i] == 0x0D)
          {
           m_bBuffer[i] = 0x20;
          }*/
          /*if (m_bBuffer[i] == 0x00)
          {
           continue;
          }
          else
          {
           str += m_bBuffer[i];
           m_bBuffer2[nCount]= m_bBuffer[i];
           nCount++;
          }*/


          if ( m_bBuffer [ i ] != 0x00 )
          {
            m_bBuffer2 [ nCount++ ] = m_bBuffer [ i ];
          }
        }
        if ( nCount > 0 && m_bBuffer2 [ nCount - 1 ] != 0x00 )
        {
          m_bBuffer2 [ nCount++ ] = 0x00;
        }


        /*if (str.empty()) {

         strData = L"";
        }
        else strData = CA2T(str.c_str());*/
        CString tempString( ( const char * ) &m_bBuffer2, nCount );
        strData = tempString;
        // need to command out here.
        WriteLogFile( L"ReadCmdDataFromSoc:\r\n***************Read*******************\r\n" + strData + L"\r\n***************end read***************\r\n" );
        break;
      }
      else
      {
        Sleep( 100 );
        nCnt--;
      }
    }
    else
    {
      Sleep( 100 );
      nCnt--;
    }
  } while ( nCnt > 0 );
  TRACE( L"ReadDataFromSOC:%d time(s)\r\n", nRepeat - nCnt );
  if ( strData.IsEmpty( ) )
  {
    return FALSE;
  }
#ifdef LOG_ALL_DATA_FROM_MCU
  WriteLogFile( strData );
#endif
  return TRUE;
}





//BOOL PC2MCUlib::ReadDataFromSOC(CString& strData, int nReadCnt /*= 4096*/, int nRepeat/*=5*/)
//{
//	nReadCnt = 4096;
//	int nRxDataCount = 0;
//	int nCount = 0;
//	int nCnt = nRepeat;
//	DWORD dwBytes;
//	//BYTE bBuffer[PARSE_BUF_SIZE] = {};
//	//unsigned char tmp, tmp1;
//
//	strData.Empty();
//
//	do
//	{
//		//if (m_COMPort.Read((BYTE*)&m_bBuffer_Half, nReadCnt, &dwBytes) == CSP_OK)
//		if (m_COMPort.Read((BYTE*)&m_bBuffer, nReadCnt, &dwBytes) == CSP_OK)
//		{
//			nRxDataCount = (int)dwBytes;
//			std::string str;
//			if (nRxDataCount > 0)
//			{
//				//20221005Richard: Transfer All Bytes to CString to prevent cut string.
//				for (int i = 0; i < nRxDataCount && i < PARSE_BUF_SIZE; i++)
//				{
//					/*if (m_bBuffer[i] == 0x00 || m_bBuffer[i] == 0x0A || m_bBuffer[i] == 0x0D)
//					{
//						m_bBuffer[i] = 0x20;
//					}*/
//					if (m_bBuffer[i] == 0x00)
//					{
//						continue;
//					}
//					else
//					{
//						str += m_bBuffer[i];
//						nCount++;
//					}
//				}
//				/*for (int i = 0; i < nRxDataCount && i < PARSE_BUF_SIZE; i++)
//				{
//					int j = 0;
//					tmp = m_bBuffer_Half[i];
//					tmp1 = m_bBuffer_Half[i + 1];
//					m_bBuffer[j++] = tmp;
//					continue;
//					if (tmp == 162)
//					{///第一個位元組是162，標誌著是全形字元
//						AfxMessageBox(_T("全形"));
//						m_bBuffer[j++] = (unsigned char)m_bBuffer_Half[i + 1] - 127;
//						i++;
//						continue;
//					}
//					else if (tmp > 162)
//					{//漢字
//						m_bBuffer[j++] = tmp;
//						m_bBuffer[j++] = tmp1;
//						i++;
//						continue;
//					}
//					else if (tmp == 161 && tmp1 == 64)
//					{///處理全形空格
//					 //result += "";
//						m_bBuffer[j++] = 32;
//						i++;
//					}
//					else
//					{
//						m_bBuffer[j++] = tmp;
//					}
//				}*/
//				//memcpy(m_bBuffer, m_bBuffer_Half, nRxDataCount);
//
//				//str_out = ToHalf(str_in);
//				//memcpy(str_out, str_in, , nRxDataCount);
//				//for (int i = 0; i < nRxDataCount && i < PARSE_BUF_SIZE; i++)
//				//{
//					//m_bBuffer[i] = str_out[i];
//				//}
//
//
//				if (str.empty()) {
//
//					strData = L"";
//				}
//				else strData = CA2T(str.c_str());
//				//CString tempString((const char *)&bBuffer, nCount);
//				//strData = tempString;
//				// need to command out here.
//				WriteLogFile(L"ReadCmdDataFromSoc:\r\n***************Read*******************\r\n" + strData + L"\r\n***************end read***************\r\n");
//				break;
//			}
//			else
//			{
//				Sleep(100);
//				nCnt--;
//			}
//		}
//		else
//		{
//			Sleep(100);
//			nCnt--;
//		}
//	} while (nCnt > 0);
//	TRACE(L"ReadDataFromSOC:%d time(s)\r\n", nRepeat - nCnt);
//	if (strData.IsEmpty())
//	{
//		return FALSE;
//	}
//#ifdef LOG_ALL_DATA_FROM_MCU
//	WriteLogFile(strData);
//#endif
//	return TRUE;
//}

void PC2MCUlib::ClearSerialBufferDuringReboot( )
{

}

string PC2MCUlib::ToHalf( string str )
{
  string result = "";
  unsigned char tmp;
  unsigned char tmp1;
  CString CStr;

  /*tmp = str[0];
  tmp1 = str[1];
  CStr.Format(_T("%d"), tmp);
  AfxMessageBox(CStr);
  CStr.Format(_T("%d"), tmp1);
  AfxMessageBox(CStr);
  tmp = str[2];
  tmp1 = str[3];
  CStr.Format(_T("%d"), tmp);
  AfxMessageBox(CStr);
  CStr.Format(_T("%d"), tmp1);
  AfxMessageBox(CStr);
  tmp = str[4];
  tmp1 = str[5];
  CStr.Format(_T("%d"), tmp);
  AfxMessageBox(CStr);
  CStr.Format(_T("%d"), tmp1);
  AfxMessageBox(CStr);
  tmp = str[8];
  tmp1 = str[9];
  CStr.Format(_T("%d"), tmp);
  AfxMessageBox(CStr);
  CStr.Format(_T("%d"), tmp1);
  AfxMessageBox(CStr);*/
  CStr = str.c_str( );
  //AfxMessageBox(CStr);
  for ( unsigned int i = 0; i < str.length( ); i++ )
  {
    tmp = str [ i ];
    tmp1 = str [ i + 1 ];
    //cout << "uchar:" << (int)tmp << endl;
    //if (tmp == 163) 
    if ( tmp == 162 )
    {///第一個位元組是163，標誌著是全形字元
     //result += (unsigned char)str[i + 1] - 128;
     //AfxMessageBox(L"全形");
      result += ( unsigned char ) str [ i + 1 ] - 127;
      i++;
      continue;
    }
    //else if (tmp > 163)
    else if ( tmp > 162 )
    {//漢字  
      result += str.substr( i, 2 );
      i++;
      continue;
    }
    else if ( tmp == 161 && tmp1 == 64 )
      //else if (tmp == 162 && tmp1 == 161)
    {///處理全形空格  
     //result += "";
      result += " ";
      i++;
    }
    else
    {
      result += str.substr( i, 1 );
    }
  }
  CStr = result.c_str( );
  //AfxMessageBox(CStr);
  return result;
}

bool PC2MCUlib::SendBinaryDataToRadar( BYTE * byBuffer, size_t nBufferSize )
{
  DWORD dwBytes = static_cast< DWORD >( nBufferSize );
  if ( m_COMPort.Write( byBuffer, nBufferSize, &dwBytes ) != CSP_OK )
  {
    return false;
  }
  return true;
}

bool PC2MCUlib::ReadBinaryDataFromRadar( BYTE * byBuffer, size_t nBufferSize, size_t & nReadCnt, size_t nRepeat )
{
  int nCount = nRepeat;
  DWORD dwBytes = 0;

  memset( byBuffer, 0, sizeof( nBufferSize ) );
  do
  {
    if ( m_COMPort.Read( byBuffer, nReadCnt, &dwBytes ) == CSP_OK )
    {
      if ( dwBytes > 0 )
      {
        nReadCnt = static_cast< size_t >( dwBytes );
        break;
      }
      else
      {
        Sleep( 100 );
        --nCount;
      }
    }
    else
    {
      Sleep( 100 );
      --nCount;
    }
  } while ( nCount > 0 );
  TRACE( L"ReadBinaryDataFromRadar:%d time(s)\r\n", nRepeat - nCount );

  if ( dwBytes == 0 )
  {
    return false;
  }
  return true;
}

UINT PC2MCUlib::ThreadUART( LPVOID lParam )
{
  PC2MCUlib * pMain = ( PC2MCUlib * ) lParam;
  int nRxDataCount = 0;
  int nBufCount = 0;
  int nRemainder = 0;
  int nDatalength = 0;
  BYTE bBuffer [ 100 ];
  DWORD dwBytes;
  CString strRcv;
  CString strTmp1;
  CString strTmp2;
  static int nVpointer = 0;
  memset( bBuffer, 0, sizeof( bBuffer ) );
  do
  {
    //To retrieve UART buffer data
    if ( pMain->m_COMPort.Read( ( BYTE * ) &bBuffer, 100, &dwBytes ) == CSP_OK )
    {
      nRxDataCount = ( int ) dwBytes;
      if ( nRxDataCount <= 0 )
      {
        Sleep( 50 );
        continue;
      }
      else
      {
        CString strTmp = L"";
        strTmp2 = L"";
        for ( int i = 0; i < nRxDataCount; i++ )
        {
          strTmp.Format( L"%c", bBuffer [ i ] );
          strTmp2 += strTmp;
        }
        pMain->SetCMDData( strTmp2 );
        /*
        {//Display Msg
         for (i=0;i<nRxDataCount;i++)
         {
          strTmp2.Format(L"0x%02X ",(unsigned char)bBuffer[i]);
          strRcv += strTmp2;
         }
         strTmp1.Format(L"Receive:(%d) ",nRxDataCount);
         //pMain->DisplayMsg(strTmp1+strRcv);
        }*/
        memset( bBuffer, 0, sizeof( bBuffer ) );
        Sleep( 10 );
      }
      Sleep( 10 );
    }
    else
    {
      Sleep( 10 );
    }
  } while ( !pMain->m_bExitRxThread );

  return 0;
}

BOOL PC2MCUlib::SendRadarPowerCtrlCmd( CString strCmd )
{
  int nCnt = TEST_RETRY;// TEST_TIMES;
  CString strTmp;
  int nLength = 0;
  int nFindEnd = 0;
  int nFindToken = 0;
  int nErrFlag = 0;
  BOOL bResult = FALSE;
  strTmp.Empty( );

  do
  {
    SendCmdDataToSOC( strCmd );
    Sleep( MY_SEND_WAIT );
    if ( ReadDataFromSOC( strTmp ) == FALSE )
    {
      Sleep( MY_READ_WAIT );
      nCnt--;
      continue;
    }
    nLength = strTmp.GetLength( );
    if ( nLength != 0 )
    {
      nFindToken = strTmp.Find( RADAR_POW_CTRL_RESPONSE );
      if ( nFindToken != -1 )
      {
        if ( GetResponseChecksum( strTmp.Right( nLength - nFindToken ), strTmp ) )
        {
          strTmp = strTmp.TrimLeft( RADAR_POW_CTRL_RESPONSE );
          if ( _ttoi( strTmp ) == 0 )  //0: FAIL, 1: PASS
            bResult = FALSE;
          else
            bResult = TRUE;
          break;
        }
      }
    }
    nCnt--;
  } while ( nCnt > 0 );
  TRACE( L"SendRadarPowerCtrlCmd:%d time(s)\r\n", TEST_RETRY - nCnt );
  return bResult;
}

BOOL PC2MCUlib::GetCPUVer( CString strCmd, CString & strVer )
{
  int nCnt = TEST_RETRY;// TEST_TIMES;
  CString strTmp;
  int nLength = 0;
  int nFindEnd = 0;
  int nFindToken = 0;
  int nErrFlag = 0;
  BOOL bResult = FALSE;

  strVer.Empty( );

  do
  {
    Sleep( MY_ENTER_CMDMODE_SEND_WAIT );
    SendCmdDataToSOC( strCmd );
    if ( ReadDataFromSOC( strTmp ) == FALSE )
    {
      Sleep( MY_ENTER_CMDMODE_SEND_WAIT ); //MY_READ_WAIT);
      nCnt--;
      continue;
    }
    nLength = strTmp.GetLength( );
    if ( nLength != 0 )
    {
      nFindToken = strTmp.Find( RADAR_FW_RRB_CHECK_RESPONSE );
      if ( nFindToken != -1 )
      {
        if ( GetResponseChecksum( strTmp.Right( nLength - nFindToken ), strVer ) )
        {
          strVer = strVer.TrimLeft( RADAR_FW_RRB_CHECK_RESPONSE );
          strVer = strVer.Trim( );
          if ( strVer != L"0.0.0" )
          {
            bResult = TRUE;
            break;
          }
          else
          {
            //AfxMessageBox(L"Get RADAR vresion error rety!!");
          }

        }
      }
    }
    nCnt--;
  } while ( nCnt > 0 );
  TRACE( L"GetMCUVer:%d time(s)\r\n", TEST_RETRY - nCnt );
  return bResult;
}


BOOL PC2MCUlib::GetRADARSN( CString strCmd, CString & strSN )//strCmd: command string for getting MCUFWVersion
                // strSN: Output SN string for RADAR
{
  int nCnt = TEST_TIMES;
  CString strTmp;
  int nLength = 0;
  int nFindEnd = 0;
  int nFindToken = 0;
  int nErrFlag = 0;
  BOOL bResult;
  bResult = FALSE;
  strSN.Empty( );

  do
  {
    SendCmdDataToSOC( strCmd );
    Sleep( MY_SEND_WAIT );
    if ( ReadDataFromSOC( strTmp ) == FALSE )
    {
      Sleep( MY_READ_WAIT );
      nCnt--;
      continue;
    }
    nLength = strTmp.GetLength( );
    if ( nLength != 0 )
    {
      nFindToken = strTmp.Find( RADAR_SN_READ_RESPONSE );
      if ( nFindToken != -1 )
      {
        GetResponseChecksum( strTmp.Right( nLength - nFindToken ), strSN );
        strTmp = RADAR_SN_READ_RESPONSE;
        nLength = strTmp.GetLength( );
        strSN = strSN.Mid( nLength );
        bResult = TRUE;
        break;
      }
    }
    nCnt--;
  } while ( nCnt > 0 );
  TRACE( L"GetRADARSN:%d time(s)\r\n", TEST_TIMES - nCnt );
  return bResult;
}


BOOL PC2MCUlib::GetMIXTest( CString strCmd, CString & strResult )
{
  BOOL bResult = FALSE;
  CString strTmp;
  int nCnt = 20;
  int nLength = 0;
  int nFindEnd = 0;
  int nFindToken = 0;
  int nErrFlag = 0;
  strResult.Empty( );

  SendCmdDataToSOC( strCmd );
  do
  {
    //SendCmdDataToSOC(strCmd);
    Sleep( 1000 );
    if ( ReadDataFromSOC( strTmp ) == FALSE )
    {
      Sleep( MY_READ_WAIT );
      nCnt--;
      continue;
    }
    nLength = strTmp.GetLength( );
    if ( nLength != 0 )
    {
      nFindToken = strTmp.Find( MIX_TEST_RESPONSE );
      if ( nFindToken != -1 )
      {
        if ( GetResponseChecksum( strTmp.Right( nLength - nFindToken ), strResult ) )
        {
          bResult = TRUE;
          break;
        }
      }
    }
    nCnt--;
    bResult = FALSE;
  } while ( nCnt > 0 );
  TRACE( L"MIXTEST:%d time(s)\r\n", TEST_TIMES - nCnt );
  return bResult;
}
BOOL PC2MCUlib::ResponseMode1( CString sCmd, CString sStandard, CString sInput, CString & sOut )//strcmd : The command that send to ECU for the ATP mode
{
  int nCnt = TEST_TIMES;
  CString strTmp;
  CString sResponse;
  int nLength = 0;
  int nFindEnd = 0;
  int nFindToken = 0;
  int nErrFlag = 0;

  nFindToken = sStandard.Find( L"=" );
  sResponse = sStandard.Left( nFindToken + 1 );
  do
  {
    if ( sInput.IsEmpty( ) )
    {
      SendCmdDataToSOC( sCmd );
    }
    else
    {
      SendCmdDataToSOC( sCmd + L" " + sInput );
    }
    Sleep( MY_SEND_WAIT );
    if ( ReadDataFromSOC( strTmp ) == FALSE )
    {
      Sleep( MY_READ_WAIT );
      nCnt--;
      continue;
    }
    nLength = strTmp.GetLength( );
    if ( nLength != 0 )
    {
      nFindToken = strTmp.Find( sResponse );
      if ( nFindToken != -1 )
      {
        GetResponseChecksum( strTmp.Right( nLength - nFindToken ), sOut );
        //return ((sStandard.CompareNoCase(sOut) == 0) ? TRUE : FALSE);
        return ( sStandard == sOut ? TRUE : FALSE );
      }
    }
    nCnt--;
  } while ( nCnt > 0 );
  TRACE( L"ResponseMode1:%d time(s)\r\n", TEST_TIMES - nCnt );
  return FALSE;
}

BOOL PC2MCUlib::ResponseMode( CString sCmd, CString sRes, CString sAns, CString sInput, CString & sOut )//sCmd : The command that send to ECU
                          //sRes : The Response Header
                          //sAns : The expected answer string
                          //sInput : The input parametes for this command																								 //sOut : The Output string that get from the ECU
{
  int nCnt = TEST_TIMES;
  CString strTmp;
  //CString strRst;
  int nLength = 0;
  int nFindEnd = 0;
  int nFindToken = 0;
  int nErrFlag = 0;

  if ( !sInput.IsEmpty( ) )
  {
    sCmd += L" " + sInput;
  }
  sAns = sRes + sAns;
  //SendCmdDataToSOC(sCmd);
  do
  {
    SendCmdDataToSOC( sCmd );
    if ( sCmd == MIX_TEST_CMD )
    {
      Sleep( MY_ENTER_CMDMODE_SEND_WAIT );
    }
    else
    {
      Sleep( MY_SEND_WAIT );
    }
    if ( ReadDataFromSOC( strTmp ) == FALSE )
    {
      Sleep( MY_READ_WAIT );
      nCnt--;
      continue;
    }
    nLength = strTmp.GetLength( );
    if ( nLength != 0 )
    {
      nFindToken = strTmp.Find( sRes );
      if ( nFindToken != -1 )
      {
        GetResponseChecksum( strTmp.Right( nLength - nFindToken ), sOut );
        if ( sCmd == ECU_SN_READ_CMD || sCmd == MIX_TEST_CMD )
        {
          CString sz1 = sOut;
          sOut.Replace( L" ", L"" );
          /*					CString sz1 = L"";

               for (int i = 0; i < sOut.GetLength(); i++)
               {
                if(sOut.Trim
                sz1 +=
               }
               sOut.GetLength()
               //string sz2 = ToHalf(CT2A(sz1.GetBuffer())); //转化为非unicode
               std::string sz2 = CT2A(sz1.GetBuffer()); //转化为非unicode.
               string sz3 = ToHalf(sz2); //转化为非unicode
               CString cstr(sz3.c_str());//或者CString cstr(str.data());初始化时才行
               AfxMessageBox(L"ANS->" + sAns);
               AfxMessageBox(L"Rcv->" + cstr);
               return (sAns == cstr ? TRUE : FALSE);*/
               //AfxMessageBox(L"ANS->" + sAns);
               //AfxMessageBox(L"Rcv->" + sz1);
               //return TRUE;
          if ( sCmd == MIX_TEST_CMD )
          {
            sOut = sOut.Left( 10 );
            if ( sOut == L"MIX_TEST=1" )
            {
              sOut = sAns;
              return TRUE;
            }
            else
            {
              return FALSE;
            }
          }
          else
          {
            return ( sAns == sOut ? TRUE : FALSE );
          }
        }
        else
        {
          return ( sAns == sOut ? TRUE : FALSE );
        }
      }
    }
    nCnt--;
    /*		if (sCmd != MIX_TEST_CMD)
      {
       SendCmdDataToSOC(sCmd);
      }*/
  } while ( nCnt > 0 );
  TRACE( L"ResponseMode:%d time(s)\r\n", TEST_TIMES - nCnt );
  return FALSE;
}



CString PC2MCUlib::GetRADARSignalSentence( void )
{
  int nCnt = TEST_TIMES;
  CString sRADAROutput;

  sRADAROutput.Empty( );
  Sleep( MY_ENTER_CMDMODE_SEND_WAIT );
  do
  {
    if ( ReadDataFromSOC( sRADAROutput ) )
    {
      break;
    }
    else
    {
      Sleep( MY_READ_WAIT );
      nCnt--;
      continue;
    }
  } while ( nCnt > 0 );
  return( sRADAROutput );
  //TRACE(L"GetRADARSignalSentence:%d time(s)\r\n", TEST_TIMES - nCnt);
}

void PC2MCUlib::HandlingRADARSignalSentence( int iRADARBank, CString & sRADAROutput )//strcmd : The command that send to ECU for the RRF mode
              //bResult 
{
  int nCnt = TEST_TIMES;
  CString strTmp;
  CString strRst;
  int nLength = 0;
  int nFindEnd = 0;
  int nFindToken = 0;
  int nErrFlag = 0;

  sRADAROutput.Empty( );
  do
  {
    if ( ReadDataFromSOC( strTmp ) == FALSE )
    {
      Sleep( MY_READ_WAIT );
      nCnt--;
      continue;
    }
    nLength = strTmp.GetLength( );
    if ( nLength != 0 )
    {
      switch ( iRADARBank )
      {
      case 0:
        nFindToken = strTmp.Find( SIGNAL_TEST_G0_SENTENCE );
        break;
      case 1:
        nFindToken = strTmp.Find( SIGNAL_TEST_G1_SENTENCE );
        break;
      }
      if ( nFindToken != -1 )
      {
        if ( GetResponseChecksum( strTmp.Right( nLength - nFindToken - 7 ), strRst ) )
        {
          sRADAROutput = strRst;
          break;
        }
      }
    }
  } while ( nCnt > 0 );

  TRACE( L"HandlingRADARSignalSentence:%d time(s)\r\n", TEST_TIMES - nCnt );
}
BOOL PC2MCUlib::WriteRADARSN( CString & strID, int slen )
{
  int nCnt = TEST_TIMES;
  CString strTmp;
  BOOL bResult;
  int nLength = 0;
  int nFindToken = 0;
  bResult = FALSE;

  //20210714-Richard: Do not need to add date and line information.
  /*if (strID.GetLength() != (slen + 13))
  {
  return bResult;
  }*/

  //strTmp = strID;
  strTmp.Format( L"%s%s", RADAR_SN_WRITE_CMD, strID );

  SendCmdDataToSOC( strTmp );
  Sleep( MY_SEND_WAIT );

  do
  {
    strTmp.Empty( );
    if ( ReadDataFromSOC( strTmp ) == FALSE )
    {
      Sleep( MY_READ_WAIT );
      nCnt--;
      continue;
    }
    nLength = strTmp.GetLength( );
    if ( nLength != 0 )
    {
      if ( strTmp.Find( RADAR_SN_WRITE_RESPONSE ) )//If the string "WSN_TEST=1" been found then messn
      {
        bResult = TRUE;
        nFindToken = strTmp.Find( RADAR_SN_WRITE_RESPONSE );
        if ( nFindToken != -1 )
        {
          GetResponseChecksum( strTmp.Right( nLength - nFindToken ), strID );
        }
        break;
      }
    }
    nCnt--;
  } while ( nCnt > 0 );
  TRACE( L"WriteDRADARID:%d time(s)\r\n", TEST_TIMES - nCnt );
  return bResult;
}

BOOL PC2MCUlib::ReadRADARSN( CString & strID, int slen )
{
  int nCnt = TEST_TIMES;
  CString strTmp;
  BOOL bResult;
  int nLength = 0;
  int nFindToken = 0;
  bResult = FALSE;

  strTmp = strID;

  SendCmdDataToSOC( RADAR_SN_READ_CMD );
  Sleep( MY_SEND_WAIT );
  do
  {
    strTmp.Empty( );
    if ( ReadDataFromSOC( strTmp ) == FALSE )//
    {
      Sleep( MY_READ_WAIT );
      nCnt--;
      continue;
    }
    nLength = strTmp.GetLength( );
    if ( nLength != 0 )
    {
      nFindToken = strTmp.Find( RADAR_SN_READ_RESPONSE );
      if ( nFindToken != -1 )
      {
        CString sss;

        if ( GetResponseChecksum( strTmp.Right( nLength - nFindToken ), sss ) )
        {
          sss = sss.TrimLeft( RADAR_SN_READ_RESPONSE );
          //if (sss.CompareNoCase(strID) == 0)//_ttoi(sss) == 1)
          if ( sss == strID )
          {
            bResult = TRUE;
          }
          else
          {
            bResult = FALSE;
          }
          break;
        }
      }
    }
    nCnt--;
  } while ( nCnt > 0 );
  TRACE( L"ReadRADARID:%d time(s)\r\n", TEST_TIMES - nCnt );
  return bResult;
}
BOOL PC2MCUlib::ResetSystem( void )
{
  int nCnt = TEST_TIMES;
  CString strTmp;
  BOOL bResult;
  int nLength = 0;
  int nFindToken = 0;
  bResult = FALSE;
  do
  {
    EnterCmdMode( );
    SendCmdDataToSOC( MCU_RESET_SYSTEM );
    Sleep( MY_RESET_SYSTEM_SEND_WAIT );
    if ( ReadDataFromSOC( strTmp ) == FALSE )
    {
      Sleep( MY_READ_WAIT );
      nCnt--;
      continue;
    }
    nLength = strTmp.GetLength( );
    if ( nLength != 0 )
    {
      nFindToken = strTmp.Find( MCU_RESET_SYSTEM_DONE );
      TRACE( L"ResetSystem-MCU_RESETTING_SYSTEM=%s\r\n", strTmp );
      if ( nFindToken != -1 )
      {
        TRACE( L"ResetSystem-MCU_RESET_SYSTEM_DONE=%s\r\n", strTmp );
        bResult = TRUE;
        break;
      }
    }
    nCnt--;
  } while ( nCnt > 0 );
  TRACE( L"ResetSystem:%d time(s)\r\n", TEST_TIMES - nCnt );
  return bResult;
}

BOOL PC2MCUlib::SuspendSystem( void )
{
  BOOL bResult;
  int nCnt = TEST_TIMES;
  CString strTmp;
  int nLength = 0;
  int nFindEnd = 0;
  int nFindToken = 0;
  int nErrFlag = 0;
  bResult = FALSE;

  do
  {
    SendCmdDataToSOC( SLEEP_SYSTEM_CMD );
    Sleep( MY_SEND_WAIT );
    if ( ReadDataFromSOC( strTmp ) == FALSE )
    {
      Sleep( MY_READ_WAIT );
      nCnt--;
      continue;
    }
    nLength = strTmp.GetLength( );
    if ( nLength != 0 )
    {
      nFindToken = strTmp.Find( FACTORY_CMD_SLEEP_SYSTEM );
      if ( nFindToken != -1 )
      {
        CString sss;
        if ( GetResponseChecksum( strTmp.Right( nLength - nFindToken ), sss ) )
        {
          sss = sss.TrimLeft( FACTORY_CMD_SLEEP_SYSTEM );
          if ( _ttoi( sss ) == 1 )
            bResult = TRUE;
          else
            bResult = FALSE;
          break;
        }
      }
    }
    nCnt--;
  } while ( nCnt > 0 );

  Sleep( 6000 );

  return bResult;
}

BOOL PC2MCUlib::EnterCmdMode( void )
{
  SendCmdDataToSOC( MCU_ENTER_CMDMODE );
  Sleep( MY_SEND_WAIT );
  SendCmdDataToSOC( MCU_ENTER_CMDMODE );
  Sleep( MY_SEND_WAIT );
  SendCmdDataToSOC( MCU_ENTER_CMDMODE );
  Sleep( MY_SEND_WAIT );
  return TRUE;
}

BOOL PC2MCUlib::SendCmd( CString strcmd, DWORD waitcmd )
{
  int nCnt = TEST_TIMES * 2;
  CString strTmp;
  CString strLog;
  BOOL bResult;
  int nLength = 0;
  int nFindToken = 0;
  int nFindTokenNG = 0;
  bResult = FALSE;
  SendCmdDataToSOC( strcmd );
  Sleep( waitcmd );
  do
  {
    if ( ReadDataFromSOC( strTmp ) == FALSE )
    {
      Sleep( MY_READ_WAIT );
      nCnt--;
      continue;
    }
    nLength = strTmp.GetLength( );
    if ( nLength != 0 )
    {
      nFindToken = strTmp.Find( L"ok" );
      TRACE( L"SendCmd=%s\r\n", strTmp );
      if ( nFindToken != -1 )
      {
        TRACE( L"SendCmd-DONE=%s\r\n", strTmp );
        bResult = TRUE;
        break;
      }
      nFindTokenNG = strTmp.Find( L"ng" );
      if ( nFindTokenNG != -1 )
      {
        strLog.Format( L"SendCmd: get ng" );
        SendCmdDataToSOC( strcmd );
        Sleep( waitcmd );
      }
    }
    nCnt--;
    strLog.Format( L"SendCmd: get : ", strTmp );
    strLog.Format( L"SendCmd: retry %d [%s]", TEST_TIMES * 2 - nCnt, strcmd );
    WriteLogFile( strLog );
  } while ( nCnt > 0 );
  TRACE( L"SendCmd:%d time(s)\r\n", TEST_TIMES - nCnt );
  Sleep( MY_SEND_WAIT );
  return bResult;
}

BOOL PC2MCUlib::SendCmdRetry( CString strcmd, DWORD waitcmd, int retrytimes )
{
  int nCnt;
  CString strTmp;
  CString strLog;
  BOOL bResult;
  int nLength = 0;
  int nFindToken = 0;
  nCnt = retrytimes;
  bResult = FALSE;
  do
  {
    SendCmdDataToSOC( strcmd );
    Sleep( waitcmd );
    if ( ReadDataFromSOC( strTmp ) == FALSE )
    {
      Sleep( MY_READ_WAIT );
      nCnt--;
      continue;
    }
    nLength = strTmp.GetLength( );
    if ( nLength != 0 )
    {
      nFindToken = strTmp.Find( L"ok" );
      TRACE( L"SendCmd=%s\r\n", strTmp );
      if ( nFindToken != -1 )
      {
        TRACE( L"SendCmd-DONE=%s\r\n", strTmp );
        bResult = TRUE;
        break;
      }
    }
    nCnt--;
    strLog.Format( L"SendCmdRetry: retry %d [%s]", retrytimes - nCnt, strcmd );
    WriteLogFile( strLog );
  } while ( nCnt > 0 );
  TRACE( L"SendCmd:%d time(s)\r\n", retrytimes - nCnt );
  return bResult;
}

BOOL PC2MCUlib::GetResponseChecksum( CString str, CString & strResponse )//input str, output strResponse, BOOL retrun value FALSE:not found, TRUE : found
{
  int nFindToken = 0;
  int nLength = 0;
  int calchecksum;
  CString response;
  CString checksum = L"CS";
  CString calstr;

  nLength = str.GetLength( );
  if ( nLength != 0 )
  {
    nFindToken = str.Find( L"*" );
    if ( nFindToken != -1 )
    {
      response = str.Left( nFindToken );
      checksum = str.Right( nLength - nFindToken );
      checksum = checksum.TrimLeft( L"*" );
      checksum = checksum.Left( 2 );
      calchecksum = CalcChecksum( response );
      calstr.Format( L"%02X", calchecksum );
      if ( ( calstr == checksum ) || ( SKIP_CS == checksum ) )
      {
        strResponse = response;
        return TRUE;
      }
    }
  }
  strResponse = str;
  return FALSE;//skipCRC
  //return TRUE;
}
BOOL PC2MCUlib::CheckATPMode( void )
{
  int nCnt = 5;
  CString strTmp;
  BOOL bResult;
  int nLength = 0;
  int nFindToken = 0;
  bResult = FALSE;
  SendCmdDataToSOC( ATP_MODE_CMD );
  Sleep( MY_SEND_WAIT );
  do
  {
    if ( ReadDataFromSOC( strTmp ) == FALSE )
    {
      Sleep( MY_READ_WAIT );
      nCnt--;
      continue;
    }
    nLength = strTmp.GetLength( );
    if ( nLength != 0 )
    {
      nFindToken = strTmp.Find( ATP_MODE_RESPONSE );
      if ( nFindToken != -1 )
      {
        CString sss;
        if ( GetResponseChecksum( strTmp.Right( nLength - nFindToken ), sss ) )
        {
          sss = sss.TrimLeft( ATP_MODE_RESPONSE );
          if ( _ttoi( sss ) == 1 )
            bResult = TRUE;
          else
            bResult = FALSE;
          break;
        }
      }
    }
    nCnt--;
    Sleep( 200 );
  } while ( nCnt > 0 );
  return bResult;
}
BOOL PC2MCUlib::CheckCANTest( void )
{
  int nCnt = 5;
  CString strTmp;
  BOOL bResult;
  int nLength = 0;
  int nFindToken = 0;
  bResult = FALSE;
  SendCmdDataToSOC( CAN_TEST_CMD );
  Sleep( MY_SEND_WAIT );
  do
  {
    if ( ReadDataFromSOC( strTmp ) == FALSE )
    {
      Sleep( MY_READ_WAIT );
      nCnt--;
      continue;
    }
    nLength = strTmp.GetLength( );
    if ( nLength != 0 )
    {
      nFindToken = strTmp.Find( CAN_TEST_RESPONSE );
      if ( nFindToken != -1 )
      {
        CString sss;
        if ( GetResponseChecksum( strTmp.Right( nLength - nFindToken ), sss ) )
        {
          sss = sss.TrimLeft( CAN_TEST_RESPONSE );
          if ( _ttoi( sss ) == 1 )
            bResult = TRUE;
          else
            bResult = FALSE;
          break;
        }
      }
    }
    nCnt--;
    Sleep( 200 );
  } while ( nCnt > 0 );
  return bResult;
}
BOOL PC2MCUlib::GetMCUVer( CString strCmd, CString & strVer )
{
  int nCnt = TEST_TIMES;
  CString strTmp;
  int nLength = 0;
  int nFindEnd = 0;
  int nFindToken = 0;
  int nErrFlag = 0;
  BOOL bResult;
  bResult = FALSE;
  strVer.Empty( );
  if ( !ReadDataFromSOC( strTmp ) )
  {
    TRACE( L"ReadDataFromSOC(strTmp)" );
  }
  do
  {
    SendCmdDataToSOC( strCmd );
    Sleep( 200 );
    if ( ReadDataFromSOC( strTmp ) == FALSE )
    {
      Sleep( MY_READ_WAIT );
      nCnt--;
      continue;
    }
    nLength = strTmp.GetLength( );
    if ( nLength != 0 )
    {
      nFindToken = strTmp.Find( ECU_FW_CHECK_RESPONSE );
      if ( nFindToken != -1 )
      {
        if ( GetResponseChecksum( strTmp.Right( nLength - nFindToken ), strVer ) )
        {
          strVer = strVer.TrimLeft( ECU_FW_CHECK_RESPONSE );
          strVer = strVer.Trim( );
          bResult = TRUE;
          break;
        }
      }
    }
    nCnt--;
  } while ( nCnt > 0 );
  TRACE( L"GetMCUVer:%d time(s)\r\n", TEST_TIMES - nCnt );
  return bResult;
}







// write SN to the device. overload. 
BOOL PC2MCUlib::CommandToECU( CString & strID, const CString & command, const CString & response ) {
  int nCnt = TEST_TIMES;
  CString strTmp;
  BOOL bResult;
  int nLength = 0;
  int nFindToken = 0;
  bResult = FALSE;
  strID = L"";

  do
  {
    if ( SendCmdDataToSOC( command ) == FALSE ) {
      nCnt--;
      continue;
    }
    Sleep( MY_SEND_WAIT );

    strTmp.Empty( );
    if ( ReadDataFromSOC( strTmp ) == FALSE )
    {
      Sleep( MY_READ_WAIT );
      nCnt--;
      continue;
    }
    nLength = strTmp.GetLength( );
    if ( nLength != 0 )
    {
      if ( strTmp.Find( command ) == -1 ) {
        nCnt--;
        continue;

      }
      nFindToken = strTmp.Find( response );
      if ( nFindToken != -1 )
      {
        CString sss;
        if ( GetResponseChecksum( strTmp.Right( nLength - nFindToken ), sss ) )
        {
          int pos = sss.Find( response );
          if ( pos == 0 ) {
            // Remove response from sss
            sss.Replace( response, L"" );
          }
          sss = sss.Trim( );
          strID = sss;
          bResult = TRUE;
          break;
        }
      }
    }
    nCnt--;
  } while ( nCnt > 0 );
  TRACE( L"WriteDeviceID:%d time(s)\r\n", TEST_TIMES - nCnt );
  return bResult;
}

BOOL PC2MCUlib::CommandToECU( CString & strID, const CString & command, const CString & response, int tryCount, int waitingTime )
{
  int nCnt = tryCount;
  CString strTmp;
  BOOL bResult;
  int nLength = 0;
  int nFindToken = 0;
  bResult = FALSE;
  do
  {
    if ( SendCmdDataToSOC( command ) == FALSE ) {
      Sleep( waitingTime );
      nCnt--;
      continue;

    }
    Sleep( waitingTime );
    strTmp.Empty( );
    if ( ReadDataFromSOC( strTmp ) == FALSE )
    {
      Sleep( waitingTime );
      nCnt--;
      continue;
    }
    nLength = strTmp.GetLength( );
    if ( nLength != 0 )
    {
      if ( strTmp.Find( command ) == -1 ) {

        Sleep( waitingTime );
        nCnt--;
        continue;
      }
      nFindToken = strTmp.Find( response );
      if ( nFindToken != -1 )
      {
        CString sss;
        if ( GetResponseChecksum( strTmp.Right( nLength - nFindToken ), sss ) )
        {
          int pos = sss.Find( response );
          if ( pos == 0 ) {
            // Remove response from sss
            sss.Replace( response, L"" );
          }
          sss = sss.Trim( );
          strID = sss;
          bResult = TRUE;
          break;
        }
      }
    }
    nCnt--;
  } while ( nCnt > 0 );
  TRACE( L"WriteDeviceID:%d time(s)\r\n", TEST_TIMES - nCnt );
  return bResult;
}



BOOL PC2MCUlib::CommandToECU( CString & strID, const CString & command, const CString & respond, CString & detectSeriousError, int tryCount, int waitingTime )
{
  int nCnt = tryCount;
  CString strTmp;
  BOOL bResult;
  int nLength = 0;
  int nFindToken = 0;
  bResult = FALSE;
  do
  {
    if ( SendCmdDataToSOC( command ) == FALSE ) {
      Sleep( 500 );
      nCnt--;
      continue;
    }
    strTmp.Empty( );
    Sleep( waitingTime );
    if ( ReadDataFromSOC( strTmp ) == FALSE )
    {
      Sleep( 500 );
      nCnt--;
      continue;
    }
    nLength = strTmp.GetLength( );
    if ( nLength != 0 )
    {
      // check ECU work normally
      CString matchingErrorMessage = GetMatchingErrorMessage( strTmp );
      if ( matchingErrorMessage != L"UNKNOWN_ERROR_MESSAGE" ) {
        detectSeriousError = matchingErrorMessage;
        bResult = false;
        break;  // If you want to stop checking after the first match
      }
      if ( strTmp.Find( command ) == -1 ) {
        nCnt--;
        continue;
      }
      nFindToken = strTmp.Find( respond );
      if ( nFindToken != -1 )
      {
        CString sss;
        if ( GetResponseChecksum( strTmp.Right( nLength - nFindToken ), sss ) )
        {
          int pos = sss.Find( respond );

          if ( pos == 0 ) {
            sss.Replace( respond, L"" );
          }
          sss = sss.Trim( );
          strID = sss;
          bResult = TRUE;
          break;
        }
      }
    }
    nCnt--;
    Sleep( waitingTime );
  } while ( nCnt > 0 );
  TRACE( L"WriteDeviceID:%d time(s)\r\n", TEST_TIMES - nCnt );
  return bResult;

}

BOOL PC2MCUlib::CommandToECUFaWriteSN( CString & strID, const CString & command, const CString & respond )
{

  int nCnt = TEST_TIMES;
  CString strTmp;
  BOOL bResult;
  int nLength = 0;
  int nFindToken = 0;
  bResult = FALSE;

  do
  {
    SendCmdDataToSOC( command );
    Sleep( MY_SEND_WAIT );
    strTmp.Empty( );
    if ( ReadDataFromSOC( strTmp ) == FALSE )
    {
      Sleep( MY_READ_WAIT );
      nCnt--;
      continue;
    }
    nLength = strTmp.GetLength( );
    if ( nLength != 0 )
    {
      if ( strTmp.Find( command ) != -1 ) { // check the command the same with what ECU returned.
        nFindToken = strTmp.Find( respond );
        if ( nFindToken != -1 )
        {
          CString sss;
          if ( GetResponseChecksum( strTmp.Right( nLength - nFindToken ), sss ) )
          {
            int pos = sss.Find( respond );

            if ( pos == 0 ) {
              // Remove response from sss
              sss.Replace( respond, L"" );
            }
            sss = sss.Trim( );
            strID = sss;
            bResult = TRUE;
            break;
          }
        }
      }
    }
    nCnt--;
  } while ( nCnt > 0 );
  TRACE( L"WriteDeviceID:%d time(s)\r\n", TEST_TIMES - nCnt );
  return bResult;
  return 0;
}






std::vector<CString> PC2MCUlib::extractSubstrings( const CString & input, const CString & startString ) {
  std::vector<CString> substrings;
  const CString DELIMITER = L" *CS";

  // Find the start position of the first substring
  int startPos = input.Find( startString );
  while ( startPos != -1 ) {
    // Find the end position of the substring
    int endPos = input.Find( DELIMITER, startPos );
    if ( endPos != -1 ) {
      // Extract the substring

      int length = endPos - startPos - startString.GetLength( );
      if ( length > 0 ) {
        CString substring = input.Mid( startPos + startString.GetLength( ), length );
        substrings.push_back( substring );
      }
      //CString substring = input.Mid(startPos + startString.GetLength(), endPos - startPos - startString.GetLength());

      //// Add the substring to the vector
      //substrings.push_back(substring);

      // Find the start position of the next substring
      startPos = input.Find( startString, endPos );
    }
    else {
      // If no more occurrences are found, break the loop
      break;
    }
  }


  return substrings;
}



//BOOL CStringToDoubleVector(const CString& inputString, std::vector<double>& result)
//{
//	// Convert CString to std::wstring
//	std::wstring strInputString(inputString);
//
//	// Use std::wstringstream to split the string
//	std::wstringstream ss(strInputString);
//	std::wstring token;
//
//	while (std::getline(ss, token, L','))
//	{
//		// Use std::wistringstream to convert each substring to a double
//		// Remove leading and trailing spaces from the token
//		token.erase(0, token.find_first_not_of(L" \t\n\r\f\v")); // leading spaces
//		token.erase(token.find_last_not_of(L" \t\n\r\f\v") + 1); // trailing spaces
//		std::wistringstream iss(token);
//		double value;
//
//		// Check if the entire substring was successfully converted to a double
//		if (iss >> value)
//		{
//			result.push_back(value);
//		}
//		else
//		{
//			// Conversion failed; the substring is not a valid double
//			return false;
//		}
//	}
//
//	// All substrings successfully converted to doubles
//	return true;
//}

BOOL PC2MCUlib::CStringToDoubleVector( const CString & inputString, std::vector<double> & result )
{
  // Check for empty input string
  if ( inputString.IsEmpty( ) ) {
    WriteLogFile( L"The input string is empty" );
    // Handle empty string case (return false or handle as needed)
    return false;
  }

  // Convert CString to std::wstring and remove spaces
  std::wstring strInputString( inputString );
  strInputString.erase( std::remove_if( strInputString.begin( ), strInputString.end( ), ::isspace ), strInputString.end( ) );

  // Use std::wstringstream to split the string
  std::wstringstream ss( strInputString );
  std::wstring token;

  while ( std::getline( ss, token, L',' ) )
  {
    // Use std::wistringstream to convert each substring to a double
    std::wistringstream iss( token );
    double value;

    // Check if the entire substring was successfully converted to a double
    if ( iss >> value )
    {
      result.push_back( value );
    }
    else
    {
      CString errorMessage;
      errorMessage.Format( L"Character that cannot be converted to a double: %s", token.c_str( ) );
      WriteLogFile( errorMessage );
      // Conversion failed; the substring is not a valid double
      return false;
    }
  }

  // All substrings successfully converted to doubles
  return true;
}


BOOL PC2MCUlib::RadarDataTest( std::vector<double> & strID, const CString & command, const CString & strStartString )
{
  int nCnt = TEST_TIMES;
  const int MAX_RECORDS = 14;
  const int VECTOR_SIZE = 22;
  const int SLEEP_TIME = 3000;
  const int MAX_RETRY = 5;
  CString strTmp;
  BOOL bResult = FALSE;
  int nLength = 0;
  int nFindToken = 0;
  strID.clear( );
  std::vector<double> threeElement_oneRecord;
  std::vector<double> eachRecord;
  std::vector<size_t> indicesToExtract = { 10, 11, 12 };
  std::vector<std::vector<double>> threeElementsAllRecords;
  do
  {
    if ( SendCmdDataToSOC( command ) == FALSE ) {
      nCnt--;
      bResult = FALSE;
      Sleep( SLEEP_TIME );
      continue;
    }

    Sleep( SLEEP_TIME );
    strTmp.Empty( );
    if ( ReadDataFromSOC( strTmp ) == FALSE )
    {
      Sleep( SLEEP_TIME );
      bResult = FALSE;
      nCnt--;
      continue;
    }

    nLength = strTmp.GetLength( );
    if ( nLength != 0 )
    {
      if ( strTmp.Find( command ) == -1 ) {
        bResult = FALSE;
        nCnt--;
        continue;
      }
      std::vector<CString> StrDataTest;
      std::vector<CString> StrTmpDataTest;
      StrDataTest = extractSubstrings( strTmp, strStartString );

      int retry = MAX_RETRY;
      int readMaximum = 10;

      while ( StrDataTest.size( ) < MAX_RECORDS && retry > 0 && readMaximum > 0 ) {
        strTmp.Empty( );

        if ( !ReadDataFromSOC( strTmp ) ) {
          Sleep( SLEEP_TIME );
          retry--;
          readMaximum--;
          continue;
        }

        StrTmpDataTest = extractSubstrings( strTmp, strStartString );

        if ( !StrTmpDataTest.empty( ) ) {
          StrDataTest.insert( StrDataTest.end( ), StrTmpDataTest.begin( ), StrTmpDataTest.end( ) );
        }
        else {
          retry--;
        }

        readMaximum--;
        Sleep( SLEEP_TIME );
      }



      for ( const CString & substring : StrDataTest )
      {
        eachRecord.clear( );
        threeElement_oneRecord.clear( );
        if ( CStringToDoubleVector( substring, eachRecord ) ) {
          //WriteLogFile(L"CStringToDoubleVector\n");

          int size = eachRecord.size( );
          if ( eachRecord.size( ) == VECTOR_SIZE ) {
            bool elementIsZero = true;
            for ( const auto & index : indicesToExtract ) {
              if ( eachRecord [ index ] != 0.0 ) {
                elementIsZero = false;
                break;
              }
            }

            if ( !elementIsZero ) {
              for ( size_t index : indicesToExtract )
              {
                threeElement_oneRecord.push_back( eachRecord [ index ] );
              }
              threeElementsAllRecords.push_back( threeElement_oneRecord );
            }
          }
        }
      }



      if ( threeElementsAllRecords.size( ) > MAX_RECORDS ) {
        threeElementsAllRecords.resize( MAX_RECORDS );
      }

      if ( threeElementsAllRecords.size( ) > 0 ) {
        size_t vectorSize = threeElementsAllRecords.size( );
        size_t elementSize = threeElementsAllRecords [ 0 ].size( ); // Assuming all inner vectors have the same size
        std::vector<double> averages( elementSize, 0.0 ); // 
        for ( const auto & vec : threeElementsAllRecords ) {
          for ( size_t i = 0; i < elementSize; ++i ) {
            averages [ i ] += vec [ i ];
          }
        }
        for ( size_t i = 0; i < elementSize; i++ ) {
          averages [ i ] /= static_cast< double >( vectorSize );
        }
        averages [ 1 ] = log10( ( averages [ 1 ] ) ) * 10;
        strID = averages;
        bResult = TRUE;
        break;
      }
      else bResult = FALSE;
      // Calculate the average for each column
    }
    nCnt--;
  } while ( nCnt > 0 );
  TRACE( L"Radartest:%d time(s)\r\n", TEST_TIMES - nCnt );
  return bResult;
}




BOOL PC2MCUlib::RadarDataTest( double & dValue, const CString & command, const CString & strStartString, const int requestIndx )
{
  int nCnt = TEST_TIMES;
  CString strTmp;
  BOOL bResult = FALSE;
  int nLength = 0;
  int nFindToken = 0;
  std::vector<double> radarResult;
  std::vector<double> doubleVector;
  do
  {
    if ( SendCmdDataToSOC( command ) == FALSE ) {
      Sleep( 500 );
      nCnt--;
      continue;

    }
    Sleep( 1500 );
    strTmp.Empty( );
    if ( ReadDataFromSOC( strTmp ) == FALSE )
    {
      Sleep( 500 );
      nCnt--;
      continue;
    }

    nLength = strTmp.GetLength( );
    std::vector<double> result;


    if ( nLength != 0 )
    {
      std::vector<CString> StrDataTest;
      std::vector<CString> StrTmpDataTest;
      StrDataTest = extractSubstrings( strTmp, strStartString );
      int retry = 5;
      while ( StrDataTest.size( ) < 14 ) {

        if ( ReadDataFromSOC( strTmp ) == FALSE )
        {
          Sleep( 500 );
          retry--;
          continue;
        }
        else {
          StrTmpDataTest = extractSubstrings( strTmp, strStartString );
          StrDataTest.insert( StrDataTest.end( ), StrTmpDataTest.begin( ), StrTmpDataTest.end( ) );
        }
        Sleep( 500 );
        retry--;
        if ( retry == 0 ) {
          break;
        }
      }



      for ( const CString & substring : StrDataTest )
      {
        result.clear( );
        radarResult.clear( );

        if ( CStringToDoubleVector( substring, result ) ) {
          if ( result.size( ) == 22 && result [ requestIndx ] != 0 ) {

            {
              doubleVector.push_back( result [ requestIndx ] );
            }
          }
        }

        if ( doubleVector.size( ) > 14 ) {
          doubleVector.erase( doubleVector.begin( ), doubleVector.begin( ) + ( doubleVector.size( ) - 14 ) );
        }

        if ( doubleVector.size( ) > 0 ) {
          size_t vectorSize = doubleVector.size( );
          double averages = 0;

          for ( const auto & vec : doubleVector ) {
            averages += vec;
          }
          averages /= static_cast< double >( vectorSize );
          dValue = averages;
          bResult = TRUE;
          break;
        }
        // Calculate the average for each column
      }
    }
    TRACE( L"Radartest:%d time(s)\r\n", TEST_TIMES - nCnt );
    return bResult;

  } while ( nCnt > 0 );

  return 0;
}

// current use the functions, 
BOOL PC2MCUlib::RadarDataTest( std::vector<double> & strID0, std::vector<double> & strID1, std::vector<double> & strID2, std::vector<double> & strID3, const CString & command, const CString & strStartString )
{
  int nCnt = TEST_TIMES;
  const int MAX_RECORDS = 30;
  const int VECTOR_SIZE = 22;
  const int SLEEP_TIME = 1000;
  const int MAX_RETRY = 5;
  CString strTmp;
  BOOL bResult = FALSE;

  // Clear all four output vectors at the start
  strID0.clear( );
  strID1.clear( );
  strID2.clear( );
  strID3.clear( );

  // Use separate vectors for each of the four records
  std::vector<double> rangeRecords0, powerRecords0, angleRecords0;
  std::vector<double> rangeRecords1, powerRecords1, angleRecords1;
  std::vector<double> rangeRecords2, powerRecords2, angleRecords2;
  std::vector<double> rangeRecords3, powerRecords3, angleRecords3;

  // Indices for the four sets of data
  std::vector<size_t> indicesToExtract0 = { 10, 11, 12 };
  std::vector<size_t> indicesToExtract1 = { 13, 14, 15 };
  std::vector<size_t> indicesToExtract2 = { 16, 17, 18 };
  std::vector<size_t> indicesToExtract3 = { 19, 20, 21 };

  do
  {
    if ( SendCmdDataToSOC( command ) == FALSE ) {
      nCnt--;
      bResult = FALSE;
      Sleep( SLEEP_TIME );
      continue;
    }

    Sleep( SLEEP_TIME );
    strTmp.Empty( );
    if ( ReadDataFromSOC( strTmp ) == FALSE || strTmp == L"" )
    {
      Sleep( SLEEP_TIME );
      bResult = FALSE;
      nCnt--;
      continue;
    }

    if ( strTmp.GetLength( ) != 0 && strTmp.Find( command ) != -1 )
    {
      std::vector<CString> StrDataTest = extractSubstrings( strTmp, strStartString );
      int retry = MAX_RETRY;
      int readMaximum = 10;

      while ( StrDataTest.size( ) < MAX_RECORDS && retry > 0 && readMaximum > 0 ) {
        strTmp.Empty( );

        if ( !ReadDataFromSOC( strTmp ) ) {
          Sleep( SLEEP_TIME );
          retry--;
          readMaximum--;
          continue;
        }

        std::vector<CString> StrTmpDataTest = extractSubstrings( strTmp, strStartString );
        if ( !StrTmpDataTest.empty( ) ) {
          StrDataTest.insert( StrDataTest.end( ), StrTmpDataTest.begin( ), StrTmpDataTest.end( ) );
        }
        else {
          retry--;
        }

        readMaximum--;
        Sleep( SLEEP_TIME );
      }

      // Loop to extract and populate all four sets of vectors
      for ( const CString & substring : StrDataTest )
      {
        std::vector<double> eachRecord;
        if ( CStringToDoubleVector( substring, eachRecord ) && eachRecord.size( ) == VECTOR_SIZE ) {
          // Extract data for the four sets
          if ( eachRecord [ 10 ] != 0.0 || eachRecord [ 11 ] != 0.0 || eachRecord [ 12 ] != 0.0 ) {
            rangeRecords0.push_back( eachRecord [ 10 ] );
            powerRecords0.push_back( eachRecord [ 11 ] );
            angleRecords0.push_back( eachRecord [ 12 ] );
          }
          if ( eachRecord [ 13 ] != 0.0 || eachRecord [ 14 ] != 0.0 || eachRecord [ 15 ] != 0.0 ) {
            rangeRecords1.push_back( eachRecord [ 13 ] );
            powerRecords1.push_back( eachRecord [ 14 ] );
            angleRecords1.push_back( eachRecord [ 15 ] );
          }
          if ( eachRecord [ 16 ] != 0.0 || eachRecord [ 17 ] != 0.0 || eachRecord [ 18 ] != 0.0 ) {
            rangeRecords2.push_back( eachRecord [ 16 ] );
            powerRecords2.push_back( eachRecord [ 17 ] );
            angleRecords2.push_back( eachRecord [ 18 ] );
          }
          if ( eachRecord [ 19 ] != 0.0 || eachRecord [ 20 ] != 0.0 || eachRecord [ 21 ] != 0.0 ) {
            rangeRecords3.push_back( eachRecord [ 19 ] );
            powerRecords3.push_back( eachRecord [ 20 ] );
            angleRecords3.push_back( eachRecord [ 21 ] );
          }
        }
      }

      // A helper lambda to calculate and populate the output vectors
      auto calculateAndPopulate = [ & ] ( std::vector<double> & outVec, const std::vector<double> & rangeVec, const std::vector<double> & powerVec, const std::vector<double> & angleVec ) {
        if ( !rangeVec.empty( ) ) {
          double numRecords = static_cast< double >( rangeVec.size( ) );
          double avgRange = std::accumulate( rangeVec.begin( ), rangeVec.end( ), 0.0 ) / numRecords;
          double avgPower = std::accumulate( powerVec.begin( ), powerVec.end( ), 0.0 ) / numRecords;
          double avgAngle = std::accumulate( angleVec.begin( ), angleVec.end( ), 0.0 ) / numRecords;

          // Apply log10 only to the power average
          avgPower = log10( avgPower ) * 10;

          outVec.push_back( avgRange );
          outVec.push_back( avgPower );
          outVec.push_back( avgAngle );
        }
      };

      // Call the helper for each of the four sets
      calculateAndPopulate( strID0, rangeRecords0, powerRecords0, angleRecords0 );
      calculateAndPopulate( strID1, rangeRecords1, powerRecords1, angleRecords1 );
      calculateAndPopulate( strID2, rangeRecords2, powerRecords2, angleRecords2 );
      calculateAndPopulate( strID3, rangeRecords3, powerRecords3, angleRecords3 );

      // Check if any of the result vectors were populated
      if ( !strID0.empty( ) || !strID1.empty( ) || !strID2.empty( ) || !strID3.empty( ) ) {
        bResult = TRUE;
        break;
      }
      else {
        bResult = FALSE;
      }
    }
    else {
      bResult = FALSE;
    }
    nCnt--;
  } while ( nCnt > 0 );

  TRACE( L"Radartest:%d time(s)\r\n", TEST_TIMES - nCnt );
  return bResult;
}



BOOL PC2MCUlib::RadarDataTest( std::vector<double> & strID0, std::vector<double> & strID1, std::vector<double> & strID2, const CString & command, const CString & strStartString )
{

  int nCnt = TEST_TIMES;
  const int MAX_RECORDS = 30;
  const int VECTOR_SIZE = 19;
  const int SLEEP_TIME = 3000;
  const int MAX_RETRY = 5;
  CString strTmp;
  BOOL bResult = FALSE;

  // Clear all three output vectors at the start
  strID0.clear( );
  strID1.clear( );
  strID2.clear( );

  // Use separate vectors for each of the three records
  std::vector<double> rangeRecords0, powerRecords0, angleRecords0;
  std::vector<double> rangeRecords1, powerRecords1, angleRecords1;
  std::vector<double> rangeRecords2, powerRecords2, angleRecords2;

  // Indices for the three sets of data
  std::vector<size_t> indicesToExtract0 = { 10, 11, 12 };
  std::vector<size_t> indicesToExtract1 = { 13, 14, 15 };
  std::vector<size_t> indicesToExtract2 = { 16, 17, 18 };



  do
  {
    // 1. Send command and handle errors
    if ( SendCmdDataToSOC( command ) == FALSE ) {
      nCnt--;
      bResult = FALSE;
      Sleep( SLEEP_TIME );
      continue;
    }

    // 2. Read data and handle empty or failed reads
    Sleep( SLEEP_TIME );
    strTmp.Empty( );
    if ( ReadDataFromSOC( strTmp ) == FALSE || strTmp.IsEmpty( ) )
    {
      Sleep( SLEEP_TIME );
      bResult = FALSE;
      nCnt--;
      continue;
    }

    if ( strTmp.Find( command ) != -1 )
    {
      std::vector<CString> StrDataTest = extractSubstrings( strTmp, strStartString );
      int retry = MAX_RETRY;
      int readMaximum = 10;

      // 3. Keep reading until we get MAX_RECORDS or hit max retries
      while ( StrDataTest.size( ) < MAX_RECORDS && retry > 0 && readMaximum > 0 ) {
        strTmp.Empty( );

        if ( !ReadDataFromSOC( strTmp ) ) {
          Sleep( SLEEP_TIME );
          retry--;
          readMaximum--;
          continue;
        }

        std::vector<CString> StrTmpDataTest = extractSubstrings( strTmp, strStartString );
        if ( !StrTmpDataTest.empty( ) ) {
          StrDataTest.insert( StrDataTest.end( ), StrTmpDataTest.begin( ), StrTmpDataTest.end( ) );
        }
        else {
          retry--;
        }

        readMaximum--;
        Sleep( SLEEP_TIME );
      }

      // 4. Extract and populate the three sets of vectors
      for ( const CString & substring : StrDataTest )
      {
        std::vector<double> eachRecord;
        if ( CStringToDoubleVector( substring, eachRecord ) && eachRecord.size( ) == VECTOR_SIZE ) {
          // Extract data for the three sets
          if ( eachRecord [ 10 ] != 0.0 || eachRecord [ 11 ] != 0.0 || eachRecord [ 12 ] != 0.0 ) {
            rangeRecords0.push_back( eachRecord [ 10 ] );
            powerRecords0.push_back( eachRecord [ 11 ] );
            angleRecords0.push_back( eachRecord [ 12 ] );
          }
          if ( eachRecord [ 13 ] != 0.0 || eachRecord [ 14 ] != 0.0 || eachRecord [ 15 ] != 0.0 ) {
            rangeRecords1.push_back( eachRecord [ 13 ] );
            powerRecords1.push_back( eachRecord [ 14 ] );
            angleRecords1.push_back( eachRecord [ 15 ] );
          }
          if ( eachRecord [ 16 ] != 0.0 || eachRecord [ 17 ] != 0.0 || eachRecord [ 18 ] != 0.0 ) {
            rangeRecords2.push_back( eachRecord [ 16 ] );
            powerRecords2.push_back( eachRecord [ 17 ] );
            angleRecords2.push_back( eachRecord [ 18 ] );
          }
        }
      }




      // 8. Extract only 16 middle records from each vector, then calculate averages

     // Extract 16 middle records for ID0
      std::vector<double> middle16Range0, middle16Power0, middle16Angle0;
      if ( rangeRecords0.size( ) >= 16 ) {
        size_t totalRecords = rangeRecords0.size( );
        size_t middleStart = ( totalRecords - 16 ) / 2;
        size_t middleEnd = middleStart + 16;

        middle16Range0.assign( rangeRecords0.begin( ) + middleStart, rangeRecords0.begin( ) + middleEnd );
        middle16Power0.assign( powerRecords0.begin( ) + middleStart, powerRecords0.begin( ) + middleEnd );
        middle16Angle0.assign( angleRecords0.begin( ) + middleStart, angleRecords0.begin( ) + middleEnd );

        TRACE( L"ID0: Extracted 16 middle records from %d total (index %d to %d)\r\n",
               totalRecords, middleStart, middleEnd - 1 );
      }

      // Extract 16 middle records for ID1
      std::vector<double> middle16Range1, middle16Power1, middle16Angle1;
      if ( rangeRecords1.size( ) >= 16 ) {
        size_t totalRecords = rangeRecords1.size( );
        size_t middleStart = ( totalRecords - 16 ) / 2;
        size_t middleEnd = middleStart + 16;

        middle16Range1.assign( rangeRecords1.begin( ) + middleStart, rangeRecords1.begin( ) + middleEnd );
        middle16Power1.assign( powerRecords1.begin( ) + middleStart, powerRecords1.begin( ) + middleEnd );
        middle16Angle1.assign( angleRecords1.begin( ) + middleStart, angleRecords1.begin( ) + middleEnd );

        TRACE( L"ID1: Extracted 16 middle records from %d total (index %d to %d)\r\n",
               totalRecords, middleStart, middleEnd - 1 );
      }

      // Extract 16 middle records for ID2
      std::vector<double> middle16Range2, middle16Power2, middle16Angle2;
      if ( rangeRecords2.size( ) >= 16 ) {
        size_t totalRecords = rangeRecords2.size( );
        size_t middleStart = ( totalRecords - 16 ) / 2;
        size_t middleEnd = middleStart + 16;

        middle16Range2.assign( rangeRecords2.begin( ) + middleStart, rangeRecords2.begin( ) + middleEnd );
        middle16Power2.assign( powerRecords2.begin( ) + middleStart, powerRecords2.begin( ) + middleEnd );
        middle16Angle2.assign( angleRecords2.begin( ) + middleStart, angleRecords2.begin( ) + middleEnd );

        TRACE( L"ID2: Extracted 16 middle records from %d total (index %d to %d)\r\n",
               totalRecords, middleStart, middleEnd - 1 );
      }


      // Now calculate and populate using ONLY the 16 middle records
      auto calculateAndPopulate = [ & ]( std::vector<double> & outVec,
                                         const std::vector<double> & rangeVec,
                                         const std::vector<double> & powerVec,
                                         const std::vector<double> & angleVec,
                                         const CString & idName ) {
                                           if ( rangeVec.empty( ) ) {
                                             TRACE( L"%s: No records after extraction\r\n", idName );
                                             return;
                                           }

                                           double avgRange = std::accumulate( rangeVec.begin( ), rangeVec.end( ), 0.0 ) / rangeVec.size( );
                                           double avgPower = std::accumulate( powerVec.begin( ), powerVec.end( ), 0.0 ) / powerVec.size( );
                                           double avgAngle = std::accumulate( angleVec.begin( ), angleVec.end( ), 0.0 ) / angleVec.size( );

                                         

                                           outVec.push_back( avgRange );
                                           outVec.push_back( avgPower );
                                           outVec.push_back( avgAngle );

                                           TRACE( L"%s: Averaged %d records - Range: %.2f, Power: %.2f, Angle: %.2f\r\n",
                                                  idName, rangeVec.size( ), avgRange, avgPower, avgAngle );
      };

      // Use the extracted 16 middle records for calculation
      calculateAndPopulate( strID0, middle16Range0, middle16Power0, middle16Angle0, L"ID0" );
      calculateAndPopulate( strID1, middle16Range1, middle16Power1, middle16Angle1, L"ID1" );
      calculateAndPopulate( strID2, middle16Range2, middle16Power2, middle16Angle2, L"ID2" );

      // 6. Check if any results were populated
      if ( !strID0.empty( ) || !strID1.empty( ) || !strID2.empty( ) ) {
        bResult = TRUE;
        break;
      }
      else {
        bResult = FALSE;
      }
    }
    else {
      bResult = FALSE;
    }
    nCnt--;
  } while ( nCnt > 0 );

  TRACE( L"Radartest:%d time(s)\r\n", TEST_TIMES - nCnt );
  return bResult;
}




BOOL PC2MCUlib::ReadDeviceID( CString strCmd, CString & strSN )
{
  int nCnt = TEST_TIMES;
  CString strTmp;
  int nLength = 0;
  int nFindEnd = 0;
  int nFindToken = 0;
  int nErrFlag = 0;
  BOOL bResult;
  bResult = FALSE;
  strSN.Empty( );
  do
  {
    SendCmdDataToSOC( strCmd );
    Sleep( 200 );
    if ( ReadDataFromSOC( strTmp ) == FALSE )
    {
      Sleep( MY_READ_WAIT );
      nCnt--;
      continue;
    }
    nLength = strTmp.GetLength( );
    if ( nLength != 0 )
    {
      nFindToken = strTmp.Find( ECU_SN_READ_RESPONSE );
      if ( nFindToken != -1 )
      {
        if ( GetResponseChecksum( strTmp.Right( nLength - nFindToken ), strSN ) )
        {
          strTmp = ECU_SN_READ_RESPONSE;
          nLength = strTmp.GetLength( );
          strSN = strSN.Mid( nLength );
          strSN = strSN.Trim( );
          bResult = TRUE;
          break;
        }
      }
    }
    nCnt--;
  } while ( nCnt > 0 );
  TRACE( L"ReadDeviceID:%d time(s)\r\n", TEST_TIMES - nCnt );
  return bResult;
}
