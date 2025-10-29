#include "Global.h"

//#define ARDUINO_TEST_MODE
//#define END_TOKEN	L"*"
//#define MID_TOKEN	L","
#define SKIP_CS     L"CS"

#define TOKEN_LEN_4				4
#define TOKEN_LEN_5				5
#define TOKEN_LEN_6				6
#define TOKEN_LEN_7				7
#define TOKEN_LEN_8				8
#define TOKEN_LEN_9				9
#define TOKEN_LEN_10			10
#define TOKEN_LEN_11			11
#define TOKEN_LEN_12			12
#define TOKEN_LEN_15			15
#define TOKEN_LEN_16			16
#define TOKEN_LEN_17			17




// add for 6600 
// Set radar enter ATP mode (ATP mode)
#define ENTER_ATP_CMD                   L"AT+ATP= 0"
#define ENTER_ATP_CMD_RESPONSE          L"MMCU= ATP_MODE"

// ============================================
// SRR (Short Range Radar) Commands
// ============================================
// Write SRR radar serial number
#define SRR_WRITE_SN_CMD                L"AT+RADAR= 5 0"
#define SRR_WRITE_SN_CMD_RESPONSE       L"RADAR= RSN 3"

// Ask/Read SRR radar serial number
#define SRR_READ_SN_CMD                 L"AT+RADAR= 0 0 0"
#define SRR_READ_SN_CMD_RESPONSE        L"RADAR= RSN 3"

// Ask/Read SRR radar version
#define SRR_READ_VER_CMD                L"AT+RADAR= 1 0 0"
#define SRR_READ_VER_CMD_RESPONSE       L"RADAR= RVER 3"

// Set SRR radar mixer test
#define SRR_MIXER_TEST_CMD              L"AT+RADAR= 8 0 0"
#define SRR_MIXER_TEST_CMD_RESPONSE     L"RADAR= TEST 0"

// Enter/Exit SRR RF test mode
#define SRR_RF_ENTER_CMD                L"AT+RADAR= 6 0 0"
#define SRR_RF_ENTER_CMD_RESPONSE       L"RADAR= TEST 0"

#define SRR_RF_EXIT_CMD                 L"AT+RADAR= 7 0 0"
#define SRR_RF_EXIT_CMD_RESPONSE        L"RADAR= TEST 0"

// ============================================
// MRR (Medium Range Radar) Commands
// ============================================
// Write MRR radar serial number
#define MRR_WRITE_SN_CMD                L"AT+RADAR= 5 1"
#define MRR_WRITE_SN_CMD_RESPONSE       L"RADAR= RSN 2"

// Ask/Read MRR radar serial number
#define MRR_READ_SN_CMD                 L"AT+RADAR= 0 1 0"
#define MRR_READ_SN_CMD_RESPONSE        L"RADAR= RSN 2"

// Ask/Read MRR radar version
#define MRR_READ_VER_CMD                L"AT+RADAR= 1 1 0"
#define MRR_READ_VER_CMD_RESPONSE       L"RADAR= RVER 2"

// Set MRR radar mixer test
#define MRR_MIXER_TEST_CMD              L"AT+RADAR= 8 1 0"
#define MRR_MIXER_TEST_CMD_RESPONSE     L"RADAR= TEST 0"

// Enter/Exit MRR RF test mode
#define MRR_RF_ENTER_CMD                L"AT+RADAR= 6 1 0"
#define MRR_RF_ENTER_CMD_RESPONSE       L"RADAR= TEST 0"
#define MRR_RF_EXIT_CMD                 L"AT+RADAR= 7 1 0"
#define MRR_RF_EXIT_CMD_RESPONSE        L"RADAR= TEST 0"



// end for 6600


#define ECU_FW_CHECK_CMD		L"AT+VER= 0"  //Command for ECU_FW_CHECK
// minh add here 
#define INDICATOR_FW_CHECK_CMD		L"AT+CMCU= 2 0"  
#define GET_CMCU_BUZZER_MODE        L"AT+CMCU= 5 0"
#define SET_GENERAL_INDICATOR_CMCU_BUZZER_MODE L"AT+CMCU= 5"
#define SET_INDICATOR_CMCU_BUZZER_NORMAL_MODE L"AT+CMCU= 5 1"
#define SET_INDICATOR_CMCU_BUZZER_SA_MODE     L"AT+CMCU= 5 2"
#define SET_INDICATOR_CMCU_BUZZER_FA_MODE     L"AT+CMCU= 5 3"
#define INDICATOR_BUZZER_RESPONSE	L"CMCU= CBUZZER"   //Response for ECU_FW_CHECK

#define GET_INDICATOR_CMCU_LED_MODE  L"AT+CMCU= 4 0"
#define SET_INDICATOR_CMCU_LED_MODE  L"AT+CMCU= 4 "
#define SET_INDICATOR_CMCU_LED_NORMAL_MODE  L"AT+CMCU= 4 1"
#define SET_INDICATOR_CMCU_LED_SA_MODE  L"AT+CMCU= 4 2"
#define SET_INDICATOR_CMCU_LED_FA_MODE  L"AT+CMCU= 4 3"


