
// RAD2100ATPTestDlg.h : header file
//
#pragma once
#define ATP_NAME L"RADAR_ATP"
#define ATP_VER L"V1.0.0.4"
#define DISCARD_INIT_SENTENCE 7
#define COLLECT_SIG_SENTENCE 8
#define NO_OF_DCTerm_PerLine 10
#define NO_OF_OBJECT_PerLine 4
#define NO_OF_BANK 2
#define NO_OF_RETRY 1
#define JOB_DELAY_TIME 5000
#define TEST_STOP_TIME 5000
#define CURRENT_RESTART_DURATION 2000
#define CURRENT_RETRY_TIME 3
#define CURRENT_DATA_COUNT 3
#define CURRENT_FACTOR     1000

#include <iterator>
#include <vector>
#include <stdlib.h>
#include <map>
#include <memory>
#include "afxwin.h"
#include "ColorFontStatic.h"
#include "GDM360Command.h"
#include "Markup.h"
#include "PC2MCUlib.h"
#include "MESProcess.h"
#include "PLCCurrent.h"
#include "ThreadPool.h"
#include "thread_pool.hpp"
#include "Resource.h"
#include <Dbt.h>
#include <iostream>
#include <fstream>
#include <filesystem> // Requires C++17 or later, or use <Shlwapi.h> for older MSVC
#include "./json/json.h"
#include <variant>
#include <memory>
#include "Logger.h"
//#include "PC2ESP32.h"
#include "CSetTextDlg.h"
#include <tlhelp32.h>
#include <TlHelp32.h>
#include <Psapi.h>
#include "CControlTestBuzzel.h"
#include <unordered_set>





#pragma comment(lib, "Psapi.lib")
using namespace std;

