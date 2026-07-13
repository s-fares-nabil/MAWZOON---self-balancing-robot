/* Arduino Self Balancing Robot (Adapted for ESP32 & H-Bridge)
 * Original Code by: B.Aswinth Raj
 * Adapted for ESP32 and L298N/L293D Motor Drivers
 */

#include "I2Cdev.h"
#include <PID_v1.h> 
#include "MPU6050_6Axis_MotionApps20.h" 
#include <Wire.h>

MPU6050 mpu;

// --- ESP32 Hardware Pin Definitions ---
const int enA = 14; const int in1 = 26; const int in2 = 27;
const int enB = 12; const int in3 = 25; const int in4 = 33;
const int INTERRUPT_PIN = 15; // Connect MPU6050 INT pin to ESP32 D15

// MPU control/status vars
bool dmpReady = false;  
uint8_t mpuIntStatus;   
uint8_t devStatus;      
uint16_t packetSize;    
uint16_t fifoCount;     
uint8_t fifoBuffer[64]; 

// orientation/motion vars
Quaternion q;           
VectorFloat gravity;    
float ypr[3];           

/*********Tune these 4 values for your BOT*********/
double setpoint= 176; 
double Kp = 25; 
double Kd = 1.2; 
double Ki = 180; 
/******End of values setting*********/

double input, output;
PID pid(&input, &output, &setpoint, Kp, Ki, Kd, DIRECT);

volatile bool mpuInterrupt = false;     
void dmpDataReady() {
    mpuInterrupt = true;
}

void setup() {
  Serial.begin(115200);
  
  // Explicitly start I2C for ESP32 pins
  Wire.begin(21, 22);
  Wire.setClock(400000); // 400kHz I2C clock
  
  Serial.println(F("Initializing I2C devices..."));
  mpu.initialize();
  pinMode(INTERRUPT_PIN, INPUT);

  Serial.println(F("Testing device connections..."));
  Serial.println(mpu.testConnection() ? F("MPU6050 connection successful") : F("MPU6050 connection failed"));
  
  devStatus = mpu.dmpInitialize();
  
  // supply your own gyro offsets here
  mpu.setXGyroOffset(220);
  mpu.setYGyroOffset(76);
  mpu.setZGyroOffset(-85);
  mpu.setZAccelOffset(1688); 
      
  if (devStatus == 0) {
      Serial.println(F("Enabling DMP..."));
      mpu.setDMPEnabled(true);
      
      Serial.println(F("Enabling interrupt detection..."));
      // Updated interrupt mapping for ESP32
      attachInterrupt(digitalPinToInterrupt(INTERRUPT_PIN), dmpDataReady, RISING);
      mpuIntStatus = mpu.getIntStatus();
      
      Serial.println(F("DMP ready! Waiting for first interrupt..."));
      dmpReady = true;
      packetSize = mpu.dmpGetFIFOPacketSize();
      
      //setup PID
      pid.SetMode(AUTOMATIC);
      pid.SetSampleTime(10);
      pid.SetOutputLimits(-255, 255);  
  } else {
      Serial.print(F("DMP Initialization failed (code "));
      Serial.print(devStatus);
      Serial.println(F(")"));
  }

  // Initialise the Motor output pins
  pinMode(enA, OUTPUT); pinMode(in1, OUTPUT); pinMode(in2, OUTPUT);
  pinMode(enB, OUTPUT); pinMode(in3, OUTPUT); pinMode(in4, OUTPUT);
  
  // By default turn off all motors
  Stop();
}

void loop() {
    if (!dmpReady) return;
    
    while (!mpuInterrupt && fifoCount < packetSize) {
        // no mpu data - performing PID calculations and output to motors     
        pid.Compute();   
        
        // Print the value of Input and Output on serial monitor to check how it is working.
        // NOTE: Remove this print statement when testing on the floor to prevent lag!
        Serial.print(input); Serial.print(" => "); Serial.println(output);
        
        if (input > 150 && input < 200) { // If the Bot is falling 
            if (output > 0) {
                Forward(); 
            } else if (output < 0) {
                Reverse(); 
            }
        } else {
            Stop(); 
        }
    }
    
    // reset interrupt flag and get INT_STATUS byte
    mpuInterrupt = false;
    mpuIntStatus = mpu.getIntStatus();
    fifoCount = mpu.getFIFOCount();
    
    // check for overflow 
    if ((mpuIntStatus & 0x10) || fifoCount == 1024) {
        mpu.resetFIFO();
        Serial.println(F("FIFO overflow!"));
    } else if (mpuIntStatus & 0x02) {
        while (fifoCount < packetSize) fifoCount = mpu.getFIFOCount();
        
        mpu.getFIFOBytes(fifoBuffer, packetSize);
        fifoCount -= packetSize;
        
        mpu.dmpGetQuaternion(&q, fifoBuffer); 
        mpu.dmpGetGravity(&gravity, &q); 
        mpu.dmpGetYawPitchRoll(ypr, &q, &gravity); 
        
        input = ypr[1] * 180 / M_PI + 180;
   }
}

// =========================================================
// MOTOR CONTROL FUNCTIONS 
// =========================================================

void Forward() {
    // Drive wheels forward
    digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
    digitalWrite(in3, HIGH); digitalWrite(in4, LOW);
    
    // Apply speed
    analogWrite(enA, output);
    analogWrite(enB, output);
    // Serial.print("F"); 
}

void Reverse() {
    // Drive wheels backward
    digitalWrite(in1, LOW); digitalWrite(in2, HIGH);
    digitalWrite(in3, LOW); digitalWrite(in4, HIGH);
    
    // Apply speed (convert negative output to positive PWM)
    analogWrite(enA, output * -1);
    analogWrite(enB, output * -1); 
    // Serial.print("R");
}

void Stop() {
    // Kill motor power and reset directions
    digitalWrite(in1, LOW); digitalWrite(in2, LOW);
    digitalWrite(in3, LOW); digitalWrite(in4, LOW);
    analogWrite(enA, 0);
    analogWrite(enB, 0); 
    // Serial.print("S");
}