#define INDICATOR_LED_RESPONSE  L"CMCU= CLED"
#define INDICATOR_SN_WRITE_CMD  L"AT+CMCU= 0"
#define INDICATOR_SN_WRITE_RESPONSE	L"CMCU= CSN"

#define INDICATOR_SN_READ_CMD  L"AT+CMCU= 1 0"
#define INDICATOR_SN_READ_RESPONSE	L"CMCU= CSN"

#define ECU_GPIO_TEST_SET_CMD L"AT+GPIO="
#define ECU_GPIO_TEST_SET_RESPONSE01 L"MMCU= GPIO_MODE"
#define ECU_GPIO_TEST_SET_RESPONSE23 L"MMCU= GPIO"
#define ECU_GPIO_TEST_ASK_CMD  L"AT+GPIO= 0"
#define ECU_R322_LOOP_TEST_CMD L"AT+UART= 0"
#define ECU_R322_LOOP_TEST_RESPONSE L"MMCU= UART"
#define ENTER_ATP_MODE L"AT+ATP= "
#define ENTER_ATP_MODE_RESPONSE L"MMCU= ATP_MODE"


// end minh add 


#define ECU_FW_CHECK_RESPONSE	L"MMCU= MVER"   //Response for ECU_FW_CHECK
#define RADAR_FW_RRB_CHECK_CMD		L"AT+RADAR= 1 2 0"  //Command for RADAR_FW_CHECK 8200
#define RADAR_FW_RRB_CHECK_RESPONSE	L"RADAR= RVER 0"
#define RADAR_FW_RFB_CHECK_CMD		L"AT+RADAR= 1 7 0"  //Command for RADAR_FW_CHECK
#define RADAR_FW_RFB_CHECK_RESPONSE	L"RADAR= RVER 4"

#define RAR_8201_CHECK_CMD	L"AT+RADAR= 1 7 0"
#define RAR_8201_CHECK_CMD_RESPONSE	L"RADAR= RVER 4"

#define RAR_CHECK_VER_CMD	L"AT+RADAR= 1 4 0"
#define RAR_CHECK_VER_CMD_RESPONSE	L"RADAR= RVER 0"

#define RAR_7201_CHECK_CMD	L"AT+RADAR= 1 1 0"
#define RAR_7201_CHECK_CMD_RESPONSE	L"RADAR= RVER 1"

#define RAR_7203_CHECK_CMD	L"AT+RADAR= 1 0 0"
#define RAR_7203_CHECK_CMD_RESPONSE	L"RADAR= RVER 0"


#define INDICATOR_FW_CHECK_RESPONSE L"CMCU= CVER"
#define CAN_TEST_CMD			L"AT+CAN= 0"
#define CAN_TEST_RESPONSE		L"MMCU= CAN"
//#define CAN_TEST_RESPONSE		L"AT+CAN="
#define MIX_TEST_CMD			L"AT+RADAR= 8 4 0"
#define MIX_TEST_RESPONSE		L"RADAR= TEST 0"

#define ECU_SN_WRITE_CMD		L"AT+WSN="
#define ECU_SN_WRITE_RESPONSE	L"MMCU= WMSN"
#define ECU_SN_READ_CMD		    L"AT+RSN= 0"
#define ECU_SN_READ_RESPONSE	L"MMCU= MSN"

#define RADAR_SN_WRITE_CMD      L"AT+RADAR= 5 2"
#define RADAR_SN_WRITE_RESPONSE L"RADAR= RSN 0"

#define RADAR_SN_WRITE_8201_CMD      L"AT+RADAR= 5 7"
#define RADAR_SN_WRITE_8201_RESPONSE L"RADAR= RSN 4"

#define RADAR_SN_WRITE_8200_CMD      L"AT+RADAR= 5 2"
#define RADAR_SN_WRITE_8200_RESPONSE L"RADAR= RSN 0"

#define RADAR_SN_WRITE_7201_CMD      L"AT+RADAR= 5 1"
#define RADAR_SN_WRITE_7201_RESPONSE L"RADAR= RSN 0"

#define RADAR_SN_WRITE_7203_CMD      L"AT+RADAR= 5 0"
#define RADAR_SN_WRITE_7203_RESPONSE L"RADAR= RSN 0"

#define RADAR_SN_WRITE_6600  L"AT+RADAR= 5 4"
#define RADAR_SN_WRITE_6600_RESPONSE  L"RADAR= RSN 0 "


#define RADAR_SN_READ_6600  L"AT+RADAR= 0 4  0"
#define RADAR_SN_READ_6600_RESPONSE  L"RADAR= RSN 0"


#define RADAR_SN_READ_8201_CMD       L"AT+RADAR= 0 7 0"
#define RADAR_SN_READ_8201_RESPONSE  L"RADAR= RSN 4"