#define WM_UPDATE_UI			(WM_USER + 200)
#define WM_MCU_VER_RST			(WM_UPDATE_UI + 1)
#define WM_MCU_VER_RST_1		(WM_MCU_VER_RST + 1)
#define WM_MCU_VER_RST_2		(WM_MCU_VER_RST + 2)
#define WM_MCU_VER_RST_3		(WM_MCU_VER_RST + 3)
#define WM_CPU_VER_RST			(WM_MCU_VER_RST_3 + 1)
#define WM_CPU_VER_RST_1		(WM_CPU_VER_RST + 1)
#define WM_CPU_VER_RST_2		(WM_CPU_VER_RST + 2)
#define WM_CPU_VER_RST_3		(WM_CPU_VER_RST + 3)
#define WM_CAN_TEST_RST			(WM_CPU_VER_RST_3 + 1)
#define WM_CAN_TEST_RST_1		(WM_CAN_TEST_RST + 1)
#define WM_CAN_TEST_RST_2		(WM_CAN_TEST_RST + 2)
#define WM_CAN_TEST_RST_3		(WM_CAN_TEST_RST + 3)
#define WM_MIX_TEST_RST			(WM_CAN_TEST_RST_3 + 1)
#define WM_MIX_TEST_RST_1		(WM_MIX_TEST_RST + 1)
#define WM_MIX_TEST_RST_2		(WM_MIX_TEST_RST + 2)
#define WM_MIX_TEST_RST_3		(WM_MIX_TEST_RST + 3)
#define WM_ATP_MODE_RST			(WM_MIX_TEST_RST_3 + 1)
#define WM_ATP_MODE_RST_1		(WM_ATP_MODE_RST + 1)
#define WM_ATP_MODE_RST_2		(WM_ATP_MODE_RST + 2)
#define WM_ATP_MODE_RST_3		(WM_ATP_MODE_RST + 3)
#define WM_ATP_EXIT_RST			(WM_ATP_MODE_RST_3 + 1)
#define WM_ATP_EXIT_RST_1		(WM_ATP_EXIT_RST + 1)
#define WM_ATP_EXIT_RST_2		(WM_ATP_EXIT_RST + 2)
#define WM_ATP_EXIT_RST_3		(WM_ATP_EXIT_RST + 3)
#define WM_ST_DATACOLLECT_RST	(WM_ATP_EXIT_RST_3 + 1)
#define WM_ST_DATACOLLECT_RST_1	(WM_ST_DATACOLLECT_RST + 1)
#define WM_ST_DATACOLLECT_RST_2	(WM_ST_DATACOLLECT_RST + 2)
#define WM_ST_DATACOLLECT_RST_3	(WM_ST_DATACOLLECT_RST + 3)
#define WM_ST_BANK0_RST			(WM_ST_DATACOLLECT_RST_3 + 1)
#define WM_ST_BANK0_RST_1		(WM_ST_BANK0_RST + 1)
#define WM_ST_BANK0_RST_2		(WM_ST_BANK0_RST + 2)
#define WM_ST_BANK0_RST_3		(WM_ST_BANK0_RST + 3)
#define WM_ST_BANK1_RST			(WM_ST_BANK0_RST_3 + 1)
#define WM_ST_BANK1_RST_1		(WM_ST_BANK1_RST + 1)
#define WM_ST_BANK1_RST_2		(WM_ST_BANK1_RST + 2)
#define WM_ST_BANK1_RST_3		(WM_ST_BANK1_RST + 3)
#define WM_ST_POS_0_0_RST		(WM_ST_BANK1_RST_3 + 1)
#define WM_ST_POS_0_0_RST_1		(WM_ST_POS_0_0_RST + 1)
#define WM_ST_POS_0_0_RST_2		(WM_ST_POS_0_0_RST + 2)
#define WM_ST_POS_0_0_RST_3		(WM_ST_POS_0_0_RST + 3)
#define WM_ST_POS_0_1_RST		(WM_ST_POS_0_0_RST_3 + 1)
#define WM_ST_POS_0_1_RST_1		(WM_ST_POS_0_1_RST + 1)
#define WM_ST_POS_0_1_RST_2		(WM_ST_POS_0_1_RST + 2)
#define WM_ST_POS_0_1_RST_3		(WM_ST_POS_0_1_RST + 3)
#define WM_ST_POS_0_2_RST		(WM_ST_POS_0_1_RST_3 + 1)
#define WM_ST_POS_0_2_RST_1		(WM_ST_POS_0_2_RST + 1)
#define WM_ST_POS_0_2_RST_2		(WM_ST_POS_0_2_RST + 2)
#define WM_ST_POS_0_2_RST_3		(WM_ST_POS_0_2_RST + 3)
#define WM_ST_POS_0_3_RST		(WM_ST_POS_0_2_RST_3 + 1)
#define WM_ST_POS_0_3_RST_1		(WM_ST_POS_0_3_RST + 1)
#define WM_ST_POS_0_3_RST_2		(WM_ST_POS_0_3_RST + 2)
#define WM_ST_POS_0_3_RST_3		(WM_ST_POS_0_3_RST + 3)
#define WM_ST_POS_1_0_RST		(WM_ST_POS_0_3_RST_3 + 1)
#define WM_ST_POS_1_0_RST_1		(WM_ST_POS_1_0_RST + 1)
#define WM_ST_POS_1_0_RST_2		(WM_ST_POS_1_0_RST + 2)
#define WM_ST_POS_1_0_RST_3		(WM_ST_POS_1_0_RST + 3)
#define WM_ST_POS_1_1_RST		(WM_ST_POS_1_0_RST_3 + 1)
#define WM_ST_POS_1_1_RST_1		(WM_ST_POS_1_1_RST + 1)
#define WM_ST_POS_1_1_RST_2		(WM_ST_POS_1_1_RST + 2)
#define WM_ST_POS_1_1_RST_3		(WM_ST_POS_1_1_RST + 3)
#define WM_ST_POS_1_2_RST		(WM_ST_POS_1_1_RST_3 + 1)
#define WM_ST_POS_1_2_RST_1		(WM_ST_POS_1_2_RST + 1)
#define WM_ST_POS_1_2_RST_2		(WM_ST_POS_1_2_RST + 2)
#define WM_ST_POS_1_2_RST_3		(WM_ST_POS_1_2_RST + 3)
#define WM_ST_POS_1_3_RST		(WM_ST_POS_1_2_RST_3 + 1)
#define WM_ST_POS_1_3_RST_1		(WM_ST_POS_1_3_RST + 1)
#define WM_ST_POS_1_3_RST_2		(WM_ST_POS_1_3_RST + 2)
#define WM_ST_POS_1_3_RST_3		(WM_ST_POS_1_3_RST + 3)
#define WM_ST_ANG_0_0_RST		(WM_ST_POS_1_3_RST_3 + 1)
#define WM_ST_ANG_0_0_RST_1		(WM_ST_ANG_0_0_RST + 1)
#define WM_ST_ANG_0_0_RST_2		(WM_ST_ANG_0_0_RST + 2)
#define WM_ST_ANG_0_0_RST_3		(WM_ST_ANG_0_0_RST + 3)
#define WM_ST_ANG_0_1_RST		(WM_ST_ANG_0_0_RST_3 + 1)
#define WM_ST_ANG_0_1_RST_1		(WM_ST_ANG_0_1_RST + 1)
#define WM_ST_ANG_0_1_RST_2		(WM_ST_ANG_0_1_RST + 2)
#define WM_ST_ANG_0_1_RST_3		(WM_ST_ANG_0_1_RST + 3)
#define WM_ST_ANG_0_2_RST		(WM_ST_ANG_0_1_RST_3 + 1)
#define WM_ST_ANG_0_2_RST_1		(WM_ST_ANG_0_2_RST + 1)
#define WM_ST_ANG_0_2_RST_2		(WM_ST_ANG_0_2_RST + 2)
#define WM_ST_ANG_0_2_RST_3		(WM_ST_ANG_0_2_RST + 3)
#define WM_ST_ANG_0_3_RST		(WM_ST_ANG_0_2_RST_3 + 1)
#define WM_ST_ANG_0_3_RST_1		(WM_ST_ANG_0_3_RST + 1)
#define WM_ST_ANG_0_3_RST_2		(WM_ST_ANG_0_3_RST + 2)
#define WM_ST_ANG_0_3_RST_3		(WM_ST_ANG_0_3_RST + 3)
#define WM_ST_ANG_1_0_RST		(WM_ST_ANG_0_3_RST_3 + 1)
#define WM_ST_ANG_1_0_RST_1		(WM_ST_ANG_1_0_RST + 1)
#define WM_ST_ANG_1_0_RST_2		(WM_ST_ANG_1_0_RST + 2)
#define WM_ST_ANG_1_0_RST_3		(WM_ST_ANG_1_0_RST + 3)
#define WM_ST_ANG_1_1_RST		(WM_ST_ANG_1_0_RST_3 + 1)
#define WM_ST_ANG_1_1_RST_1		(WM_ST_ANG_1_1_RST + 1)
#define WM_ST_ANG_1_1_RST_2		(WM_ST_ANG_1_1_RST + 2)
#define WM_ST_ANG_1_1_RST_3		(WM_ST_ANG_1_1_RST + 3)
#define WM_ST_ANG_1_2_RST		(WM_ST_ANG_1_1_RST_3 + 1)
#define WM_ST_ANG_1_2_RST_1		(WM_ST_ANG_1_2_RST + 1)
#define WM_ST_ANG_1_2_RST_2		(WM_ST_ANG_1_2_RST + 2)
#define WM_ST_ANG_1_2_RST_3		(WM_ST_ANG_1_2_RST + 3)
#define WM_ST_ANG_1_3_RST		(WM_ST_ANG_1_2_RST_3 + 1)
#define WM_ST_ANG_1_3_RST_1		(WM_ST_ANG_1_3_RST + 1)
#define WM_ST_ANG_1_3_RST_2		(WM_ST_ANG_1_3_RST + 2)
#define WM_ST_ANG_1_3_RST_3		(WM_ST_ANG_1_3_RST + 3)
#define WM_ST_CNO_0_0_RST		(WM_ST_ANG_1_3_RST_3 + 1)
#define WM_ST_CNO_0_0_RST_1		(WM_ST_CNO_0_0_RST + 1)
#define WM_ST_CNO_0_0_RST_2		(WM_ST_CNO_0_0_RST + 2)
#define WM_ST_CNO_0_0_RST_3		(WM_ST_CNO_0_0_RST + 3)
#define WM_ST_CNO_0_1_RST		(WM_ST_CNO_0_0_RST_3 + 1)
#define WM_ST_CNO_0_1_RST_1		(WM_ST_CNO_0_1_RST + 1)
#define WM_ST_CNO_0_1_RST_2		(WM_ST_CNO_0_1_RST + 2)
#define WM_ST_CNO_0_1_RST_3		(WM_ST_CNO_0_1_RST + 3)
#define WM_ST_CNO_0_2_RST		(WM_ST_CNO_0_1_RST_3 + 1)
#define WM_ST_CNO_0_2_RST_1		(WM_ST_CNO_0_2_RST + 1)
#define WM_ST_CNO_0_2_RST_2		(WM_ST_CNO_0_2_RST + 2)
#define WM_ST_CNO_0_2_RST_3		(WM_ST_CNO_0_2_RST + 3)
#define WM_ST_CNO_0_3_RST		(WM_ST_CNO_0_2_RST_3 + 1)
#define WM_ST_CNO_0_3_RST_1		(WM_ST_CNO_0_3_RST + 1)
#define WM_ST_CNO_0_3_RST_2		(WM_ST_CNO_0_3_RST + 2)
#define WM_ST_CNO_0_3_RST_3		(WM_ST_CNO_0_3_RST + 3)
#define WM_ST_CNO_1_0_RST		(WM_ST_CNO_0_3_RST_3 + 1)
#define WM_ST_CNO_1_0_RST_1		(WM_ST_CNO_1_0_RST + 1)
#define WM_ST_CNO_1_0_RST_2		(WM_ST_CNO_1_0_RST + 2)
#define WM_ST_CNO_1_0_RST_3		(WM_ST_CNO_1_0_RST + 3)
#define WM_ST_CNO_1_1_RST		(WM_ST_CNO_1_0_RST_3 + 1)
#define WM_ST_CNO_1_1_RST_1		(WM_ST_CNO_1_1_RST + 1)
#define WM_ST_CNO_1_1_RST_2		(WM_ST_CNO_1_1_RST + 2)
#define WM_ST_CNO_1_1_RST_3		(WM_ST_CNO_1_1_RST + 3)
#define WM_ST_CNO_1_2_RST		(WM_ST_CNO_1_1_RST_3 + 1)
#define WM_ST_CNO_1_2_RST_1		(WM_ST_CNO_1_2_RST + 1)
#define WM_ST_CNO_1_2_RST_2		(WM_ST_CNO_1_2_RST + 2)
#define WM_ST_CNO_1_2_RST_3		(WM_ST_CNO_1_2_RST + 3)
#define WM_ST_CNO_1_3_RST		(WM_ST_CNO_1_2_RST_3 + 1)
#define WM_ST_CNO_1_3_RST_1		(WM_ST_CNO_1_3_RST + 1)
#define WM_ST_CNO_1_3_RST_2		(WM_ST_CNO_1_3_RST + 2)
#define WM_ST_CNO_1_3_RST_3		(WM_ST_CNO_1_3_RST + 3)
#define WM_ST_EXIT_RST			(WM_ST_CNO_1_3_RST_3 + 1)
#define WM_ST_EXIT_RST_1		(WM_ST_EXIT_RST + 1)
#define WM_ST_EXIT_RST_2		(WM_ST_EXIT_RST + 2)
#define WM_ST_EXIT_RST_3		(WM_ST_EXIT_RST + 3)
#define WM_LED_RST		        (WM_ST_EXIT_RST_3 + 1)
#define WM_LED_RST_1            (WM_LED_RST + 1)
#define WM_LED_RST_2            (WM_LED_RST + 2)
#define WM_LED_RST_3            (WM_LED_RST + 3)
#define WM_SPEAKER_RST		    (WM_LED_RST_3 + 1)
#define WM_SPEAKER_RST_1        (WM_SPEAKER_RST + 1)
#define WM_SPEAKER_RST_2        (WM_SPEAKER_RST + 2)
#define WM_SPEAKER_RST_3        (WM_SPEAKER_RST + 3)



