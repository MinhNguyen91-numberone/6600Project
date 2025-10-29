#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_INA228.h>
#include "driver/gpio.h"

#define VERSION "V1.1.0.3"
#define I2C_ADDRESS 0x40
#define I2C_SPEED 100000
#define RESET_PIN GPIO_NUM_27
#define POWER_PIN GPIO_NUM_25
#define BOOT_PIN GPIO_NUM_26

// Global variables
TaskHandle_t T_ADCTask = NULL;
SemaphoreHandle_t serialMutex = NULL;  // Mutex for serial protection
Adafruit_INA228 ina228 = Adafruit_INA228();
double m_dVoltage = 0.0, m_dCurrentmA = 0.0, m_dPowermW = 0.0;
bool ina228Initialized = false;
volatile bool stopADCTask = false;

// Function declarations
void InitialINA228();
void DeinitINA228();
void ReadINA228Result(double &nVoltage, double &nCurrentmA, double &nPowermW);
bool GetResults();
void DisplayResults();
void RelaySwitch(String str);
void ReadADCThread(void *pvParameters);
void initGPIOPins();
void setGPIOOutput(gpio_num_t pin, bool state);
void sendResponse(String command, bool success);
void serialPrint(String msg);
void serialPrintln(String msg);
void stopADCReading();

// Thread-safe serial print functions
void serialPrint(String msg) {
  if (xSemaphoreTake(serialMutex, portMAX_DELAY) == pdTRUE) {
    Serial.print(msg);
    xSemaphoreGive(serialMutex);
  }
}

void serialPrintln(String msg) {
  if (xSemaphoreTake(serialMutex, portMAX_DELAY) == pdTRUE) {
    Serial.println(msg);
    Serial.flush();
    xSemaphoreGive(serialMutex);
  }
}

void InitialINA228() {
  if (ina228Initialized) {
    DeinitINA228();
    delay(100);
  }
   
  Wire.begin(SDA, SCL, I2C_SPEED);
  delay(50);
  
  if (!ina228.begin(I2C_ADDRESS, &Wire)) {
    delay(10);
    if (!ina228.begin(I2C_ADDRESS, &Wire)) {
      serialPrintln("ERROR: INA228 init failed");
      ina228Initialized = false;
      Wire.end();
      return;
    }
  }

 
  // set shunt resistance and max current
  ina228.setShunt(0.6, 1);
  ina228.setAveragingCount(INA228_COUNT_16); // More averaging for stable readings
  ina228.setVoltageConversionTime(INA228_TIME_1052_us);
  ina228.setCurrentConversionTime(INA228_TIME_1052_us);
  ina228Initialized = true;
  serialPrintln("INFO: INA228 initialized successfully");
}

void DeinitINA228() {
  if (ina228Initialized) {
    ina228Initialized = false;
    Wire.end();
    delay(50);
    serialPrintln("INFO: INA228 deinitialized");
  }
}

void ReadINA228Result(double &nVoltage, double &nCurrentmA, double &nPowermW) {
  nVoltage = ina228.getBusVoltage_V();
  nCurrentmA = ina228.getCurrent_mA();
  nPowermW = ina228.getPower_mW();
}

void ReadADCThread(void *pvParameters) {
  stopADCTask = false;
  
  while (!stopADCTask) {
    vTaskDelay(pdMS_TO_TICKS(300)); // Use vTaskDelay instead of delayMilliseconds
    
    if (!stopADCTask && ina228Initialized) {
      GetResults();
    }
  }
  
  serialPrintln("INFO: ADC task exiting");
  T_ADCTask = NULL;
  vTaskDelete(NULL);
}

void initGPIOPins() {
  pinMode(RESET_PIN, OUTPUT);
  pinMode(POWER_PIN, OUTPUT);
  pinMode(BOOT_PIN, OUTPUT);

  digitalWrite(RESET_PIN, HIGH);
  digitalWrite(BOOT_PIN, HIGH);
  digitalWrite(POWER_PIN, HIGH);
  
  Serial.println("INFO: GPIO pins initialized");
}

void setGPIOOutput(gpio_num_t pin, bool state) {
  digitalWrite(pin, state ? HIGH : LOW);
}

void sendResponse(String command, bool success) {
  String response = command;
  response.replace("REQ", "RES");
  response.concat(success ? "_OK" : "_ERROR");
  serialPrintln(response);
}

void stopADCReading() {
  if (T_ADCTask != NULL) {
    stopADCTask = true;
    
    // Wait for task to finish with timeout
    int timeout = 100; // 1000ms timeout
    while (T_ADCTask != NULL && timeout-- > 0) {
      delay(10);
      yield();
    }
    
    if (T_ADCTask != NULL) {
      vTaskDelete(T_ADCTask);
      T_ADCTask = NULL;
      serialPrintln("WARNING: ADC task force stopped");
    }
    
    DeinitINA228();
    serialPrintln("INFO: ADC reading stopped automatically");
  }
}

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 3000);
  
  // Create mutex for serial protection
  serialMutex = xSemaphoreCreateMutex();
  
  Serial.println("Starting ESP32 INA228 Monitor " VERSION);
  
  initGPIOPins();
  analogReadResolution(12);
  
  Serial.println("INFO: System ready");
}