#define RADAR_SN_READ_8200_CMD       L"AT+RADAR= 0 2 0"
#define RADAR_SN_READ_8200_RESPONSE  L"RADAR= RSN 0"

#define RADAR_SN_READ_7201_CMD       L"AT+RADAR= 0 1 0"
#define RADAR_SN_READ_7201_RESPONSE  L"RADAR= RSN 0"

#define RADAR_SN_READ_7203_CMD       L"AT+RADAR= 0 0 0"
#define RADAR_SN_READ_7203_RESPONSE  L"RADAR= RSN 0"




#define RADAR_SN_READ_CMD       L"AT+RADAR= 0 2 0"
#define RADAR_SN_READ_RESPONSE  L"RADAR= RSN 0"





#define SIGNAL_TEST_CMD		   	L"AT+RRF= 0"
#define SIGNAL_TEST_START_RESPONSE	L"RRF_START="
#define SIGNAL_TEST_G0_CMD	   	L"AT+RRFG0= 0"
#define SIGNAL_TEST_G1_CMD	   	L"AT+RRFG1= 0"
#define SIGNAL_TEST_G0_SENTENCE	L"RRF_G0="
#define SIGNAL_TEST_G1_SENTENCE	L"RRF_G1="
#define SIGNAL_TEST_STOP_CMD	L"AT+RRF= 1"
#define RADAR_POWER_MS_ON       L"AT+POW= 3"
#define RADAR_POWER_MS_OFF      L"AT+POW= 0"
#define RADAR_POW_CTRL_RESPONSE L"POW_CTRL="
#define RADAR_POWER_MS_ON       L"AT+POW= 3"
#define RADAR_POWER_MS_OFF      L"AT+POW= 0"
#define RADAR_POW_CTRL_RESPONSE L"POW_CTRL="

#define RADAR_8200_TEST_DATA_CMD  L"AT+RADAR= 6 2 0"
#define RADAR_8200_TEST_DATA_CMD  L"AT+RADAR= 6 2 0"


//#define SIGNAL_TEST_STOP_RESPONSE	L"RRF_STOP=1"

//#define FACTORY_CMD_GET_GPIO_A_LO	L"AT+ASE=0"
//#define FACTORY_CMD_GET_GPIO_A_HI	L"AT+ASE=1"
//#define GPIO_A_TOKEN_1		        L"GpioASet="
//#define FACTORY_CMD_GET_GPIO_A	    L"AT+GET= 0"
//#define GPIO_A_TOKEN_2		        L"GpioAGet="

//#define SPEAKER_OUT_RESULT_TOKEN_1	L"SPOUT="
#define MCU_RESULT_TOKEN_1			L"MCU="
#define CPU_RESULT_TOKEN_1			L"CPU="

#define ATP_MODE_CMD		        L"AT+INIT= 0"
#define ATP_EXIT_CMD		        L"AT+INIT= 1"
#define ATP_MODE_RESPONSE	        L"INIT_STA="//0: Entry PASS, 1: Exit PASS

#define QUIT_TOKEN_1			L"Activity:"//len:9
//#define FACTORY_CMD_MCU_VER		L"AT+VER=0"
#define MCU_RESET_SYSTEM L"AT+RES=0"
#define RESET_SYSTEM_TOKEN_1 L"Reset="//len:9
#define MCU_RESET_SYSTEM_DONE L"Enter USB Mass Storage Mode"
#define MY_RESET_SYSTEM_SEND_WAIT 4500
#define MY_RESET_SYSTEM_WAIT_CNT 200
#define MCU_SUSPEND_SYSTEM L"AT+PWR=1"
#define MY_SUSPEND_SYSTEM_WAIT 3000
#define MCU_ENTER_CMDMODE L"\r\n"
#define MY_ENTER_CMDMODE_SEND_WAIT 3000
#define MY_ENTER_CMDMODE_WAIT_CNT 200
#define MY_BUFFER_LEN 500
#define MY_SEND_WAIT 300//200
#define MY_READ_WAIT 300
#define NEW_SUSPEND_SYSTEM_STEP_1 L"system eng disable"
#define NEW_SUSPEND_SYSTEM_STEP_2 L"system shutdown"
#define SLEEP_SYSTEM_CMD L"AT+SLP=0"
#define FACTORY_CMD_SLEEP_SYSTEM L"SLEEP="

// Shipping FW Commands
#define SHIPPING_CMD_VER_MCU    L"AT+MCU_VER"
#define SHIPPING_MCU_VER        L"MCU FW Version : "
#define SHIPPING_CMD_VER_CONFIG L"AT+CONFIG_VER"
#define SHIPPING_CONFIG_VER     L"Config version="
#define SHIPPING_SHELL_ENABLE   L"AT+SHELL_ENABLE"

#define TEST_RETRY 2
#define TEST_TIMES 3
#define MIX_TEST_TIMES 40