#define WM_REQ_ACTIVE_CURRENT_ERROR (WM_SPEAKER_RST_3 + 1)
#define WM_REQ_DARK_CURRENT_ERROR	(WM_REQ_ACTIVE_CURRENT_ERROR + 1)
#define WM_ACTIVE_CURRENT_RST   (WM_REQ_DARK_CURRENT_ERROR + 1)
#define WM_ACTIVE_CURRENT_RST_1	(WM_ACTIVE_CURRENT_RST + 1)
#define WM_ACTIVE_CURRENT_RST_2	(WM_ACTIVE_CURRENT_RST + 2)
#define WM_ACTIVE_CURRENT_RST_3	(WM_ACTIVE_CURRENT_RST + 3)
#define WM_ECU_ACTIVE_CURRENT_RST     (WM_ACTIVE_CURRENT_RST_3 + 1)
#define WM_ECU_ACTIVE_CURRENT_RST_1   (WM_ECU_ACTIVE_CURRENT_RST + 1)
#define WM_ECU_ACTIVE_CURRENT_RST_2   (WM_ECU_ACTIVE_CURRENT_RST + 2)
#define WM_ECU_ACTIVE_CURRENT_RST_3   (WM_ECU_ACTIVE_CURRENT_RST + 3)
#define WM_REQ_FINISH_CURRENT_ERROR (WM_ECU_ACTIVE_CURRENT_RST_3 + 1)
#define WM_REQ_FINISH_CURRENT_ERROR_1 (WM_REQ_FINISH_CURRENT_ERROR + 1)
#define WM_REQ_FINISH_CURRENT_ERROR_2 (WM_REQ_FINISH_CURRENT_ERROR + 2)
#define WM_REQ_FINISH_CURRENT_ERROR_3 (WM_REQ_FINISH_CURRENT_ERROR + 3)
#define WM_CONFIG_VER_RST			(WM_REQ_FINISH_CURRENT_ERROR_3 + 1)
#define WM_CONFIG_VER_RST_1			(WM_CONFIG_VER_RST + 1)
#define WM_CONFIG_VER_RST_1			(WM_CONFIG_VER_RST + 1)
#define WM_CONFIG_VER_RST_2			(WM_CONFIG_VER_RST + 2)
#define WM_CONFIG_VER_RST_3			(WM_CONFIG_VER_RST + 3)
#define WM_WSN_RST					(WM_CONFIG_VER_RST_3 + 1)
#define WM_WSN_RST_1				(WM_WSN_RST + 1)
#define WM_WSN_RST_2				(WM_WSN_RST + 2)
#define WM_WSN_RST_3				(WM_WSN_RST + 3)
#define WM_RSN_RST					(WM_WSN_RST_3 + 1)
#define WM_RSN_RST_1				(WM_RSN_RST + 1)
#define WM_RSN_RST_2				(WM_RSN_RST + 2)
#define WM_RSN_RST_3				(WM_RSN_RST + 3)
#define WM_WID_RST					(WM_RSN_RST_3 + 1)
#define WM_WID_RST_1				(WM_WID_RST + 1)
#define WM_WID_RST_2				(WM_WID_RST + 2)
#define WM_WID_RST_3				(WM_WID_RST + 3)
#define WM_RID_RST					(WM_WID_RST_3 + 1)
#define WM_RID_RST_1				(WM_RID_RST + 1)
#define WM_RID_RST_2				(WM_RID_RST + 2)
#define WM_RID_RST_3				(WM_RID_RST + 3)
#define WM_REQ_CLEAR_CURRENT_ERROR	(WM_RID_RST_3 + 1)
#define WM_GENERAL_ERROR_HADLE		(WM_REQ_CLEAR_CURRENT_ERROR + 1)
#define WM_SPEAKER_OUTPUT_RST        (WM_GENERAL_ERROR_HADLE + 1)
#define WM_SPEAKER_OUTPUT_RST_1      (WM_SPEAKER_OUTPUT_RST + 1)
#define WM_SPEAKER_OUTPUT_RST_2      (WM_SPEAKER_OUTPUT_RST + 2)
#define WM_SPEAKER_OUTPUT_RST_3      (WM_SPEAKER_OUTPUT_RST + 3)
#define WM_ENABLE_SPEAKER_BUTTONS    (WM_SPEAKER_OUTPUT_RST_3 + 1)
#define WM_UPDATE_HISTORY            (WM_ENABLE_SPEAKER_BUTTONS + 1)
#define WM_UPDATE_HISTORY_1          (WM_UPDATE_HISTORY + 1)
#define WM_UPDATE_HISTORY_2          (WM_UPDATE_HISTORY + 2)
#define WM_UPDATE_HISTORY_3          (WM_UPDATE_HISTORY + 3)
#define WM_FLASH_ECU_RST			 (WM_UPDATE_HISTORY_3 + 1)
#define WM_FLASH_ECU_RST_1           (WM_FLASH_ECU_RST + 1)
#define WM_FLASH_ECU_RST_2           (WM_FLASH_ECU_RST + 2)
#define WM_FLASH_ECU_RST_3           (WM_FLASH_ECU_RST + 3)
#define WM_FLASH_RADAR_RST			 (WM_FLASH_ECU_RST_3 + 1)
#define WM_FLASH_RADAR_RST_1         (WM_FLASH_RADAR_RST + 1)
#define WM_FLASH_RADAR_RST_2         (WM_FLASH_RADAR_RST + 2)
#define WM_FLASH_RADAR_RST_3         (WM_FLASH_RADAR_RST + 3)
#define WM_SPEAKER_OUTPUT_FA_RST     (WM_FLASH_RADAR_RST_3 + 1)
#define WM_SPEAKER_OUTPUT_FA_RST_1   (WM_SPEAKER_OUTPUT_FA_RST + 1)
#define WM_SPEAKER_OUTPUT_FA_RST_2   (WM_SPEAKER_OUTPUT_FA_RST + 2)
#define WM_SPEAKER_OUTPUT_FA_RST_3   (WM_SPEAKER_OUTPUT_FA_RST + 3)
#define WM_UPDATE_CURRENT_TEST_ITEM  (WM_SPEAKER_OUTPUT_FA_RST_3 + 1)
#define WM_UPDATE_TEST_ITEM_PROGRESS (WM_UPDATE_CURRENT_TEST_ITEM + 1)
#define WM_UPDATE_OP_TIP             (WM_UPDATE_TEST_ITEM_PROGRESS + 1)
#define WM_GPIOA_RST				 (WM_UPDATE_OP_TIP + 1)
#define WM_GPIOA_RST_1				 (WM_GPIOA_RST + 1)
#define WM_GPIOA_RST_2				 (WM_GPIOA_RST + 2)
#define WM_GPIOA_RST_3				 (WM_GPIOA_RST + 3)
#define WM_INDICATOR_VER_RST			(WM_GPIOA_RST_3 + 1)
#define WM_INDICATOR_VER_RST_1			(WM_INDICATOR_VER_RST + 1)
#define WM_INDICATOR_VER_RST_2			(WM_INDICATOR_VER_RST_1 + 1)
#define WM_INDICATOR_VER_RST_3			(WM_INDICATOR_VER_RST_2 + 1)
#define WM_INDICATOR_BUZZER_MODE		(WM_INDICATOR_VER_RST_3 + 1)
#define WM_INDICATOR_LEDS_MODE		    (WM_INDICATOR_BUZZER_MODE + 1)
#define WM_INDICATOR_LEDS_MODE_1		(WM_INDICATOR_LEDS_MODE + 1)
#define WM_INDICATOR_LEDS_MODE_2		(WM_INDICATOR_LEDS_MODE_1 + 1)
#define WM_INDICATOR_LEDS_MODE_3		(WM_INDICATOR_LEDS_MODE_2 + 1)
#define WM_INDICATOR_WSN_RST			(WM_INDICATOR_LEDS_MODE_3 + 1)
#define WM_INDICATOR_WSN_RST_1			(WM_INDICATOR_WSN_RST + 1)
#define WM_INDICATOR_WSN_RST_2			(WM_INDICATOR_WSN_RST_1 + 1)
#define WM_INDICATOR_WSN_RST_3			(WM_INDICATOR_WSN_RST_2 + 1)