void RelaySwitch(String str) {
  str.trim();
  
  

  if (str == "REQ_READ_VOLTAGE") {
    sendResponse(str, true);
    
    if (T_ADCTask != NULL) {
      serialPrintln("INFO: ADC task already running, continuing...");
    }
    else {
      InitialINA228();
      delay(50);
      
      if (!ina228Initialized) {
        serialPrintln("ERROR: Failed to initialize INA228");
        return;
      }
      
      stopADCTask = false;
      BaseType_t result = xTaskCreatePinnedToCore(ReadADCThread, "T_ADCTask", 10000, NULL, 1, &T_ADCTask, 0);
      if (result != pdPASS) {
        serialPrintln("ERROR: Failed to create ADC task");
        DeinitINA228();
      } else {
        serialPrintln("INFO: ADC task started");
      }
    }

    
  }
  else if (str == "REQ_STOP_READING") {
    sendResponse(str, true);
    stopADCReading();
  }
  else if (str == "REQ_RESET") {
    stopADCReading();  // Stop reading before reset
    sendResponse(str, false);
    delay(500);
    serialPrintln("INFO: Restarting ESP32...");
    ESP.restart();
  }
  else if (str == "REQ_RESET_HIGH") {
    stopADCReading();  // Auto stop reading
    setGPIOOutput(RESET_PIN, false);
    sendResponse(str, true);
  }
  else if (str == "REQ_RESET_LOW") {
    stopADCReading();  // Auto stop reading
    setGPIOOutput(RESET_PIN, true);
    sendResponse(str, true);
  }
  else if (str == "REQ_BOOT_HIGH") {
    stopADCReading();  // Auto stop reading
    setGPIOOutput(BOOT_PIN, false);
    sendResponse(str, true);
  }
  else if (str == "REQ_BOOT_LOW") {
    stopADCReading();  // Auto stop reading
    setGPIOOutput(BOOT_PIN, true);
    sendResponse(str, true);
  }
  else if (str == "REQ_ECU_ON") {
    stopADCReading();  // Auto stop reading
    setGPIOOutput(POWER_PIN, false);
    sendResponse(str, true);
  }
  else if (str == "REQ_ECU_OFF") {
    stopADCReading();  // Auto stop reading
    setGPIOOutput(POWER_PIN, true);
    sendResponse(str, true);
  }
  else if (str == "REQ_STATUS") {
    if (xSemaphoreTake(serialMutex, portMAX_DELAY) == pdTRUE) {
      Serial.println("RES_STATUS_OK");
      Serial.print("ADC Task: ");
      Serial.println(T_ADCTask != NULL ? "Running" : "Stopped");
      Serial.print("INA228: ");
      Serial.println(ina228Initialized ? "Initialized" : "Not initialized");
      Serial.print("Version: ");
      Serial.println(VERSION);
      Serial.flush();
      xSemaphoreGive(serialMutex);
    }
  }
  else if (str.length() > 0) {
    serialPrintln("ERROR: Unknown command: " + str);
    serialPrintln("Available commands:");
    serialPrintln("  REQ_READ_VOLTAGE, REQ_STOP_READING, REQ_RESET");
    serialPrintln("  REQ_RESET_HIGH/LOW, REQ_BOOT_HIGH/LOW");
    serialPrintln("  REQ_ECU_ON/OFF, REQ_STATUS");
  }
}

void DisplayResults() {
  if (xSemaphoreTake(serialMutex, pdMS_TO_TICKS(100)) == pdTRUE) {
    Serial.println(m_dCurrentmA, 3);
    Serial.flush();
    xSemaphoreGive(serialMutex);
  }


  //  if (xSemaphoreTake(serialMutex, pdMS_TO_TICKS(100)) == pdTRUE) {
  //   Serial.print("Voltage: "); Serial.print(m_dVoltage, 3); Serial.println(" mV");
  //   Serial.print("Current: "); Serial.print(m_dCurrentmA, 3); Serial.println(" mA");
  //   Serial.print("Power: "); Serial.print(m_dPowermW, 3); Serial.println(" mW");
  //   Serial.flush();
  //   xSemaphoreGive(serialMutex);
  // }
}

bool GetResults() {
  if (!ina228Initialized) {
    return false;
  }
  
  double dVoltage = 0, dCurrentmA = 0, dPowermW = 0;
  
  ReadINA228Result(dVoltage, dCurrentmA, dPowermW);
  
  if (!isnan(dCurrentmA) && !isinf(dCurrentmA) && 
      !isnan(dVoltage) && !isinf(dVoltage) &&
      !isnan(dPowermW) && !isinf(dPowermW)) {
    m_dVoltage = dVoltage;
    m_dCurrentmA = dCurrentmA;
    m_dPowermW = dPowermW;
    DisplayResults();
    return true;
  }
  
  return false;
}

void loop() {
  // Non-blocking serial read
  while (Serial.available() > 0) {
    String read_string = Serial.readStringUntil('\n');
    read_string.trim();
    
    if (read_string.length() > 0) {
      RelaySwitch(read_string);
    }
  }
  
  yield(); // Allow other tasks to run
  delay(1); // Very short delay for stability
}