#define WM_INDICATOR_RSN_RST			(WM_INDICATOR_WSN_RST_3 + 1)
#define WM_INDICATOR_RSN_RST_1			(WM_INDICATOR_RSN_RST + 1)
#define WM_INDICATOR_RSN_RST_2			(WM_INDICATOR_RSN_RST_1 + 1)
#define WM_INDICATOR_RSN_RST_3			(WM_INDICATOR_RSN_RST_2 + 1)

#define WM_FLASH_INDICATOR_RST			(WM_INDICATOR_RSN_RST_3 + 1)
#define WM_FLASH_INDICATOR_RST_1		(WM_FLASH_INDICATOR_RST + 1)
#define WM_FLASH_INDICATOR_RST_2		(WM_FLASH_INDICATOR_RST_1 + 1)
#define WM_FLASH_INDICATOR_RST_3		(WM_FLASH_INDICATOR_RST_2 + 1)


#define WM_INDICATOR_ACTIVE_CURRENT_RST     (WM_FLASH_INDICATOR_RST_3 + 1)
#define WM_INDICATOR_ACTIVE_CURRENT_RST_1   (WM_INDICATOR_ACTIVE_CURRENT_RST + 1)
#define WM_INDICATOR_ACTIVE_CURRENT_RST_2   (WM_INDICATOR_ACTIVE_CURRENT_RST_1 + 1)
#define WM_INDICATOR_ACTIVE_CURRENT_RST_3   (WM_INDICATOR_ACTIVE_CURRENT_RST_2 + 1)
#define WM_UPDATE_DATATEST_RST    (WM_INDICATOR_ACTIVE_CURRENT_RST_3+1)
#define WM_UPDATE_DATATEST_RST_1  (WM_UPDATE_DATATEST_RST+1)
#define WM_UPDATE_DATATEST_RST_2  (WM_UPDATE_DATATEST_RST_1+1)
#define WM_UPDATE_DATATEST_RST_3  (WM_UPDATE_DATATEST_RST_2+1)

#define WM_UPDATE_CHILD_UI WM_UPDATE_DATATEST_RST_3+1



#define TIMER_COUNT 1
#define TIMER_START_TEST 2
#define TIMER_START_TEST_1 (2 +1)
#define TIMER_START_TEST_2 (2 +2)
#define TIMER_START_TEST_3 (2 +3)
#define TIMER_CYCLE (TIMER_START_TEST_3+1)
#define TIMER_INIT (TIMER_CYCLE+1)
#define INDICATOR_TIMER1 (TIMER_INIT+1)
#define INDICATOR_TIMER2 (INDICATOR_TIMER1+1)
#define INDICATOR_TIMER3 (INDICATOR_TIMER2+1)
#define INDICATOR_TIMER4 (INDICATOR_TIMER3+1)


#define FLASHRADAR_TIMER1 (INDICATOR_TIMER4+1)
#define FLASHRADAR_TIMER2 (FLASHRADAR_TIMER1+1)
#define FLASHRADAR_TIMER3 (FLASHRADAR_TIMER2+1)
#define FLASHRADAR_TIMER4 (FLASHRADAR_TIMER3+1)
// Base timer ID (use the start of your defined range)

#define FLASHRADAR_TIMER_ID_BASE FLASHRADAR_TIMER1 
#define MAX_RADAR_UNITS 4 // Use your max units count

#define WM_START_FLASH_TIMER (FLASHRADAR_TIMER4 + 1)
#define WM_KILL_FLASH_TIMER  (WM_START_FLASH_TIMER + 1)






#define CPU_VER_RST L"RADAR_FW_CHECKr"
#define MCU_VER_RST L"ECU_FW_CHECKr"//MVr


#define INDICATOR_MCU_VER_RST L"MVr"//MVr"
#define BUZZER_MODE_RST L"BUZr"//MVr"
#define LEDS_CHECK_RST L"LEDr"//MVr"
#define CAN_TEST_RST L"CAN_TEST"
#define ATP_MODE_MES L"ConnectResult"
#define STM_MODE0_RST L"DC_G0"
#define STM_MODE1_RST L"DC_G1"
#define ST_POS_0_0_RST L"G0_POS_0"
#define ST_POS_0_1_RST L"G0_POS_1"
#define ST_POS_0_2_RST L"G0_POS_2"
#define ST_POS_0_3_RST L"G0_POS_3"
#define ST_POS_1_0_RST L"G1_POS_0"
#define ST_POS_1_1_RST L"G1_POS_1"
#define ST_POS_1_2_RST L"G1_POS_2"
#define ST_POS_1_3_RST L"G1_POS_3"
#define ST_ANG_0_0_RST L"G0_ANG_0"
#define ST_ANG_0_1_RST L"G0_ANG_1"
#define ST_ANG_0_2_RST L"G0_ANG_2"
#define ST_ANG_0_3_RST L"G0_ANG_3"
#define ST_ANG_1_0_RST L"G1_ANG_0"
#define ST_ANG_1_1_RST L"G1_ANG_1"
#define ST_ANG_1_2_RST L"G1_ANG_2"
#define ST_ANG_1_3_RST L"G1_ANG_3"
#define ST_CNO_0_0_RST L"G0_CNO_0"
#define ST_CNO_0_1_RST L"G0_CNO_1"
#define ST_CNO_0_2_RST L"G0_CNO_2"
#define ST_CNO_0_3_RST L"G0_CNO_3"
#define ST_CNO_1_0_RST L"G1_CNO_0"
#define ST_CNO_1_1_RST L"G1_CNO_1"
#define ST_CNO_1_2_RST L"G1_CNO_2"
#define ST_CNO_1_3_RST L"G1_CNO_3"
#define MIX_TEST_MES L"MIX_TEST"
#define FLASH_RADAR_MES L"RADAR_FW_UPDATE"
#define FLASH_ECU_MES L"ECU_FW_UPDATE"
#define FLASH_INDICATOR_MES L"INDICATOR_FW_UPDATE"
#define AUTO_EMPLOYEE_RST L"AUTOEMPNOr"
#define MANUL_EMPLOYEE_RST L"MANULEMPNOr"
#define AUTO_DATE_RST L"AUTODATEr"
#define MANUL_DATE_RST L"MANULDATEr"
//Minh define for error code.
#define WSN_RST L"ECU_SN_WRITEr"
#define INDICATOR_WSN_ERROR L"SNWRITEr"
#define INDICATOR_RSN_ERROR L"SNREADr"
// removed LEDCHECK_ERROR
#define INDICATOR_MCU_VER_ERROR L"FWCHECKr"
#define BUZZER_MODE_ERROR L"BUZr"//MVr
#define ECU_GPIO_LOOP_TEST_ERROR L"GPIOLOOPTESTr"
#define ECU_R322_LOOP_TEST_ERROR L"R322LOOPTESTr"
#define ECU_FW_UPDATE_ERROR L"FWUPDATEr"
#define ECU_FW_CHECK_ERROR  L"FWCHECKr"
#define CAN_TEST_ERROR  L"CANTESTr"
#define ECU_SN_WRITE_ERROR   L" "
#define ECU_SN_CHECK_ERROR   L"ECU_SN_CHECKr"
#define INDICATOR_FW_UPDATE_ERROR   L"FWUPDATEr"
#define RADAR_FW_UPDATE_ERROR   L"FWUPDATEr"
#define RADAR_FW_CHECK_ERROR L"FWCHECKr"
#define RADAR_SN_WRITE_ERROR L"SNWRITEr"
#define RADAR_SN_CHECK_ERROR L"SNCHECKr"


#define MIXTEST_ERROR L"MIXTESTr"
#define RADAR_DATA_CHECK_ERROR L"DATATESTr"
// DT_G0 group - Range, Power, Angle (Error Notices)
#define DT_G0_RANGE_R L"G0_RANGEr"
#define DT_G0_POWER_R L"G0_POWERr"
#define DT_G0_ANGLE_R L"G0_ANGLEr"

// DT_G1 group - Range, Power, Angle (Error Notices)
#define DT_G1_RANGE_R L"G1_RANGEr"
#define DT_G1_POWER_R L"G1_POWERr"
#define DT_G1_ANGLE_R L"G1_ANGLEr"

// DT_G2 group - Range, Power, Angle (Error Notices)
#define DT_G2_RANGE_R L"G2_RANGEr"
#define DT_G2_POWER_R L"G2_POWERr"
#define DT_G2_ANGLE_R L"G2_ANGLEr"

#define RSN_RST L"ECU_SN_CHECK"
#define WID_RST L"RADAR_SN_WRITE"
#define RID_RST L"RADAR_SN_CHECK"

#define ACTIVE_CURRENT_RST L"ACTIVECURRENTr"
#define ECU_ACTIVE_CURRENT_RST L"CURRENT"//STATIC_CURRENT

#define DEFAULT_TIME 45
#define ACTIVE_CURRENT_MIN	0.5
#define ACTIVE_CURRENT_MAX	2
#define DARK_CURRENT_MIN	0.1
#define DARK_CURRENT_MAX	2
#define CURRENT_MIN 0
#define CURRENT_MAX 20000
#define BAR_CODE_LENGTH_MIN 0
#define THERMAL_ADC_NUM 4
#define ERROR_TOLERANCE 0.01

#define ACTIVE_CURRENT_METER	1
#define DARK_CURRENT_METER		2

#define COM_PORT_COUNT (4)

#define MAX_STATION_BUFFER_SIZE       (1024)
#define MAX_EMPLOYEE_BUFFER_SIZE      (MAX_STATION_BUFFER_SIZE)
#define MAX_SERIAL_NUMBER_BUFFER_SIZE (MAX_STATION_BUFFER_SIZE)




struct ProcessInfo {
	DWORD dwProcessId;
	wchar_t szProcessName[MAX_PATH];
};


struct TEST_ITEM_STRUCT
{
	CString strItem{};
	int nIndex{ -1 };
	double dMax{ 0.0 };
	double dMin{ 0.0 };
	double dValue{ 0.0 };
	CString str{};
	int nValue{ 0 };
	BOOL bResult{ TRUE };

	void Clear() {
		nIndex = 0;
		dMax = 0.0;
		dMin = 0.0;
		dValue = 0.0;
		str.Empty();
		nValue = 0;
		bResult = TRUE;
	}
};

struct ChildUIUpdateParams
{
		int index;
		BOOL bEnableStart;
		BOOL bEnablePassFail;
};
struct _ITEM_STRUCT_
{
	CString strConfigVer{};
	CString strATPMode{};
	CString strRRFMode{};
	CString strCPUVer{};

	CString strIndicatorVer{};
	CString strMCUVer{};
	CString strECUSNWrite{};
	CString strRADARSNWrite{};
	CString strCANTest{};
	CString strMIXTest{};
	CString strConfigfileVer{};
	CString g_strfwVer;
	CString strModelName{};
	CString strLine{};
	CString strRFBversion{};
	CString strRadarType {};
	int iRestestTime;
	
	CString testMode{}; // SA, LA
	int nNum{ 0 };
	int nATComPort{ 0 };
	int nMeterComPort_1{ 0 };
	int nPLCComPort{ 0 };
	int nRadarComPort{ 0 };
	//int nEspComPort{ 0 };
	int nSerialNumberLength{ 12 };
	CString strMCUFilePath{};
	CString strRADARFilePath{};
	std::vector<struct TEST_ITEM_STRUCT>  vTester{};
	CString strDriveName;
	CString nSTSN{};//(4)
	int gpioA_HI_MAX;
	int gpioA_HI_MIN;
	int gpioA_LO_MAX;
	int gpioA_LO_MIN;
	double radar_Calibration[4];
	double faIndicatorTimeout;

	//int radar_Calibration1;
	double dAcive_current_min;
	double dAcive_current_max;
	double dECU_Acive_current_min;
	double dECU_Acive_current_max;

	double radar_G0_max[3];
	double radar_G0_min[3];

	double radar_G1_max [ 3 ];
	double radar_G1_min [ 3 ];
	

	double radar_G2_max[3];
	double radar_G2_min[3];


	double m_fObject_Pos[2][NO_OF_OBJECT_PerLine], m_fObject_Ang[2][NO_OF_OBJECT_PerLine], m_fObject_CNO[2][NO_OF_OBJECT_PerLine];
	double m_fCriteria_Pos[2][NO_OF_OBJECT_PerLine], m_fCriteria_Ang[2][NO_OF_OBJECT_PerLine], m_fCriteria_CNO[2][NO_OF_OBJECT_PerLine];
	double m_fDelta_Pos[2][NO_OF_OBJECT_PerLine], m_fDelta_Ang[2][NO_OF_OBJECT_PerLine], m_fDelta_CNO[2][NO_OF_OBJECT_PerLine];
	CString m_sDCTerm[2];
};

enum Radar_TEST_ITEM_INDEX
{
	INITIAL,//This item will be used as the error checking of the tesstitem 
	CPUVER,
	MCUVER,
	MIXTEST,
	ACTIVECURRENT,
	ECUACTIVECURRENT,
	WSN,
	RSN,

	WID,
	RID,
	RADAR8200SNWRITE,
	RADAR8201SNWRITE,

	RADAR8200SNREAD,
	RADAR8201SNREAD,
	FLASHRADAR,
	FLASHECU,


	ATPMODE,
	//ATPEXIT,
	DATACOLLECT,
	BANK0,
	BANK1,
	
	DT_G0_0,
	DT_G0_1,
	DT_G0_2,
	DT_G1_0,
	DT_G1_1,
	DT_G1_2,

	DT_G2_0,
	DT_G2_1,
	DT_G2_2,

	STEXIT,
	TotalNum
};

enum MANUAL_INDEX
{
	V_LED = 0,
	V_SPEAKER = 1
};

enum Item_STATUS
{
	I_INI = 0,
	I_PASS = 1,
	I_FAIL = 2
};


struct TestProgress
{
	int nTotalItemCount;
	int nFinishedItemCount;
};

struct DataToPass
{
	CString strValue;
	CString strResult; // criteriar
	bool    bValue; // true false 
	int testItemIndex;
	CString  errorCode;
};

// RadarATPTestDlg dialog
class RadarATPTestDlg : public CDialog
{
	// Construction
public:
	// template <typename T>
	RadarATPTestDlg(CWnd* pParent = NULL);	// standard constructor
	~RadarATPTestDlg();
	// two functions make sure only new log files are sent to APT team.
	void ListFilesWithoutCheckSuffix(const CString& folderPath, CStringList& filesWithoutCheckSuffix);
	void AddCheckedToEndOfFileNames(const CString& folderPath);
	//Function pointer

	void DoTestInit(int nIndex, RadarATPTestDlg* pMain);
	void CheckCPUVer(int nIndex, RadarATPTestDlg* pMain);

	void CheckMCUVer(int nIndex, RadarATPTestDlg* pMain);
    // removed CheckLeds / FACheckLeds
	void CheckMIXTest(int nIndex, RadarATPTestDlg* pMain);
	//void CheckATPMode(int nIndex, RadarATPTestDlg* pMain);
	//void ExitATPMode(int nIndex, RadarATPTestDlg* pMain);
	void CheckDataCollect(int nIndex, RadarATPTestDlg* pMain);

	bool TestOdometryPin( int nIndex );
	void CheckDT_G0_0( int nIndex, RadarATPTestDlg * pMain );
	void CheckDT_G0_1( int nIndex, RadarATPTestDlg * pMain );
	void CheckDT_G0_2( int nIndex, RadarATPTestDlg * pMain );
	void CheckDT_G1_0( int nIndex, RadarATPTestDlg * pMain ); // Corresponds to original DT_8201_G0_0
	void CheckDT_G1_1( int nIndex, RadarATPTestDlg * pMain ); // Corresponds to original DT_8201_G0_1
	void CheckDT_G1_2( int nIndex, RadarATPTestDlg * pMain ); // Corresponds to original DT_8201_G0_2
	void CheckDT_G2_0( int nIndex, RadarATPTestDlg * pMain ); // Corresponds to original DT_8201_G1_0
	void CheckDT_G2_1( int nIndex, RadarATPTestDlg * pMain ); // Corresponds to original DT_8201_G1_1
	void CheckDT_G2_2( int nIndex, RadarATPTestDlg * pMain ); // Corresponds to original DT_8201_G1_2

	//void ExitSTMode(int nIndex, RadarATPTestDlg* pMain);
	void CheckActiveCurrentRst(int nIndex, RadarATPTestDlg* pMain);
	void CheckECUActiveCurrentRst(int nIndex, RadarATPTestDlg* pMain);

	void CheckWriteECUSNRst(int nIndex, RadarATPTestDlg* pMain);


	void CheckReadECUSNRst(int nIndex, RadarATPTestDlg* pMain);
	void CheckWriteRADARSNRst(int nIndex, RadarATPTestDlg* pMain);
	void CheckReadRADARSNRst(int nIndex, RadarATPTestDlg* pMain);

	//void CheckRead8200RADARSNRst(int nIndex, RadarATPTestDlg* pMain);
	//void CheckRead8201RADARSNRst(int nIndex, RadarATPTestDlg* pMain);

	//void CheckWrite8200RADARSNRst(int nIndex, RadarATPTestDlg* pMain);
	//void CheckWrite8201RADARSNRst(int nIndex, RadarATPTestDlg* pMain);
   
	//void CheckGPIOARst(int nIndex, RadarATPTestDlg* pMain);
	//void CheckMLEDRst(int nIndex, RadarATPTestDlg* pMain);
	//void CheckMSPEAKERTest(int nIndex, RadarATPTestDlg* pMain);
	void CheckFlashECU(int nIndex, RadarATPTestDlg* pMain);
	void CheckFlashRADAR(int nIndex, RadarATPTestDlg* pMain);
	bool EnterBootloaderMode( int nIndex );
	
	void ThreadResetDevice(int  nIndex);
	void ThreadRePowerRadar(int nIndex);
	BOOL CheckTotalResult(int nIndex);


	inline void SetStatusIndex(int nIndex, int nStatusIndex) {
		m_nStatusIndex[nIndex].store(nStatusIndex, std::memory_order::memory_order_seq_cst);
	}

	// Modified GetStatusIndex using load
	inline int GetStatusIndex(int nIndex) const {
		return m_nStatusIndex[nIndex].load(std::memory_order::memory_order_seq_cst);
	}
	std::array<std::vector<ProcessInfo>, 4> globalProcesses;
	std::array<FILE*, 4> globalFiles = { nullptr, nullptr, nullptr, nullptr };

	//std::atomic<bool> timeoutFlags[4];

	inline void SetTimeOutFlag(BOOL bIsTimeOut) { m_bfTimeOutFlag = bIsTimeOut; }
	inline BOOL GetTimeOutFlag() { return m_bfTimeOutFlag; }
	inline int GetFunctionIndex(CString strName) { return FunctionIndexTable[strName]; }
	void GotoNextTestItem(int nIndex, int nTime = 1000, BOOL bAddCnt = TRUE, BOOL bStop = FALSE);
	void ContinueTestFlow(int nIndex, BOOL bKeepGoing, int nTimerInterval = 1000/* milliseconds */);
	void StopTimeCounter();
	void StartCycleTimeCounter();
	void StopCycleTimeCounter();
	void ClearAllData(int nIndex);
	void OnCancel();
	void TestEnd(int nIndex);
	void PortReset();
	void Upload2MesFinalResult();
	BOOL Upload2MesMiddleResult(int nDutIndex, int nIndex, CString strItem, CString strGotValue);
	BOOL Upload2MesMiddleResult(int nDutIndex, int nIndex, CString strItem);
	bool EnterATPMode(int nIndex);
	void resetESP( int nIndex );
	//UI-update
	BOOL McuVerTest(int nIndex, const CString& strMcuVersion);
	BOOL CPUVerTest(int nIndex, const CString& strCpuVersion);

	BOOL ATPModeTest(int nIndex, BOOL bRst);
	
	BOOL DataCollect(int nIndex, const CString& sRRFMode);
	BOOL Bank_0(int nIndex);
	BOOL Bank_1(int nIndex);
	BOOL STPOS_0_0Test(int nIndex, BOOL bResult);
	BOOL STPOS_0_1Test(int nIndex, BOOL bResult);
	BOOL STPOS_0_2Test(int nIndex, BOOL bResult);
	BOOL STPOS_0_3Test(int nIndex, BOOL bResult);
	BOOL STPOS_1_0Test(int nIndex, BOOL bResult);
	BOOL STPOS_1_1Test(int nIndex, BOOL bResult);
	BOOL STPOS_1_2Test(int nIndex, BOOL bResult);
	BOOL STPOS_1_3Test(int nIndex, BOOL bResult);
	BOOL STANG_0_0Test(int nIndex, BOOL bResult);
	BOOL STANG_0_1Test(int nIndex, BOOL bResult);
	BOOL STANG_0_2Test(int nIndex, BOOL bResult);
	BOOL STANG_0_3Test(int nIndex, BOOL bResult);
	BOOL STANG_1_0Test(int nIndex, BOOL bResult);
	BOOL STANG_1_1Test(int nIndex, BOOL bResult);
	BOOL STANG_1_2Test(int nIndex, BOOL bResult);
	BOOL STANG_1_3Test(int nIndex, BOOL bResult);
	BOOL STCNO_0_0Test(int nIndex, BOOL bResult);
	BOOL STCNO_0_1Test(int nIndex, BOOL bResult);
	BOOL STCNO_0_2Test(int nIndex, BOOL bResult);
	BOOL STCNO_0_3Test(int nIndex, BOOL bResult);
	BOOL STCNO_1_0Test(int nIndex, BOOL bResult);
	BOOL STCNO_1_1Test(int nIndex, BOOL bResult);
	BOOL STCNO_1_2Test(int nIndex, BOOL bResult);
	BOOL STCNO_1_3Test(int nIndex, BOOL bResult);

	BOOL ActiveCurrentTest(int nIndex, CString str);
	

	BOOL CheckCurrentTest(int nIndex, CString str);
	// BOOL CheckECUActiveCurrentTest(int nIndex, CString str);
	BOOL ECUActiveCurrentTest(int nIndex, CString str);
	BOOL WSNTest(int nIndex, CString str);
	BOOL ShowUIandContinueTest(int nIndex, DataToPass& strRst);
	BOOL ShowUIOfDataCollectionandContinueTest(int nIndex, DataToPass& strRst);

	BOOL RSNTest(int nIndex, CString str);
	BOOL WIDTest(int nIndex, CString str);
	BOOL RIDTest(int nIndex, CString str);
	BOOL ReqFinishCurrentError(CString strErrorMessage);
	BOOL ReqClearCurrentError(CString strErrorMessage);
	BOOL IsFA_AUTOTest(void);
	BOOL IsFA_UITest(void);
	BOOL IsOSDLTest(void);
	BOOL IsSATest(void);
	BOOL IsRADARTest(void);
	BOOL FlashECUTest(int nIndex, BOOL bResult);
	BOOL FlashRADARTest(int nIndex, BOOL bResult);
	
	BOOL FlashECU(int nIndex);
	BOOL FlashRADAR(int nIndex);
	BOOL FlashINDICATOR(int nIndex);
	unsigned int CRC16(void* pData, unsigned int len, unsigned int uCRC);
	BOOL FileCRC16(LPCTSTR lpszFileName, unsigned int* p_uCRC);
	//BOOL MCUDownload(CString& strVal);
	BOOL CompareChecksum(LPCTSTR lpszFileName1, LPCTSTR lpszFileName2);
	BOOL GetFileData(LPCTSTR lpszFileName, CString& strResult);
	BOOL WriteFileData(LPCTSTR lpszFileName, CString strResult);

	void GeneralErrorHandle(CString str);
	BOOL PreTranslateMessage(MSG* pMsg);
	BOOL Init();
	BOOL InitGDM360_1(int index);
	BOOL InitPLC(int index);
	BOOL SwitchPLC(int nIndex);
	BOOL CheckPowerON(int nIndex);
	BOOL ResetRAR(int nIndex);
	BOOL ResetArduino(int nIndex);
	BOOL ResetArduinoNoEnterATPmode(int nIndex);
	template <typename T>
	bool ReadJsonValue(const Json::Value& root, const std::string& key, T* value);
	BOOL ReadConfigFile(const CString& strFileFullPath);
	//CString MyGetFilename(CString p_filepath);
	void UpdateCurrentTestItem(const CString& strCurrentTestItem); // Do not call this function in worker thread directly, use PostMessageToUpdateXXX instead
	void UpdateTestProgress(const TestProgress& tpTestProgress); // Do not call this function in worker thread directly, use PostMessageToUpdateXXX instead
	void UpdateOpTip(const CString& strOpTip); // Do not call this function in worker thread, use PostMessageToUpdateXXX instead
	BOOL PostMessageToUpdateCurrentTestItem(int nIndex, RadarATPTestDlg* pMain, const CString& strCurrentTestItem);
	BOOL PostMessageToUpdateTestProgress(RadarATPTestDlg* pMain, int nFinishedItemCount, int nTotalItemCount);
	BOOL PostMessageToClearTestProgress(RadarATPTestDlg* pMain);
	BOOL PostMessageToUpdateOpTip(RadarATPTestDlg* pMain, const CString& strOpTip);
	BOOL PostMessageToUpdateHistory(int nIndex, RadarATPTestDlg* pMain, const CString& strMessage);
	void ClearConfig(int nIndex);
	BOOL CheckTestConnection(int nIndex);
	BOOL DoSuspendTestDone(int nIndex);
	BOOL DoTestInitJob(int nIndex);
	void LoadUISettings();
	void SaveUISettings();
	void LoadPortSettings(int nIndex);
	void SavePortSettings(int nIndex);
	void ShowXMLPath();
	afx_msg void OnBnClickedButtonStart();
	void RepeatTestInit(void);
	//void RepeatTestStart(void);
	void RepeatTestEnd(BOOL p_result);
	void RepeatTestBreak(void);
	bool ConvertStringToArray(CString* theArray, int arraySize, CString& theString);
	double readCurrentFromINA266(int nIndex);
	BOOL ReadActiveCurrent(int nIndex, float& fAverage);
	BOOL ReadActiveCurrentForInd(int nIndex, float& fAverage);

		// Minh add to write a log file 
	BOOL CheckECUPowerOn(int nIndex);
	BOOL PowerOffAllBoard(int nIndex);
	BOOL CheckTIFlashCOMBATFile(int nIndex, int iCOM_No, CString csFWDirectory);
	BOOL CreateTIComLogFile( const CString & filePath, int comPort, int nIndex );
	void Start(int nIndex);
	// Dialog Data
	enum {
		//IDD = IDD_RAD2100ATPTEST_DIALOG 
		IDD = IDD_Radar_DIALOG
	};

protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support

	// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	// Custom message handlers (MUST be declared as afx_msg LRESULT function(WPARAM, LPARAM))
	afx_msg LRESULT OnStartFlashTimer( WPARAM wParam, LPARAM lParam );
	afx_msg LRESULT OnKillFlashTimer( WPARAM wParam, LPARAM lParam );


	afx_msg void OnBnClickedButtonAutoFillData();
	BOOL UpdateHistory(int nIndex, const CString& strMessage);
	afx_msg LRESULT UpdateUI(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnUpdateChildUI( WPARAM wParam, LPARAM lParam );

	
	//afx_msg void OnBnClickedCheckMainBoard();
	//afx_msg void OnBnClickedCheckPowerBoard();
	afx_msg void OnEnChangeEdSerialNumber();
	afx_msg void OnEnChangeEdSerialNumber2();
	afx_msg void OnEnChangeEdSerialNumber3();
	afx_msg void OnEnChangeEdSerialNumber4();
	
	afx_msg void OnCbnSelchangeComboAtCom();
	afx_msg void OnCbnSelchangeComboAtCom2();
	afx_msg void OnCbnSelchangeComboAtCom3();
	afx_msg void OnCbnSelchangeComboAtCom4();
	afx_msg void OnCbnSelchangeComboMeterCom();
	afx_msg void OnCbnSelchangeComboMeterCom2();
	afx_msg void OnCbnSelchangeComboMeterCom3();
	afx_msg void OnCbnSelchangeComboMeterCom4();
	afx_msg void OnCbnSelchangeComboRadarCom1();
	afx_msg void OnCbnSelchangeComboRadarCom2();
	afx_msg void OnCbnSelchangeComboRadarCom3();
	afx_msg void OnCbnSelchangeComboRadarCom4();
	afx_msg void OnCbnSelchangeComboArduinoCom();
	afx_msg void OnCbnSelchangeComboArduinoCom2();
	afx_msg void OnCbnSelchangeComboArduinoCom3();
	afx_msg void OnCbnSelchangeComboArduinoCom4();
	
	afx_msg void OnCbnSelchangeComboXML();
	afx_msg void OnBnClickedButtonSetCom();
	afx_msg void OnMenuClickedOpenConfig();
	
	afx_msg void OnMenuClickedExit();
	DECLARE_MESSAGE_MAP()
public:
	std::map<CString, int> FunctionIndexTable;
	std::map<CString, CString> atpTestingModes; // SA, FA, Normal. 
	PC2MCUlib m_AtQuery[4];
	std::vector<double> radarResult [4];
	std::vector<double> radarResult1[4];
	std::vector<double> radarResult2[4];
	CCriticalSection critical_section;
	CCriticalSection Mix_Test_critical_section;

	CRITICAL_SECTION g_csUpdateHistory;
	BOOL m_bMES, m_bFirstFail = TRUE;
	BOOL m_bRADAR_Test = FALSE;
	BOOL m_bTest = TRUE;
	BOOL m_bOut = FALSE;
	BOOL m_bDeviceReset = TRUE;
	int m_iTestCounter = 0;
	int m_iTestFinalCounter = 0;
	int m_iVisit[4];
	int m_iRADAR_item_ID[4];
	BOOL m_bKeep_Going = FALSE;
	BOOL m_bSequential = FALSE;
	CMESProcess	m_Mes;
	CMESProcess m_PowerBoardMes; // Don't call m_PowerBoardMes.Init(), m_Mes.Init() will take care of the MES initialization
	GDM360Command m_GDM360_1_ActiveCurrent[4];
	int m_GDM360_1_Init_Port[4]{ 0, 0, 0, 0 };
	PLCCurrent m_PLC[4];
	int m_PLC_Init_Port[4]{ 0, 0, 0, 0 };
	bool m_StartBuzzelCheck [ 4 ] { false, false , false, false };
	CThreadPool m_tpWorkerThreadPool{ 8, true, 0 }; // When call m_tpWorkerThreadPool.Destroy(), it will give threads 2 seconds to complete their tasks then shutdown.
	threadpool m_pool;
	BOOL m_bFinalResult[4]{ FALSE, FALSE , FALSE , FALSE };//Finally result
	BOOL m_bTestEnd[4]{ FALSE, FALSE , FALSE , FALSE };//Finally result
	BOOL m_bGoToEnd;
	BOOL m_bItemResult[4][TotalNum];//Each item result
	CString m_sSignal[4][COLLECT_SIG_SENTENCE];
	BOOL m_bfTimeOutFlag;
	BOOL m_bThroughputTest[4]{ FALSE, FALSE , FALSE , FALSE };
	BOOL m_bRepeatTest[4] = { FALSE, FALSE , FALSE , FALSE };
	BOOL m_bSendEnter2CPU;
	BOOL led_indicator[4];
	int ledIndicatorResult [ 4 ];

	BOOL runningIndicatorTimer[4];
	BOOL userSelectedLedCheckResult[4];
	int userDidSelectedBuzzelMode[4];
	CCriticalSection g_cs;
	CString secondSNArray[4];
	int m_bfClick[10]{ 0 };
	int m_iTimeOut;
	int m_iTimeCycle{ 0 };
//	int m_nStatusIndex[4];
	std::atomic<int> m_nStatusIndex[4];
	int m_iRADARPort[4];
	double m_dActiveCurrentValue{ 0.0 };
	double m_dDarkCurrentValue{ 0.0 };
	_ITEM_STRUCT_ m_stTestItem[4];
	CEdit m_EDStation;
	CEdit m_EDTester;
	CEdit m_EDSN[4];
	CString m_strAtpTitle;
	CString m_strHistory;
	CString m_strXml;
	CString m_strSerialNumber[4];
	CString strEMP;
	CString m_sSTSN[4];
	CString m_strRetestCount[4] = { 0,0,0,0 };
	CControlTestBuzzel * m_ControlTestBuzzelDlg ;
	double nCNO_Offset[4];
	unsigned char* pBuffer{ nullptr };
	std::unique_ptr<wchar_t[]> m_pwchEmployee{ new wchar_t[MAX_EMPLOYEE_BUFFER_SIZE] };
	std::unique_ptr<wchar_t[]> m_pwchStation{ new wchar_t[MAX_STATION_BUFFER_SIZE] };
	std::unique_ptr<wchar_t[]> m_pwchSerialNumber{ new wchar_t[MAX_SERIAL_NUMBER_BUFFER_SIZE] };
	std::unique_ptr<wchar_t[]> m_pwchPowerBoardSerialNumber{ new wchar_t[MAX_SERIAL_NUMBER_BUFFER_SIZE] };
	bool doReboot(int nIndex);
	using RadarTestItemFuncitonPointer = void(RadarATPTestDlg::*)(int nIndex, RadarATPTestDlg*);
	RadarTestItemFuncitonPointer CheckRadar[TotalNum];

	using OnPassButtonClicked = void(RadarATPTestDlg::*)();
	using OnFailButtonClicked = void(RadarATPTestDlg::*)();

	OnPassButtonClicked m_OnPassButtonClicked{ nullptr };
	OnFailButtonClicked m_OnFailButtonClicked{ nullptr };

	CProgressCtrl m_pcTestProgress;

	CColorFontStatic m_stTimerRst[4];
	CColorFontStatic m_stTimerCount;
	CColorFontStatic m_stSN[4];
	CColorFontStatic m_stCurrentTestItem;
	CColorFontStatic m_stTestProgress;
	CColorFontStatic m_stOpTip;

	CButton m_butStart;
	CButton m_butAutoFillSN;
	CButton m_chkGS;
	CButton m_butCheck;

	CComboBox m_cbAtComPort[4];
	CComboBox m_cbMeterComPort[4];
	CComboBox m_cbArduinoComPort[4];
	CComboBox m_cbRadarComPort[4];
	CComboBox m_cbESPComPort[4];
	CComboBox m_cbXML;

	CEdit m_EDInfo;
	CEdit m_EDATComPort;
	CEdit m_EDPLCComPort;
	CEdit m_EDMeterACTComPort;

	CMenu m_menuMain;
	CBitmap m_bitmapPass;
	CBitmap m_bitmapFail;
	CImageList m_imagelistPassFail;
	CListCtrl m_listctrlTestItems[4];

	Logger logFile[4];
private:
	void EnablePassAndFailButtons();
	void DisablePassAndFailButtons();
	void EnablePassButtons();
	void DisablePassButtons();

	void RADARTestItems(int index);
	bool PrepareImageListForPassAndFail();
	void PrepareTestItemsListCtrl();
	bool ShowTestItems(int nIndex);
	void ShowTestResult(int nDutIndex, int nIndex, CString strCriteria, CString strValue, BOOL bResult);

	bool InitComPortComboBoxes();
	bool InitXMLComboBoxes();
	void DoOpenConfig(CString strFileFullPath);
	void SettingComPort(int& nComPort, CComboBox& cbComPort);
	void SetXMLCombo(CString strXML, CComboBox& cbXML);
	bool GetComPortCurrentSelectionString(const CComboBox& cbComboBox, CString* pstrCurrentSeletionString);
	CFile m_fileLog, m_file_TI_Com;
	void TrackNewSubprocesses(
			int nIndex,
			const std::vector<ProcessInfo> & allProcessesPreviouse,
			const std::vector<ProcessInfo> & allProcessesAfter );
	

	CCriticalSection m_CriticalSection;
	CCriticalSection m_CS;
	BOOL m_bCriticalZone = FALSE;
	CString m_strRegDriverName[4];
	afx_msg void OnBnClickedButton2();
	afx_msg LRESULT OnDeviceChange(WPARAM wparam, LPARAM lparam);
	//BOOL FindDeviceDriverName(int nIndex);

	void RadarATPTestDlg::HandleButtonClick(int nIndex, bool result);
	afx_msg void OnBnClickedP1();
	afx_msg void OnBnClickedF1();
	afx_msg void OnBnClickedP2();
	afx_msg void OnBnClickedF2();
	afx_msg void OnBnClickedP3();
	afx_msg void OnBnClickedF3();
	afx_msg void OnBnClickedP4();
	afx_msg void OnBnClickedF4();

	CButton mLedPass[4];
	CButton mLedFail [ 4 ];
};

